// ----------------------------------------------------------
/*!
	\headerfile AAppConfig
	\title
	\brief Application configuration for ARevenueCat

	\list
	\li @notice Implements ARB::ARevenueCatConfig, passed to ARevenueCat::mInit()
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 18:00:00
	\endlist
*/
// ----------------------------------------------------------

#ifndef AAPPCONFIG_H
#define AAPPCONFIG_H

// Precompiled includes
#include <main_pch.h>

// System includes

// Application includes
#include <arevenuecatconfig.h>

// Class definitions
class AAppConfig : public QObject, public ARB::ARevenueCatConfig {

	Q_OBJECT
	Q_INTERFACES(ARB::ARevenueCatConfig)

	public:

		explicit AAppConfig(QObject* parent = nullptr);
		virtual ~AAppConfig(void);

		QString ARevenueCatConfig_ApplicationID(void) override;
		bool ARevenueCatConfig_Logging(void) override;
};

#endif // AAPPCONFIG_H
