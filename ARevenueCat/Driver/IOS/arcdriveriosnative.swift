// ----------------------------------------------------------
/*!
	\class ARCDriverIOSNative
	\title
	\brief Swift part of the ARevenueCat iOS driver

	\list
	\li @notice Exposes RevenueCat to C++ through @_cdecl functions
	\li declared in arcdriveriosnative.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 16:00:00
	\endlist
*/
// ----------------------------------------------------------

// System includes
import Foundation
import StoreKit

// RevenueCat includes
import RevenueCat


// Constants and definitions
public typealias ARCIOSEventCallback = @convention(c) (UnsafePointer<CChar>?) -> Void
public typealias ARCIOSLogCallback = @convention(c) (Int32, UnsafePointer<CChar>?) -> Void


// Class definitions
final class ARCDriverIOSNative: NSObject, PurchasesDelegate {

	static let pShared = ARCDriverIOSNative()

	private var pEventCallback: ARCIOSEventCallback? = nil
	private var pLogCallback: ARCIOSLogCallback? = nil
	private var pRCLogging = true
	private let pDateFormatter = ISO8601DateFormatter()


	// -----------
	/*!
		\fn

		Sets the C++ event callback, nil detaches it.
	*/

	func mSetEventCallback(_ inCallback: ARCIOSEventCallback?) {

		pEventCallback = inCallback
	}


	// -----------
	/*!
		\fn

		Sets the C++ log callback, nil detaches it. RevenueCat logs and logs
		of this class go to C++ (ALogger), on iOS os_log isn't shown by Qt.
	*/

	func mSetLogCallback(_ inCallback: ARCIOSLogCallback?) {

		pLogCallback = inCallback

		Purchases.logHandler = { inLevel, inMessage in
			guard ARCDriverIOSNative.pShared.pRCLogging else { return }
			let oLevel: Int32
			switch inLevel {
				case .info: oLevel = 1
				case .warn: oLevel = 2
				case .error: oLevel = 3
				default: oLevel = 0
			}
			ARCDriverIOSNative.pShared.mLog(oLevel, "RevenueCat: \(inMessage)")
		}
	}


	// -----------
	/*!
		\fn

		Sends a log message to C++: 0 debug, 1 info, 2 warning, 3 error.
	*/

	func mLog(_ inLevel: Int32, _ inMessage: String) {

		guard let oCallback = pLogCallback else { return }
		inMessage.withCString { iPointer in oCallback(inLevel, iPointer) }
	}


	// -----------
	/*!
		\fn

		Sends an event to C++ as JSON object, always on the main thread.
	*/

