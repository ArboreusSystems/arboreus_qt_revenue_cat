/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 26/11/2026 at 18:21:14
 * */// --------------------------------------------------------------

// Class header
#include "arevenuecat.h"

// Namespace
using namespace ARB;


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCat::ARevenueCat(QObject* parent) : QObject(parent) {

	_A_DEBUG << "ARevenueCat created";
}


// -----------
/*!
	\fn

	Doc.
*/

ARevenueCat::~ARevenueCat(void) {

	_A_DEBUG << "ARevenueCat deleted";
}


// -----------
/*!
	\fn

	Doc.
*/

void ARevenueCat::mInit(QObject* inConfig) {

	pConfig = qobject_cast<ARevenueCatConfig*>(inConfig);

	_A_DEBUG << "ARevenueCat initiated";

	emit this->sgInitiated();
}

