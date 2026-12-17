// ----------------------------------------------------------
/*!
	\class ARCDriver
	\title
	\brief Template file files/cppheader/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 14:28:49
	\endlist
*/
// ----------------------------------------------------------

// Class header
#include "arcdriver.h"

// Namespace
using namespace ARB;


// -----------
/*!
	\fn

	Doc.
*/

ARCDriver::ARCDriver(QObject* parent) : QObject(parent) {

	_A_DEBUG << "ARCDriver created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARCDriver::~ARCDriver(void) {

	_A_DEBUG << "ARCDriver deleted";
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mInit(const QString& inApplicationID, bool inLogging) {

	pApplicationID = inApplicationID;
	pLogging = inLogging;

	_A_DEBUG << "ARCDriver initiated";

	emit this->sgInitiated();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mConfigure(void) {

	mUndefinedPlatform(QStringLiteral("Configure"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mGetOfferings(void) {

	mUndefinedPlatform(QStringLiteral("GetOfferings"));
}


// -----------
/*!
	\fn

	Doc.
*/

QList<QVariantMap> ARCDriver::mGetProducts(void) {

	_A_DEBUG << "Undefined platform for RC getting products";

	QList<QVariantMap> oOutput;
	return oOutput;
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mSubscribe(const QString& inPackageId) {

	Q_UNUSED(inPackageId);

	mUndefinedPlatform(QStringLiteral("Subscribe"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mSubscribeWithRCProduct(const QString& inProductId) {

	Q_UNUSED(inProductId);

	mUndefinedPlatform(QStringLiteral("SubscribeWithRCProduct"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mRestore(void) {

	mUndefinedPlatform(QStringLiteral("Restore"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mIsSubscribed(const QString& inEntitlementId) {

	Q_UNUSED(inEntitlementId);

	mUndefinedPlatform(QStringLiteral("IsSubscribed"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mManageSubscriptions(void) {

	mUndefinedPlatform(QStringLiteral("ManageSubscriptions"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mLogIn(const QString& inUserId) {

	Q_UNUSED(inUserId);

	mUndefinedPlatform(QStringLiteral("LogIn"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mLogOut(void) {

	mUndefinedPlatform(QStringLiteral("LogOut"));
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mProcessNativeEvent(const QString& inJSON) {

	const QJsonDocument oDocument = QJsonDocument::fromJson(inJSON.toUtf8());
	if (!oDocument.isObject()) {
		_A_WARNING << "ARCDriver: wrong native event:" << inJSON;
		return;
	}

	const QJsonObject oEvent = oDocument.object();
	const QString oName = oEvent.value(QLatin1StringView("Event")).toString();
	const QVariantMap oCustomerInfo = oEvent.value(QLatin1StringView("CustomerInfo")).toObject().toVariantMap();

	_A_DEBUG << "ARCDriver native event:" << oName;

	if (oName == QLatin1StringView("Configured")) {
		emit this->sgConfigured();
		if (pInitiating) {
			pInitiating = false;
			_A_DEBUG << "ARCDriver initiated";
			emit this->sgInitiated();
		}
	} else if (oName == QLatin1StringView("OfferingsReceived")) {
		emit this->sgOfferingsReceived();
	} else if (oName == QLatin1StringView("PurchaseSucceeded")) {
		emit this->sgPurchaseSucceeded(
			oEvent.value(QLatin1StringView("PackageID")).toString(),
			oCustomerInfo
		);
	} else if (oName == QLatin1StringView("PurchaseCancelled")) {
		emit this->sgPurchaseCancelled(oEvent.value(QLatin1StringView("PackageID")).toString());
	} else if (oName == QLatin1StringView("Restored")) {
		emit this->sgRestored(oCustomerInfo);
	} else if (oName == QLatin1StringView("SubscriptionStatus")) {
		emit this->sgSubscriptionStatus(
			oEvent.value(QLatin1StringView("EntitlementID")).toString(),
			oEvent.value(QLatin1StringView("IsActive")).toBool(),
			oCustomerInfo
		);
	} else if (oName == QLatin1StringView("CustomerInfoUpdated")) {
		emit this->sgCustomerInfoUpdated(oCustomerInfo);
	} else if (oName == QLatin1StringView("LoggedIn")) {
		emit this->sgLoggedIn(
			oEvent.value(QLatin1StringView("UserID")).toString(),
			oEvent.value(QLatin1StringView("IsCreated")).toBool(),
			oCustomerInfo
		);
	} else if (oName == QLatin1StringView("LoggedOut")) {
		emit this->sgLoggedOut(oCustomerInfo);
	} else if (oName == QLatin1StringView("Error")) {
		const QString oOperation = oEvent.value(QLatin1StringView("Operation")).toString();
		const QString oMessage = oEvent.value(QLatin1StringView("Message")).toString();
		_A_WARNING << "ARCDriver error in" << oOperation << ":" << oMessage;
		if (pInitiating && oOperation == QLatin1StringView("Configure")) pInitiating = false;
		emit this->sgError(oOperation,oMessage);
	} else {
		_A_WARNING << "ARCDriver: unknown native event:" << oName;
	}
}


// -----------
/*!
	\fn

	Doc.
*/

QList<QVariantMap> ARCDriver::mProductsFromJSON(const QString& inJSON) {

	QList<QVariantMap> oOutput;

	const QJsonDocument oDocument = QJsonDocument::fromJson(inJSON.toUtf8());
	if (!oDocument.isArray()) return oOutput;

	const QJsonArray oArray = oDocument.array();
	for (const QJsonValue& iValue : oArray) {
		const QJsonObject iObject = iValue.toObject();
		QVariantMap iProduct;
		iProduct.insert(QLatin1StringView("RCIdentifier"),iObject.value(QLatin1StringView("RCIdentifier")).toString());
		iProduct.insert(QLatin1StringView("SKIdentifier"),iObject.value(QLatin1StringView("SKIdentifier")).toString());
		iProduct.insert(QLatin1StringView("Title"),iObject.value(QLatin1StringView("Title")).toString());
		iProduct.insert(QLatin1StringView("Description"),iObject.value(QLatin1StringView("Description")).toString());
		iProduct.insert(QLatin1StringView("Price"),iObject.value(QLatin1StringView("Price")).toString());
		iProduct.insert(QLatin1StringView("Currency"),iObject.value(QLatin1StringView("Currency")).toString());
		oOutput.append(iProduct);
	}

	return oOutput;
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriver::mUndefinedPlatform(const QString& inOperation) {

	_A_DEBUG << "Undefined platform for RC operation:" << inOperation;

	emit this->sgError(inOperation,QStringLiteral("RevenueCat is not supported on this platform"));
}
