/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 26/11/2026 at 18:21:14
 * */// --------------------------------------------------------------

// Class header
#include "arevenuecat.h"

// Namespace
using namespace ARB;


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCat::ARevenueCat(QObject* parent) : QObject(parent) {

#if defined(Q_OS_MACOS)
	pDriver = new ARCDriverMacOS(this);
#elif defined(Q_OS_IOS)
	pDriver = new ARCDriverIOS(this);
#elif defined(Q_OS_ANDROID)
	pDriver = new ARCDriverAndroid(this);
#else
	pDriver = new ARCDriver(this);
#endif

	QObject::connect(
		this,&ARevenueCat::sgInit,
		pDriver,&ARCDriver::mInit
	);
	QObject::connect(
		pDriver,&ARCDriver::sgInitiated,
		this,&ARevenueCat::slInitiated
	);

	QObject::connect(
		pDriver,&ARCDriver::sgConfigured,
		this,&ARevenueCat::sgConfigured
	);
	QObject::connect(
		pDriver,&ARCDriver::sgOfferingsReceived,
		this,&ARevenueCat::sgOfferingsReceived
	);
	QObject::connect(
		pDriver,&ARCDriver::sgPurchaseSucceeded,
		this,&ARevenueCat::sgPurchaseSucceeded
	);
	QObject::connect(
		pDriver,&ARCDriver::sgPurchaseCancelled,
		this,&ARevenueCat::sgPurchaseCancelled
	);
	QObject::connect(
		pDriver,&ARCDriver::sgRestored,
		this,&ARevenueCat::sgRestored
	);
	QObject::connect(
		pDriver,&ARCDriver::sgSubscriptionStatus,
		this,&ARevenueCat::sgSubscriptionStatus
	);
	QObject::connect(
		pDriver,&ARCDriver::sgCustomerInfoUpdated,
		this,&ARevenueCat::sgCustomerInfoUpdated
	);
	QObject::connect(
		pDriver,&ARCDriver::sgLoggedIn,
		this,&ARevenueCat::sgLoggedIn
	);
	QObject::connect(
		pDriver,&ARCDriver::sgLoggedOut,
		this,&ARevenueCat::sgLoggedOut
	);
	QObject::connect(
		pDriver,&ARCDriver::sgError,
		this,&ARevenueCat::sgError
	);

	_A_DEBUG << "ARevenueCat created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCat::~ARevenueCat(void) {

	_A_DEBUG << "ARevenueCat deleted";
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mInit(QObject* inConfig) {

	pConfig = qobject_cast<ARevenueCatConfig*>(inConfig);

	emit this->sgInit(
		pConfig->ARevenueCatConfig_ApplicationID(),
		pConfig->ARevenueCatConfig_Logging()
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::slInitiated(void) {

	_A_DEBUG << "ARevenueCat initiated";

	emit this->sgInitiated();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mConfigure(void) {

	pDriver->mConfigure();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mGetOfferings(void) {

	pDriver->mGetOfferings();
}


// -----------
/*!
	\fn

	Doc.
*/

QList<QVariantMap> ARevenueCat::mGetProducts(void) {

	return pDriver->mGetProducts();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mSubscribe(const QString& inPackageId) {

	pDriver->mSubscribe(inPackageId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mSubscribeWithRCProduct(const QString& inProductId) {

	pDriver->mSubscribeWithRCProduct(inProductId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mRestore(void) {

	pDriver->mRestore();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mIsSubscribed(const QString& inEntitlementId) {

	pDriver->mIsSubscribed(inEntitlementId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mManageSubscriptions(void) {

	pDriver->mManageSubscriptions();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mLogIn(const QString& inUserId) {

	pDriver->mLogIn(inUserId);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mLogOut(void) {

	pDriver->mLogOut();
}
