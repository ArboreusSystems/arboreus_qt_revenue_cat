// ----------------------------------------------------------
/*!
    \headerfile %{CN}
    \title
    \brief Template file files/cppheader/file.h

    \list
    \li @notice Template file classes/file.h
    \li @copyright Arboreus (http://arboreus.systems)
    \li @author Alexandr Kirilov (http://alexandr.kirilov.me)
    \li @created 13/12/2026 at 20:57:52
    \endlist
*/
// ----------------------------------------------------------

#ifndef AREVENUECATCONFIG_H
#define AREVENUECATCONFIG_H

// Precompiled includes
#include <arevenuecat_pch.h>

// System includes

// Application includes

// Constants and defintions

// Namespace
namespace ARB {

class ARevenueCatConfig {

	public:

		virtual QString ARevenueCatConfig_ApplicationID(void) = 0;
		virtual bool ARevenueCatConfig_Logging(void) = 0;
};

} // namespace ARB

Q_DECLARE_INTERFACE(ARB::ARevenueCatConfig,"ARB::ARevenueCatConfig/1.0")

#endif // AREVENUECATCONFIG_H
