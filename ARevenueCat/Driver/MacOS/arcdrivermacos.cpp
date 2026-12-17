// ----------------------------------------------------------
/*!
	\class ARCDriverMacOS
	\title
	\brief Template file files/cppheader/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 14:41:39
	\endlist
*/
// ----------------------------------------------------------

// Class header
#include "arcdrivermacos.h"

// Namespace
using namespace ARB;


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverMacOS::ARCDriverMacOS(QObject* parent) : ARCDriver(parent) {

	_A_DEBUG << "ARCDriverMacOS created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARCDriverMacOS::~ARCDriverMacOS(void) {

	_A_DEBUG << "ARCDriverMacOS deleted";
}
