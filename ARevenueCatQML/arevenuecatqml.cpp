/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 16/12/2026 at 13:23:02
 * */// --------------------------------------------------------------

// Class header
#include "arevenuecatqml.h"

// Namespace
using namespace ARB;

// Static members
QPointer<ARevenueCat> ARevenueCatQML::pSharedRevenueCat;


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCatQML::ARevenueCatQML(QObject* parent) : QObject(parent) {

	pRevenueCat = pSharedRevenueCat;
	if (!pRevenueCat) {
		_A_CRITICAL << "ARevenueCatQML: no ARevenueCat, call ARevenueCatQML::mSetRevenueCat() before loading QML";
	} else {

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgConfigured,
			this,[this]() {

				if (!pConfigured) {
					pConfigured = true;
					emit this->sgIsConfiguredChanged();
				}
				emit this->sgConfigured();
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgOfferingsReceived,
			this,[this]() {

				mGetProducts();
				emit this->sgOfferingsReceived();
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgPurchaseSucceeded,
			this,[this](
				const QString& inPackageId,
				const QVariantMap& inCustomerInfo
			) {

				mUpdateCustomerInfo(inCustomerInfo);
				emit this->sgPurchaseSucceeded(inPackageId);
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgPurchaseCancelled,
			this,&ARevenueCatQML::sgPurchaseCancelled
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgRestored,
			this,[this](
				const QVariantMap& inCustomerInfo
			) {

				mUpdateCustomerInfo(inCustomerInfo);
				emit this->sgRestored();
			});

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgSubscriptionStatus,
			this,[this](
				const QString& inEntitlementId,
				bool inIsActive,
				const QVariantMap& inCustomerInfo
			) {

				mUpdateCustomerInfo(inCustomerInfo);
				emit this->sgSubscriptionStatus(inEntitlementId,inIsActive);
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgCustomerInfoUpdated,
			this,&ARevenueCatQML::mUpdateCustomerInfo
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgLoggedIn,
			this,[this](
				const QString& inUserId,
				bool inIsCreated,
				const QVariantMap& inCustomerInfo
			) {

				mUpdateCustomerInfo(inCustomerInfo);
				emit this->sgLoggedIn(inUserId,inIsCreated);
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgLoggedOut,
			this,[this](
				const QVariantMap& inCustomerInfo
			) {

				mUpdateCustomerInfo(inCustomerInfo);
				emit this->sgLoggedOut();
			}
		);

		QObject::connect(
			pRevenueCat,&ARevenueCat::sgError,
			this,[this](
				const QString& inOperation,
				const QString& inMessage
			) {

				mSetLastError(inOperation + QStringLiteral(": ") + inMessage);
				emit this->sgError(inOperation,inMessage);
			}
		);
	}

	_A_DEBUG << "ARevenueCatQML created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCatQML::~ARevenueCatQML(void) {

	_A_DEBUG << "ARevenueCatQML deleted";
}


// -----------
/*!
	\fn

	Sets the core wrapped by ARevenueCat QML objects, call it before loading QML.
*/

void ARevenueCatQML::mSetRevenueCat(ARevenueCat* inRevenueCat) {

	pSharedRevenueCat = inRevenueCat;
}


// -----------
/*!
	\fn

	Doc.
*/

bool ARevenueCatQML::mIsConfigured(void) const {

	return pConfigured;
}


// -----------
/*!
	\fn

	Doc.
*/

QVariantList ARevenueCatQML::mProducts(void) const {

	return pProductList;
}


// -----------
/*!
	\fn

	Doc.
*/

QVariantMap ARevenueCatQML::mCustomerInfo(void) const {

	return pCustomerInfoMap;
}


// -----------
/*!
	\fn

	Doc.
*/

QStringList ARevenueCatQML::mActiveEntitlements(void) const {

	return pCustomerInfoMap.value(QStringLiteral("ActiveEntitlements")).toStringList();
}


// -----------
/*!
	\fn

	Doc.
*/

QString ARevenueCatQML::mLastError(void) const {

	return pLastErrorString;
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mConfigure(void) {

	if (mHasRevenueCat(QStringLiteral("Configure"))) pRevenueCat->mConfigure();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mGetOfferings(void) {

	if (mHasRevenueCat(QStringLiteral("GetOfferings"))) pRevenueCat->mGetOfferings();
}


// -----------
/*!
	\fn

	Doc.
*/

QVariantList ARevenueCatQML::mGetProducts(void) {

	if (!mHasRevenueCat(QStringLiteral("GetProducts"))) return pProductList;

	QVariantList oProducts;
	const QList<QVariantMap> oProductMaps = pRevenueCat->mGetProducts();
	for (const QVariantMap& iProduct : oProductMaps) oProducts.append(iProduct);

	if (oProducts != pProductList) {
		pProductList = oProducts;
		emit this->sgProductsChanged();
	}

	return pProductList;
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mSubscribe(const QString& inPackageId) {

	if (mHasRevenueCat(QStringLiteral("Subscribe"))) pRevenueCat->mSubscribe(inPackageId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mSubscribeWithRCProduct(const QString& inProductId) {

	if (mHasRevenueCat(QStringLiteral("SubscribeWithRCProduct"))) pRevenueCat->mSubscribeWithRCProduct(inProductId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mRestore(void) {

	if (mHasRevenueCat(QStringLiteral("Restore"))) pRevenueCat->mRestore();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mIsSubscribed(const QString& inEntitlementId) {

	if (mHasRevenueCat(QStringLiteral("IsSubscribed"))) pRevenueCat->mIsSubscribed(inEntitlementId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mManageSubscriptions(void) {

	if (mHasRevenueCat(QStringLiteral("ManageSubscriptions"))) pRevenueCat->mManageSubscriptions();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mLogIn(const QString& inUserId) {

	if (mHasRevenueCat(QStringLiteral("LogIn"))) pRevenueCat->mLogIn(inUserId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mLogOut(void) {

	if (mHasRevenueCat(QStringLiteral("LogOut"))) pRevenueCat->mLogOut();
}


// -----------
/*!
	\fn

	Doc.
*/

bool ARevenueCatQML::mHasRevenueCat(const QString& inOperation) {

	if (pRevenueCat) return true;

	mSetLastError(inOperation + QStringLiteral(": no ARevenueCat core"));
	emit this->sgError(inOperation,QStringLiteral("No ARevenueCat core"));
	return false;
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mUpdateCustomerInfo(const QVariantMap& inCustomerInfo) {

	if (inCustomerInfo.isEmpty() || inCustomerInfo == pCustomerInfoMap) return;

	pCustomerInfoMap = inCustomerInfo;
	emit this->sgCustomerInfoChanged();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCatQML::mSetLastError(const QString& inError) {

	if (inError == pLastErrorString) return;

	pLastErrorString = inError;
	emit this->sgLastErrorChanged();
}