	func mSend(_ inEvent: [String: Any]) {

		guard
			JSONSerialization.isValidJSONObject(inEvent),
			let oData = try? JSONSerialization.data(withJSONObject: inEvent),
			let oJSON = String(data: oData, encoding: .utf8)
		else {
			mLog(3, "ARCDriverIOSNative: can't serialize event: \(String(describing: inEvent))")
			return
		}

		DispatchQueue.main.async {
			guard let oCallback = self.pEventCallback else { return }
			oJSON.withCString { iPointer in oCallback(iPointer) }
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mSendError(_ inOperation: String, _ inMessage: String) {

		mLog(3, "ARCDriverIOSNative error in \(inOperation): \(inMessage)")
		mSend(["Event": "Error", "Operation": inOperation, "Message": inMessage])
	}


	// -----------
	/*!
		\fn

		Returns false and sends an error when RevenueCat isn't configured,
		Purchases.shared stops the application in this case.
	*/

	func mIsConfigured(_ inOperation: String) -> Bool {

		if Purchases.isConfigured { return true }
		mSendError(inOperation, "RevenueCat is not configured, call mConfigure() first")
		return false
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mCustomerInfo(_ inCustomerInfo: CustomerInfo?) -> [String: Any] {

		guard let oCustomerInfo = inCustomerInfo else { return [:] }

		var oEntitlements: [[String: Any]] = []
		for (_, iEntitlement) in oCustomerInfo.entitlements.all {
			var iEntitlementMap: [String: Any] = [
				"Identifier": iEntitlement.identifier,
				"ProductIdentifier": iEntitlement.productIdentifier,
				"IsActive": iEntitlement.isActive,
				"WillRenew": iEntitlement.willRenew
			]
			if let iExpirationDate = iEntitlement.expirationDate {
				iEntitlementMap["ExpirationDate"] = pDateFormatter.string(from: iExpirationDate)
			}
			oEntitlements.append(iEntitlementMap)
		}

		return [
			"AppUserID": oCustomerInfo.originalAppUserId,
			"ActiveEntitlements": Array(oCustomerInfo.entitlements.active.keys).sorted(),
			"ActiveSubscriptions": Array(oCustomerInfo.activeSubscriptions).sorted(),
			"Entitlements": oEntitlements
		]
	}


	// -----------
	/*!
		\fn

		PurchasesDelegate: customer info changed (purchase, renewal, restore...)
	*/

	func purchases(_ purchases: Purchases, receivedUpdated customerInfo: CustomerInfo) {

		mSend(["Event": "CustomerInfoUpdated", "CustomerInfo": mCustomerInfo(customerInfo)])
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mConfigure(_ inApplicationID: String, _ inLogging: Bool) {

		mLog(0, "ARCDriverIOSNative::Configure")

		if inApplicationID.isEmpty {
			mSendError("Configure", "Empty RevenueCat application ID")
			return
		}

		// RevenueCat SDK logging: verbose to C++, or disabled (nothing forwarded)
		pRCLogging = inLogging
		Purchases.logLevel = inLogging ? .verbose : .error
		Purchases.configure(with: Configuration.Builder(withAPIKey: inApplicationID).build())
		Purchases.shared.delegate = self

		mSend(["Event": "Configured"])
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mGetOfferings() {

		mLog(0, "ARCDriverIOSNative::GetOfferings")

		guard mIsConfigured("GetOfferings") else { return }

		Purchases.shared.getOfferings { inOfferings, inError in

			if let oError = inError {
				self.mSendError("GetOfferings", "Error while getting offerings from server: \(oError.localizedDescription)")
				return
			}

			if let oCurrentOffering = inOfferings?.current {
				self.mLog(0, "offerings.current.description: \(oCurrentOffering.serverDescription)")
				self.mLog(0, "offerings.current.identifier: \(oCurrentOffering.identifier)")
				self.mLog(0, "offerings.current.availablePackages: \(String(describing: oCurrentOffering.availablePackages))")
			} else {
				self.mLog(0, "offerings.current is nil")
			}

			self.mSend(["Event": "OfferingsReceived"])
		}
	}


	// -----------
	/*!
		\fn

		Products of the current cached offering as JSON array.
	*/

	func mGetProducts() -> String {

		guard Purchases.isConfigured else { return "[]" }

		var oOutput: [[String: Any]] = []
		let oAvailablePackages = Purchases.shared.cachedOfferings?.current?.availablePackages ?? []

		for iPackage in oAvailablePackages {

			let iStoreProduct = iPackage.storeProduct

			mLog(0, "------------------------------------")
			mLog(0, "iStoreProduct.productIdentifier: \(iStoreProduct.productIdentifier)")
			mLog(0, "iStoreProduct.localizedTitle: \(iStoreProduct.localizedTitle)")
			mLog(0, "iStoreProduct.localizedDescription: \(iStoreProduct.localizedDescription)")
			mLog(0, "iStoreProduct.localizedPriceString: \(iStoreProduct.localizedPriceString)")
			mLog(0, "iStoreProduct.currencyCode: \(iStoreProduct.currencyCode ?? "")")
			mLog(0, "iStoreProduct.subscriptionGroupIdentifier: \(iStoreProduct.subscriptionGroupIdentifier ?? "")")

			oOutput.append([
				"RCIdentifier": iPackage.identifier,
				"SKIdentifier": iStoreProduct.productIdentifier,
				"Title": iStoreProduct.localizedTitle,
				"Description": iStoreProduct.localizedDescription,
				"Price": iStoreProduct.localizedPriceString,
				"Currency": iStoreProduct.currencyCode ?? ""
			])
		}

		guard
			let oData = try? JSONSerialization.data(withJSONObject: oOutput),
			let oJSON = String(data: oData, encoding: .utf8)
		else { return "[]" }

		return oJSON
	}


	// -----------
	/*!
		\fn

		Purchases the package of the current cached offering for which
		inMatch returns true.
	*/

	func mPurchase(_ inOperation: String, _ inID: String, _ inMatch: (Package) -> Bool) {

		mLog(0, "ARCDriverIOSNative::\(inOperation) \(inID)")

		guard mIsConfigured(inOperation) else { return }

		let oAvailablePackages = Purchases.shared.cachedOfferings?.current?.availablePackages ?? []
		guard let oPackage = oAvailablePackages.first(where: inMatch) else {
			mSendError(inOperation, "No package \(inID) in current offering, get offerings first")
			return
		}

		Purchases.shared.purchase(package: oPackage) { inTransaction, inCustomerInfo, inError, inUserCancelled in

			if inUserCancelled {
				self.mLog(0, "Purchase cancelled")
				self.mSend(["Event": "PurchaseCancelled", "PackageID": inID])
				return
			}

			if let oError = inError {
				self.mSendError(inOperation, oError.localizedDescription)
				return
			}

			self.mLog(0, "Purchase successful")
			self.mSend([
				"Event": "PurchaseSucceeded",
				"PackageID": inID,
				"CustomerInfo": self.mCustomerInfo(inCustomerInfo)
			])
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mRestore() {

		mLog(0, "ARCDriverIOSNative::Restore")

		guard mIsConfigured("Restore") else { return }

		Purchases.shared.restorePurchases { inCustomerInfo, inError in

			if let oError = inError {
				self.mSendError("Restore", "Error restoring purchases: \(oError.localizedDescription)")
				return
			}

			self.mSend(["Event": "Restored", "CustomerInfo": self.mCustomerInfo(inCustomerInfo)])
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mIsSubscribed(_ inEntitlementID: String) {

		mLog(0, "ARCDriverIOSNative::IsSubscribed \(inEntitlementID)")

		guard mIsConfigured("IsSubscribed") else { return }

		Purchases.shared.getCustomerInfo { inCustomerInfo, inError in

			if let oError = inError {
				self.mSendError("IsSubscribed", "Error getting customer info: \(oError.localizedDescription)")
				return
			}

			let oIsActive = inCustomerInfo?.entitlements[inEntitlementID]?.isActive ?? false
			self.mSend([
				"Event": "SubscriptionStatus",
				"EntitlementID": inEntitlementID,
				"IsActive": oIsActive,
				"CustomerInfo": self.mCustomerInfo(inCustomerInfo)
			])
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mManageSubscriptions() {

		mLog(0, "ARCDriverIOSNative::ManageSubscriptions")

		guard mIsConfigured("ManageSubscriptions") else { return }

		Purchases.shared.showManageSubscriptions { inError in
			if let oError = inError {
				self.mSendError("ManageSubscriptions", "Failed to open subscription management: \(oError.localizedDescription)")
			} else {
				self.mLog(0, "Subscription management closed")
			}
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mLogIn(_ inUserID: String) {

		mLog(0, "ARCDriverIOSNative::LogIn \(inUserID)")

		guard mIsConfigured("LogIn") else { return }

		Purchases.shared.logIn(inUserID) { inCustomerInfo, inCreated, inError in

			if let oError = inError {
				self.mSendError("LogIn", oError.localizedDescription)
				return
			}

			self.mSend([
				"Event": "LoggedIn",
				"UserID": inUserID,
				"IsCreated": inCreated,
				"CustomerInfo": self.mCustomerInfo(inCustomerInfo)
			])
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	func mLogOut() {

		mLog(0, "ARCDriverIOSNative::LogOut")

		guard mIsConfigured("LogOut") else { return }

		Purchases.shared.logOut { inCustomerInfo, inError in

			if let oError = inError {
				self.mSendError("LogOut", oError.localizedDescription)
				return
			}

			self.mSend(["Event": "LoggedOut", "CustomerInfo": self.mCustomerInfo(inCustomerInfo)])
		}
	}
}


// -----------
// C interface (arcdriveriosnative.h)
// -----------

@_cdecl("fARCIOSSetEventCallback")
public func fARCIOSSetEventCallback(_ inCallback: ARCIOSEventCallback?) {

	ARCDriverIOSNative.pShared.mSetEventCallback(inCallback)
}

@_cdecl("fARCIOSSetLogCallback")
public func fARCIOSSetLogCallback(_ inCallback: ARCIOSLogCallback?) {

	ARCDriverIOSNative.pShared.mSetLogCallback(inCallback)
}

@_cdecl("fARCIOSConfigure")
public func fARCIOSConfigure(_ inApplicationID: UnsafePointer<CChar>?, _ inLogging: Int32) {

	ARCDriverIOSNative.pShared.mConfigure(inApplicationID.map { String(cString: $0) } ?? "", inLogging != 0)
}

@_cdecl("fARCIOSGetOfferings")
public func fARCIOSGetOfferings() {

	ARCDriverIOSNative.pShared.mGetOfferings()
}

@_cdecl("fARCIOSGetProducts")
public func fARCIOSGetProducts() -> UnsafeMutablePointer<CChar>? {

	return strdup(ARCDriverIOSNative.pShared.mGetProducts())
}

@_cdecl("fARCIOSSubscribe")
public func fARCIOSSubscribe(_ inProductID: UnsafePointer<CChar>?) {

	let oProductID = inProductID.map { String(cString: $0) } ?? ""
	ARCDriverIOSNative.pShared.mPurchase("Subscribe", oProductID) { iPackage in
		iPackage.storeProduct.productIdentifier == oProductID
	}
}

@_cdecl("fARCIOSSubscribeWithRCProduct")
public func fARCIOSSubscribeWithRCProduct(_ inPackageID: UnsafePointer<CChar>?) {

	let oPackageID = inPackageID.map { String(cString: $0) } ?? ""
	ARCDriverIOSNative.pShared.mPurchase("SubscribeWithRCProduct", oPackageID) { iPackage in
		iPackage.identifier == oPackageID
	}
}

@_cdecl("fARCIOSRestore")
public func fARCIOSRestore() {

	ARCDriverIOSNative.pShared.mRestore()
}

@_cdecl("fARCIOSIsSubscribed")
public func fARCIOSIsSubscribed(_ inEntitlementID: UnsafePointer<CChar>?) {

	ARCDriverIOSNative.pShared.mIsSubscribed(inEntitlementID.map { String(cString: $0) } ?? "")
}

@_cdecl("fARCIOSManageSubscriptions")
public func fARCIOSManageSubscriptions() {

	ARCDriverIOSNative.pShared.mManageSubscriptions()
}

@_cdecl("fARCIOSLogIn")
public func fARCIOSLogIn(_ inUserID: UnsafePointer<CChar>?) {

	ARCDriverIOSNative.pShared.mLogIn(inUserID.map { String(cString: $0) } ?? "")
}

@_cdecl("fARCIOSLogOut")
public func fARCIOSLogOut() {

	ARCDriverIOSNative.pShared.mLogOut()
}
