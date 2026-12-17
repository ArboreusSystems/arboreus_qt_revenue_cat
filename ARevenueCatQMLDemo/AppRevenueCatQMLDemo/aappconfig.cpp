/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 17/12/2026 at 18:00:00
 * */// --------------------------------------------------------------

// Class header
#include "aappconfig.h"


// -----------
/*!
	\fn

	Doc.
*/

AAppConfig::AAppConfig(QObject* parent) : QObject(parent) {}


// -----------
/*!
	\fn

	Doc.
*/

AAppConfig::~AAppConfig(void) {}


// -----------
/*!
	\fn

	RevenueCat public API key of the current platform, defined by CMake
	from RevenueCat.conf.cmake.
*/

QString AAppConfig::ARevenueCatConfig_ApplicationID(void) {

	return QStringLiteral(A_REVENUECAT_APPLICATION_ID);
}


// -----------
/*!
	\fn

	RevenueCat SDK logging: true outputs RevenueCat logs to the console,
	false disables them.
*/

bool AAppConfig::ARevenueCatConfig_Logging(void) {

	return true;
}
