[![YouTube](https://img.shields.io/badge/YouTube-@ArboreusSystems-FF0000?style=flat&logo=youtube&logoColor=white)](https://www.youtube.com/@ArboreusSystems) [![Telegram](https://img.shields.io/badge/Telegram-@ArboreusSystems-26A5E4?style=flat&logo=telegram&logoColor=white)](https://t.me/ArboreusSystems)
====================
# Arboreus Revenue Cat module for Qt 6+ mobile iOS or Android applications

[RevenueCat](https://www.revenuecat.com) in-app purchases and subscriptions for Qt 6 applications:

- **ARevenueCat**: core static library. It has public slots and signals only (no `Q_INVOKABLE`, no `Q_PROPERTY`) and is used from C++ or from QML through the root context.
- **ARevenueCatQML**: QML module wrapping the core as the QML type `ARevenueCat`.
- Two demo applications, one for each library.

The native parts are written in Swift for iOS and Java for Android.


## Requirements

- Qt 6.12.1 (macOS, iOS, Android)
- CMake 3.30+
- iOS: Xcode, prebuilt `RevenueCat.framework` for simulator and device, use [this BASH script](https://github.com/ArboreusSystems/arboreus_bash_library/blob/master/RevenueCat/build_revenuecat.sh) to build it
- Android: RevenueCat `purchases-defaults-release.aar`
- [ACMake](#acmake) from `arboreus_qt_modules_free`


## Project structure

```
ARevenueCat/                    Core library
    arevenuecat.h/.cpp          ARB::ARevenueCat, public API
    arevenuecatconfig.h         ARB::ARevenueCatConfig, configuration interface
    Driver/
        arcdriver.h/.cpp        ARB::ARCDriver, base driver, native event dispatch
        MacOS/                  ARCDriverMacOS (no RevenueCat on macOS)
        IOS/
            arcdriverios.h/.cpp         ARCDriverIOS, C++ part
            arcdriveriosnative.h        C interface of the Swift part
            arcdriveriosnative.swift    Swift part (RevenueCat iOS SDK)
        Android/
            arcdriverandroid.h/.cpp     ARCDriverAndroid, C++ part (JNI)
            src/systems/arboreus/ARevenueNative/ARevenueBridge.java
            libs/purchases-defaults-release.aar     symlink to the RevenueCat .aar
            AndroidManifest.xml         library manifest
            arevenuecat.gradle          Gradle dependencies
            proguard-arevenuecat.pro    ProGuard rules
ARevenueCatQML/                 QML wrapper library, QML module ARevenueCatQML
ARevenueCatDemo/                Demo of the core library (root context)
    ACMake -> ../../arboreus_qt_modules_free/ACMake
    ALogger/
    ARevenueCat -> ../ARevenueCat
    AppRevenueCatDemo/
ARevenueCatQMLDemo/             Demo of the QML wrapper (QML type)
    ACMake -> ../../arboreus_qt_modules_free/ACMake
    ALogger/
    ARevenueCat -> ../ARevenueCat
    ARevenueCatQML -> ../ARevenueCatQML
    AppRevenueCatQMLDemo/
```

Libraries are used through relative symlinks; nothing is copied into the applications.


## ACMake

The demo projects add `ACMake` (a CMake functions library) through the symlink `ACMake -> ../../arboreus_qt_modules_free/ACMake`. The `arboreus_qt_modules_free` repository must therefore sit next to this repository.

The core library adds its native parts to the application with two of its functions:
- `fAddSwiftLibrary()` (`AApple.cmake`): the Swift part on iOS;
- `fAddAndroidLibrary()` (`AAndroid.cmake`): the Android files.

`AApple.cmake` requires `find_package(Qt6 ...)` in the top level `CMakeLists.txt`, before `add_subdirectory(ACMake)`.


## Global configuration: RevenueCat.conf.cmake

API keys, paths and identifiers are kept outside the sources in `RevenueCat.conf.cmake`. The application and the core library both include it from two levels above their own directory, which is the root of this repository:

```
<repository root>/RevenueCat.conf.cmake
```

Configuration stops with a fatal error on every platform if the file is missing.

```cmake
# RevenueCat public API keys
set(A_CONF_IOS_ID_APLICATION_REVENUECAT "appl_...")
set(A_CONF_ANDROID_ID_APPLICATION_REVENUECAT "goog_...")

# iOS: directory with Simulator/RevenueCat.framework and Device/RevenueCat.framework
set(A_CONF_IOS_PATH_REVENUECAT_FRAMEWORK "/path/to/RevenueCat/build/IOS")

# iOS: StoreKit configuration file and bundle identifier
set(A_CONF_IOS_PATH_STOREKIT_CONFIGURATION "/path/to/Configuration.storekit")
set(A_CONF_IOS_BUNDLE_GUI_IDENTIFIER "com.example.app")

# Android: application package name
set(A_CONF_ANDROID_PACKAGE_NAME "com.example.app")
```

The bundle identifier and package name must match the application registered in App Store Connect, Google Play and RevenueCat.


## Using the core library: ARevenueCat

### Configuration

The application provides a `QObject` that implements `ARB::ARevenueCatConfig`:

```cpp
class AAppConfig : public QObject, public ARB::ARevenueCatConfig {

    Q_OBJECT
    Q_INTERFACES(ARB::ARevenueCatConfig)

    public:

	QString ARevenueCatConfig_ApplicationID(void) override;	// RevenueCat public API key
	bool ARevenueCatConfig_Logging(void) override;			// RevenueCat SDK logging on/off
};
```

`ARevenueCatConfig_Logging()`:
- **`true`**: RevenueCat SDK logs are output to the console. On iOS they go through ALogger, because Qt Creator doesn't show iOS system logs. On Android they go to logcat.
- **`false`**: RevenueCat SDK logging is disabled on every platform.

### Initiation

`mInit()` emits `sgInit`, and the driver initiates through it. On iOS and Android the driver configures RevenueCat and reports back through `sgInitiated` → `slInitiated` → `ARevenueCat::sgInitiated` once RevenueCat is configured. On macOS (no RevenueCat) `sgInitiated` comes at once.

The application waits for `sgInitiated` before loading QML:

```cpp
AAppConfig* oConfig = new AAppConfig(&oApplication);
ARB::ARevenueCat* oRevenueCat = new ARB::ARevenueCat(&oApplication);

{
    bool oInitFinished = false;
    QEventLoop oInitLoop;
    QObject::connect(oRevenueCat,&ARB::ARevenueCat::sgInitiated,&oInitLoop,[&]() {
	oInitFinished = true;
	oInitLoop.quit();
    });
    oRevenueCat->mInit(oConfig);
    if (!oInitFinished) oInitLoop.exec();
}

oEngine.rootContext()->setContextProperty("ARevenueCat",oRevenueCat);
```

### Public slots

| Slot | Description |
|---|---|
| `mConfigure()` | Configures RevenueCat |
| `mGetOfferings()` | Fetches offerings, result: `sgOfferingsReceived` |
| `mGetProducts()` | Returns the products of the current cached offering as `QList<QVariantMap>` with keys `RCIdentifier`, `SKIdentifier`, `Title`, `Description`, `Price`, `Currency` |
| `mSubscribe(inPackageId)` | Purchases the package whose store product ID is `inPackageId` |
| `mSubscribeWithRCProduct(inProductId)` | Purchases the package whose RevenueCat package ID is `inProductId` |
| `mRestore()` | Restores purchases, result: `sgRestored` |
| `mIsSubscribed(inEntitlementId)` | Checks an entitlement, result: `sgSubscriptionStatus` |
| `mManageSubscriptions()` | Opens subscription management: App Store sheet on iOS, Google Play on Android |
| `mLogIn(inUserId)` | Logs in a RevenueCat user, result: `sgLoggedIn` |
| `mLogOut()` | Logs out, result: `sgLoggedOut` |

### Signals

| Signal | Arguments |
|---|---|
| `sgInit` | `inApplicationID, inLogging` (to the driver) |
| `sgInitiated` | |
| `sgConfigured` | |
| `sgOfferingsReceived` | |
| `sgPurchaseSucceeded` | `inPackageId, inCustomerInfo` |
| `sgPurchaseCancelled` | `inPackageId` |
| `sgRestored` | `inCustomerInfo` |
| `sgSubscriptionStatus` | `inEntitlementId, inIsActive, inCustomerInfo` |
| `sgCustomerInfoUpdated` | `inCustomerInfo` |
| `sgLoggedIn` | `inUserId, inIsCreated, inCustomerInfo` |
| `sgLoggedOut` | `inCustomerInfo` |
| `sgError` | `inOperation, inMessage` |

`inCustomerInfo` is a `QVariantMap` with these keys:
- `AppUserID`
- `ActiveEntitlements` (list)
- `ActiveSubscriptions` (list)
- `Entitlements`: a list of maps with `Identifier`, `ProductIdentifier`, `IsActive`, `WillRenew` and `ExpirationDate` (ISO 8601).

### From QML (root context)

```qml
Connections {
    target: ARevenueCat;
    function onSgOfferingsReceived() { var oProducts = ARevenueCat.mGetProducts(); }
    function onSgError(inOperation, inMessage) { console.debug(inOperation, inMessage); }
}

Button { text: "Restore"; onClicked: ARevenueCat.mRestore(); }
```


## Using the QML wrapper: ARevenueCatQML

`ARevenueCatQML` is a static QML module, URI `ARevenueCatQML`, with the QML type `ARevenueCat`. The application creates and initiates the core as shown above, then passes it to the wrapper before loading QML:

```cpp
Q_IMPORT_QML_PLUGIN(ARevenueCatQMLPlugin)
...
ARB::ARevenueCatQML::mSetRevenueCat(oRevenueCat);
```

Link `ARevenueCatQML` and `ARevenueCatQMLplugin`:

```cmake
target_link_libraries(${A_NAME_APPLICATION} PRIVATE ARevenueCat ARevenueCatQML ARevenueCatQMLplugin)
```

In QML:

```qml
import ARevenueCatQML

ARevenueCat {
    id: oRevenueCat;
    onSgPurchaseSucceeded: (inPackageId) => { console.debug("Purchased", inPackageId); }
    onSgError: (inOperation, inMessage) => { console.debug(inOperation, inMessage); }
}

ListView {
    model: oRevenueCat.pProducts;
    delegate: Button {
	required property var modelData;
	text: modelData.Title + " " + modelData.Price;
	onClicked: oRevenueCat.mSubscribeWithRCProduct(modelData.RCIdentifier);
    }
}
```

Properties:
- `pIsConfigured`
- `pProducts`
- `pCustomerInfo`
- `pActiveEntitlements`
- `pLastError`

Methods (`Q_INVOKABLE`) have the same names as the core slots. Signals are the core signals without the customer info argument: the customer info is kept in `pCustomerInfo` instead.


## Platforms

### iOS

The Swift part (`arcdriveriosnative.swift`) exposes C functions with `@_cdecl`, and `ARCDriverIOS` calls them. No Objective-C++ is involved.

`fAddSwiftLibrary()` compiles Swift in a separate static library, `ARevenueCatSwift`, which doesn't link Qt, and links it into `ARevenueCat`. It also adds the RevenueCat framework search path and the Swift runtime link options for the application.

The application embeds `RevenueCat.framework` and adds the StoreKit configuration file.

### Android

`ARevenueBridge.java` calls RevenueCat on the Android main thread. It sends results back to C++ through the native method `mNativeEvent`, which `ARCDriverAndroid` registers.

The core library registers its Android files with `fAddAndroidLibrary()`. Every application that links `ARevenueCat`, directly or through `ARevenueCatQML`, gets them in its `QT_ANDROID_PACKAGE_SOURCE_DIR` as symlinks. The application's `CMakeLists.txt` calls nothing.

| File in `Driver/Android` | In the application package |
|---|---|
| `src/.../ARevenueBridge.java` | `src/.../ARevenueBridge.java` |
| `libs/purchases-defaults-release.aar` | `libs/purchases-defaults-release.aar` |
| `AndroidManifest.xml`, `proguard-arevenuecat.pro` | `libs/arevenuecat.aar` |
| `arevenuecat.gradle` | `aandroid/ARevenueCat/arevenuecat.gradle`, applied by the generated `aandroid.gradle` |

The application's `build.gradle` needs one line at its end:

```groovy
apply from: 'aandroid.gradle'
```

The symlinks are listed in the package's `.gitignore`, which `AAndroid.cmake` keeps up to date. The application's `AndroidManifest.xml` has the `com.android.vending.BILLING` permission.

### macOS

There is no RevenueCat on macOS: `ARCDriverMacOS` answers every operation with `sgError`.


## Demos

- **ARevenueCatDemo**: the core is registered in the root context as `ARevenueCat`.
- **ARevenueCatQMLDemo**: the QML type `ARevenueCat` from `ARevenueCatQML` is used.

Open `ARevenueCatDemo/CMakeLists.txt` or `ARevenueCatQMLDemo/CMakeLists.txt` in Qt Creator, select a Qt 6.12.1 kit and build.

## Author

* **Arboreus Systems** – [arboreus.systems](https://arboreus.systems)
* **Alexandr Kirilov** – [alexandr.kirilov.center](https://alexandr.kirilov.center/)

## Support developing 

If you like this module, you could be supporting it:
* via [![Tribute](https://img.shields.io/badge/Tribute-Donate-2CA5E0?style=flat)](https://web.tribute.tg/d/W0E)
* via [![Telegram](https://img.shields.io/badge/Telegram-Donate-26A5E4?style=flat&logo=telegram&logoColor=white)](https://t.me/tribute/app?startapp=dW0E)
* just by giving the star to this repository

## License

GNU Lesser General Public License v2.1, see `License`.