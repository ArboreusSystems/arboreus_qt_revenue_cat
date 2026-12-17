// ----------------------------------------------------------
/*!
	\headerfile ARCDriverIOS
	\title
	\brief Template file wizard/classes/cpp/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 15:06:51
	\endlist
*/
// ----------------------------------------------------------
#ifndef ARCDRIVERIOS_H
#define ARCDRIVERIOS_H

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
class ARCDriverIOS : public ARCDriver {

	Q_OBJECT

	public:

		explicit ARCDriverIOS(QObject* parent = nullptr);
		virtual ~ARCDriverIOS(void);

		void mInit(const QString& inApplicationID, bool inLogging) override;
		void mConfigure(void) override;
		void mGetOfferings(void) override;
		QList<QVariantMap> mGetProducts(void) override;
		void mSubscribe(const QString& inPackageId) override;
		void mSubscribeWithRCProduct(const QString& inProductId) override;
		void mRestore(void) override;
		void mIsSubscribed(const QString& inEntitlementId) override;
		void mManageSubscriptions(void) override;
		void mLogIn(const QString& inUserId) override;
		void mLogOut(void) override;
};

} // namespace ARB

#endif // ARCDRIVERIOS_H
