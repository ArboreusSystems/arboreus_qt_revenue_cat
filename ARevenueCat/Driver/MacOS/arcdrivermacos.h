// ----------------------------------------------------------
/*!
	\headerfile ARCDriverMacOS
	\title
	\brief Template file wizard/classes/cpp/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 14:41:39
	\endlist
*/
// ----------------------------------------------------------
#ifndef ARCDRIVERMACOS_H
#define ARCDRIVERMACOS_H

// Precompiled includes
#include <arevenuecat_pch.h>

// System includes

// Application includes
#include <alogger.h>
#include <arcdriver.h>

// Constants and definitions

// Namesapces
namespace ARB {

// Class definitions
class ARCDriverMacOS : public ARCDriver {

	Q_OBJECT

	public:

		explicit ARCDriverMacOS(QObject* parent = nullptr);
		virtual ~ARCDriverMacOS(void);
};

} // namespace ARB

#endif // ARCDRIVERMACOS_H
