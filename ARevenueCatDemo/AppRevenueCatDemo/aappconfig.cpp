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

	Doc.
*/

QString AAppConfig::ARevenueCatConfig_ApplicationID(void) {

	return QStringLiteral(A_REVENUECAT_APPLICATION_ID);
}


// -----------
/*!
	\fn

	Doc.
*/

bool AAppConfig::ARevenueCatConfig_Logging(void) {

	return true;
}
