// ----------------------------------------------------------
/*!
	\class ARCDriverIOS
	\title
	\brief Template file files/cppheader/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 15:06:51
	\endlist
*/
// ----------------------------------------------------------

// Class header
#include "arcdriverios.h"

// System includes
#include <cstdlib>

// iOS includes (Swift part, arcdriveriosnative.swift)
#include <arcdriveriosnative.h>

// Namespace
using namespace ARB;


// -----------
// Native events
// -----------

namespace {

QMutex gNativeMutex;
QPointer<ARCDriverIOS> gNativeDriver;


// -----------
/*!
	\fn

	Receives an event from Swift and delivers it to the driver's thread.
*/

void fOnNativeEvent(const char* inJSON) {

	const QString oJSON = QString::fromUtf8(inJSON ? inJSON : "");

	QMutexLocker oLocker(&gNativeMutex);
	if (gNativeDriver.isNull()) return;

	ARCDriverIOS* oDriver = gNativeDriver.data();
	QMetaObject::invokeMethod(oDriver,[oDriver,oJSON]() {
		oDriver->mProcessNativeEvent(oJSON);
	},Qt::QueuedConnection);
}



// -----------
/*!
	\fn

	Prints RevenueCat and Swift part logs with ALogger, on iOS their own
	output (os_log) isn't shown with the application output.
*/

void fOnNativeLog(int inLevel, const char* inMessage) {

	const QString oMessage = QString::fromUtf8(inMessage ? inMessage : "");

	switch (inLevel) {
		case 1: _A_INFO << oMessage; break;
		case 2: _A_WARNING << oMessage; break;
		case 3: _A_CRITICAL << oMessage; break;
		default: _A_DEBUG << oMessage; break;
	}
}

} // namespace


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverIOS::ARCDriverIOS(QObject* parent) : ARCDriver(parent) {

	{
		QMutexLocker oLocker(&gNativeMutex);
		gNativeDriver = this;
	}
	fARCIOSSetEventCallback(&fOnNativeEvent);
	fARCIOSSetLogCallback(&fOnNativeLog);

	_A_DEBUG << "ARCDriverIOS created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverIOS::~ARCDriverIOS(void) {

	fARCIOSSetEventCallback(nullptr);
	fARCIOSSetLogCallback(nullptr);
	{
		QMutexLocker oLocker(&gNativeMutex);
		if (gNativeDriver.data() == this) gNativeDriver.clear();
	}

	_A_DEBUG << "ARCDriverIOS deleted";
}


// -----------
/*!
	\fn

	Connected to ARevenueCat::sgInit. Stores the RevenueCat application ID and
	logging flag and configures RevenueCat, sgInitiated is emitted when the
	native part reports that RevenueCat is configured.
*/

void ARCDriverIOS::mInit(const QString& inApplicationID, bool inLogging) {

	pApplicationID = inApplicationID;
	pLogging = inLogging;
	pInitiating = true;

	_A_DEBUG << "ARCDriverIOS::Init";

	mConfigure();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mConfigure(void) {

	_A_DEBUG << "ARCDriverIOS::Configure";

	fARCIOSConfigure(pApplicationID.toUtf8().constData(),pLogging ? 1 : 0);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mGetOfferings(void) {

	_A_DEBUG << "ARCDriverIOS::GetOfferings";

	fARCIOSGetOfferings();
}


// -----------
/*!
	\fn

	Doc.
*/

QList<QVariantMap> ARCDriverIOS::mGetProducts(void) {

	_A_DEBUG << "ARCDriverIOS::GetProducts";

	char* oJSON = fARCIOSGetProducts();
	if (!oJSON) return QList<QVariantMap>();

	const QString oProducts = QString::fromUtf8(oJSON);
	std::free(oJSON);

	return mProductsFromJSON(oProducts);
}


// -----------
/*!
	\fn

	Purchases the package whose store product ID is inPackageId.
*/

void ARCDriverIOS::mSubscribe(const QString& inPackageId) {

	_A_DEBUG << "ARCDriverIOS::Subscribe" << inPackageId;

	fARCIOSSubscribe(inPackageId.toUtf8().constData());
}


// -----------
/*!
	\fn

	Purchases the package whose RevenueCat package ID is inProductId.
*/

void ARCDriverIOS::mSubscribeWithRCProduct(const QString& inProductId) {

	_A_DEBUG << "ARCDriverIOS::SubscribeWithRCProduct" << inProductId;

	fARCIOSSubscribeWithRCProduct(inProductId.toUtf8().constData());
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mRestore(void) {

	_A_DEBUG << "ARCDriverIOS::Restore";

	fARCIOSRestore();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mIsSubscribed(const QString& inEntitlementId) {

	_A_DEBUG << "ARCDriverIOS::IsSubscribed" << inEntitlementId;

	fARCIOSIsSubscribed(inEntitlementId.toUtf8().constData());
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mManageSubscriptions(void) {

	_A_DEBUG << "ARCDriverIOS::ManageSubscriptions";

	fARCIOSManageSubscriptions();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mLogIn(const QString& inUserId) {

	_A_DEBUG << "ARCDriverIOS::LogIn" << inUserId;

	fARCIOSLogIn(inUserId.toUtf8().constData());
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverIOS::mLogOut(void) {

	_A_DEBUG << "ARCDriverIOS::LogOut";

	fARCIOSLogOut();
}
