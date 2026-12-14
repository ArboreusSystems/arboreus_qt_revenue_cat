// ----------------------------------------------------------
/*!
	\headerfile ARevenueCat
	\title
	\brief Template file wizard/classes/cpp/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 26/11/2026 at 18:21:14
	\endlist
*/
// ----------------------------------------------------------

#ifndef AREVENUECAT_H
#define AREVENUECAT_H

// Precompiled includes
#include <arevenuecat_pch.h>

// System includes

// Application includes
#include <alogger.h>
#include <arevenuecatconfig.h>

// Namesapces
namespace ARB {

// Class definitions
class ARevenueCat : public QObject {

	Q_OBJECT

	public:

		explicit ARevenueCat(QObject* parent = nullptr);
		virtual ~ARevenueCat(void);

		void mInit(QObject* inConfig);

	signals:

		void sgInitiated(void);

	private:

		ARevenueCatConfig* pConfig = nullptr;
};

} // namespace ARB

#endif // AREVENUECAT_H
