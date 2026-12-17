// ----------------------------------------------------------
/*!
	\headerfile ARCDriverIOSNative
	\title
	\brief C interface of the Swift part of the iOS driver

	\list
	\li @notice Functions are implemented in arcdriveriosnative.swift
	\li with @_cdecl, so C++ calls Swift without Objective-C++.
	\li Events go back to C++ through the callback as JSON objects
	\li {"Event": <name>, ...}, always on the main thread.
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 16:00:00
	\endlist
*/
// ----------------------------------------------------------

#ifndef ARCDRIVERIOSNATIVE_H
#define ARCDRIVERIOSNATIVE_H

#ifdef __cplusplus
extern "C" {
#endif

// Event callback, inJSON is valid only during the call
typedef void (*ARCIOSEventCallback)(const char* inJSON);

void fARCIOSSetEventCallback(ARCIOSEventCallback inCallback);

// Log callback for RevenueCat and Swift part logs, any thread,
// inLevel: 0 debug, 1 info, 2 warning, 3 error, inMessage valid only during the call
typedef void (*ARCIOSLogCallback)(int inLevel, const char* inMessage);

void fARCIOSSetLogCallback(ARCIOSLogCallback inCallback);

// inLogging: 1 RevenueCat SDK logs to the log callback, 0 RevenueCat SDK logging disabled
void fARCIOSConfigure(const char* inApplicationID, int inLogging);
void fARCIOSGetOfferings(void);

// Returns JSON array of products, caller releases it with free()
char* fARCIOSGetProducts(void);

void fARCIOSSubscribe(const char* inProductID);
void fARCIOSSubscribeWithRCProduct(const char* inPackageID);
void fARCIOSRestore(void);
void fARCIOSIsSubscribed(const char* inEntitlementID);
void fARCIOSManageSubscriptions(void);
void fARCIOSLogIn(const char* inUserID);
void fARCIOSLogOut(void);

#ifdef __cplusplus
}
#endif

#endif // ARCDRIVERIOSNATIVE_H
