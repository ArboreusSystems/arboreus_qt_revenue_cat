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
#include <arcdriver.h>

// MacOS includes
#if defined(Q_OS_MACOS)
#include <arcdrivermacos.h>
#endif

// IOS includes
#if defined(Q_OS_IOS)
#include <arcdriverios.h>
#endif

// Android includes
#if defined(Q_OS_ANDROID)
#include <arcdriverandroid.h>
#endif


// Namesapces
namespace ARB {

// Class definitions
class ARevenueCat : public QObject {

	Q_OBJECT

	public:

		explicit ARevenueCat(QObject* parent = nullptr);
		virtual ~ARevenueCat(void);

		void mInit(QObject* inConfig);

	public slots:

		void slInitiated(void);

		void mConfigure(void);
		void mGetOfferings(void);
		QList<QVariantMap> mGetProducts(void);
		void mSubscribe(const QString& inPackageId);
		void mSubscribeWithRCProduct(const QString& inProductId);
		void mRestore(void);
		void mIsSubscribed(const QString& inEntitlementId);
		void mManageSubscriptions(void);
		void mLogIn(const QString& inUserId);
		void mLogOut(void);

	signals:

		void sgInit(const QString& inApplicationID, bool inLogging);
		void sgInitiated(void);
		void sgConfigured(void);
		void sgOfferingsReceived(void);
		void sgPurchaseSucceeded(const QString& inPackageId, const QVariantMap& inCustomerInfo);
		void sgPurchaseCancelled(const QString& inPackageId);
		void sgRestored(const QVariantMap& inCustomerInfo);
		void sgSubscriptionStatus(const QString& inEntitlementId, bool inIsActive, const QVariantMap& inCustomerInfo);
		void sgCustomerInfoUpdated(const QVariantMap& inCustomerInfo);
		void sgLoggedIn(const QString& inUserId, bool inIsCreated, const QVariantMap& inCustomerInfo);
		void sgLoggedOut(const QVariantMap& inCustomerInfo);
		void sgError(const QString& inOperation, const QString& inMessage);

	private:

		ARevenueCatConfig* pConfig = nullptr;
		ARCDriver* pDriver = nullptr;
};

} // namespace ARB

#endif // AREVENUECAT_H
