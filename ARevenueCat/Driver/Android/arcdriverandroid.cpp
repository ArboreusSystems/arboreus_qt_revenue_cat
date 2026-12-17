// ----------------------------------------------------------
/*!
	\class ARCDriverAndroid
	\title
	\brief Template file files/cppheader/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 15:30:16
	\endlist
*/
// ----------------------------------------------------------

// Class header
#include "arcdriverandroid.h"

// Namespace
using namespace ARB;


// -----------
// Native events
// -----------

namespace {

QMutex gNativeMutex;
QPointer<ARCDriverAndroid> gNativeDriver;


// -----------
/*!
	\fn

	ARevenueBridge.mNativeEvent: receives an event from Java (Android main
	thread) and delivers it to the driver's thread.
*/

void fOnNativeEvent(JNIEnv* inEnvironment, jclass inClass, jstring inJSON) {

	Q_UNUSED(inEnvironment);
	Q_UNUSED(inClass);

	const QString oJSON = QJniObject(inJSON).toString();

	QMutexLocker oLocker(&gNativeMutex);
	if (gNativeDriver.isNull()) return;

	ARCDriverAndroid* oDriver = gNativeDriver.data();
	QMetaObject::invokeMethod(oDriver,[oDriver,oJSON]() {
		oDriver->mProcessNativeEvent(oJSON);
	},Qt::QueuedConnection);
}

} // namespace


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverAndroid::ARCDriverAndroid(QObject* parent) : ARCDriver(parent) {

	const char* oRevenueCatPurchases = "com/revenuecat/purchases/Purchases";
	if (QJniObject::isClassAvailable(oRevenueCatPurchases)) {
		_A_DEBUG << "SUCCESS: RevenueCat is loaded and available";
	} else {
		_A_DEBUG << "ERROR: RevenueCat NOT found";
	}

	{
		QMutexLocker oLocker(&gNativeMutex);
		gNativeDriver = this;
	}
	mRegisterNatives();

	_A_DEBUG << "ARCDriverAndroid created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverAndroid::~ARCDriverAndroid(void) {

	{
		QMutexLocker oLocker(&gNativeMutex);
		if (gNativeDriver.data() == this) gNativeDriver.clear();
	}

	_A_DEBUG << "ARCDriverAndroid deleted";
}


// -----------
/*!
	\fn

	Registers ARevenueBridge.mNativeEvent once per process.
*/

bool ARCDriverAndroid::mRegisterNatives(void) {

	static bool sRegistered = false;
	if (sRegistered) return true;

	QJniEnvironment oEnvironment;
	sRegistered = oEnvironment.registerNativeMethods(pRevenueBridgeClass,{
		{"mNativeEvent","(Ljava/lang/String;)V",reinterpret_cast<void*>(fOnNativeEvent)}
	});

	if (sRegistered) {
		_A_DEBUG << "ARCDriverAndroid: native methods registered";
	} else {
		_A_CRITICAL << "ARCDriverAndroid: can't register native methods for" << pRevenueBridgeClass;
	}

	return sRegistered;
}


// -----------
/*!
	\fn

	Connected to ARevenueCat::sgInit. Stores the RevenueCat application ID and
	logging flag and configures RevenueCat, sgInitiated is emitted when the
	native part reports that RevenueCat is configured.
*/

void ARCDriverAndroid::mInit(const QString& inApplicationID, bool inLogging) {

	pApplicationID = inApplicationID;
	pLogging = inLogging;
	pInitiating = true;

	_A_DEBUG << "ARCDriverAndroid::Init";

	mConfigure();
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mConfigure(void) {

	_A_DEBUG << "ARCDriverAndroid::mConfigure started";

	QJniObject oContext = QNativeInterface::QAndroidApplication::context();
	QJniObject oJavaAPIKey = QJniObject::fromString(pApplicationID);

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mConfigure",
		"(Landroid/content/Context;Ljava/lang/String;Z)V",
		oContext.object(),
		oJavaAPIKey.object<jstring>(),
		static_cast<jboolean>(pLogging)
	);

	_A_DEBUG << "ARCDriverAndroid::mConfigure finished";
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mGetOfferings(void) {

	_A_DEBUG << "ARCDriverAndroid::mGetOfferings";

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mGetOfferings",
		"()V"
	);
}


// -----------
/*!
	\fn

	Doc.
*/

QList<QVariantMap> ARCDriverAndroid::mGetProducts(void) {

	_A_DEBUG << "ARCDriverAndroid::mGetProducts";

	QJniObject oJavaJSONString = QJniObject::callStaticObjectMethod(
		pRevenueBridgeClass,
		"mGetProducts",
		"()Ljava/lang/String;"
	);
	if (!oJavaJSONString.isValid()) return QList<QVariantMap>();

	return mProductsFromJSON(oJavaJSONString.toString());
}


// -----------
/*!
	\fn

	Purchases the package whose store product ID is inPackageId.
*/

void ARCDriverAndroid::mSubscribe(const QString& inPackageId) {

	_A_DEBUG << "ARCDriverAndroid::mSubscribe" << inPackageId;

	QJniObject oActivity = QNativeInterface::QAndroidApplication::context();
	QJniObject oJavaPackageId = QJniObject::fromString(inPackageId);

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mSubscribe",
		"(Landroid/app/Activity;Ljava/lang/String;)V",
		oActivity.object(),
		oJavaPackageId.object<jstring>()
	);
}


// -----------
/*!
	\fn

	Purchases the package whose RevenueCat package ID is inProductId.
*/

void ARCDriverAndroid::mSubscribeWithRCProduct(const QString& inProductId) {

	_A_DEBUG << "ARCDriverAndroid::mSubscribeWithRCProduct" << inProductId;

	QJniObject oActivity = QNativeInterface::QAndroidApplication::context();
	QJniObject oJavaPackageId = QJniObject::fromString(inProductId);

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mSubscribeWithRCProduct",
		"(Landroid/app/Activity;Ljava/lang/String;)V",
		oActivity.object(),
		oJavaPackageId.object<jstring>()
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mRestore(void) {

	_A_DEBUG << "ARCDriverAndroid::mRestore";

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mRestore",
		"()V"
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mIsSubscribed(const QString& inEntitlementId) {

	_A_DEBUG << "ARCDriverAndroid::mIsSubscribed" << inEntitlementId;

	QJniObject oJavaEntitlementId = QJniObject::fromString(inEntitlementId);

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mIsSubscribed",
		"(Ljava/lang/String;)V",
		oJavaEntitlementId.object<jstring>()
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mManageSubscriptions(void) {

	_A_DEBUG << "ARCDriverAndroid::mManageSubscriptions";

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mManageSubscriptions",
		"()V"
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mLogIn(const QString& inUserId) {

	_A_DEBUG << "ARCDriverAndroid::mLogIn" << inUserId;

	QJniObject oJavaUserId = QJniObject::fromString(inUserId);

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mLogIn",
		"(Ljava/lang/String;)V",
		oJavaUserId.object<jstring>()
	);
}


// -----------
/*!
	\fn

	Doc.
*/

void ARCDriverAndroid::mLogOut(void) {

	_A_DEBUG << "ARCDriverAndroid::mLogOut";

	QJniObject::callStaticMethod<void>(
		pRevenueBridgeClass,
		"mLogOut",
		"()V"
	);
}
