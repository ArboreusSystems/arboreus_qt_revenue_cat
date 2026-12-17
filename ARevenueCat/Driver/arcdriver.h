// ----------------------------------------------------------
/*!
	\headerfile ARCDriver
	\title
	\brief Template file wizard/classes/cpp/file.h

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 17/12/2026 at 14:28:49
	\endlist
*/
// ----------------------------------------------------------
#ifndef ARCDRIVER_H
#define ARCDRIVER_H

// Precompiled includes
#include <arevenuecat_pch.h>

// System includes

// Application includes
#include <alogger.h>

// Constants and definitions

// Namesapces
namespace ARB {

// Class definitions
class ARCDriver : public QObject {

	Q_OBJECT

	public:

		explicit ARCDriver(QObject* parent = nullptr);
		virtual ~ARCDriver(void);

		virtual void mConfigure(void);
		virtual void mGetOfferings(void);
		virtual QList<QVariantMap> mGetProducts(void);
		virtual void mSubscribe(const QString& inPackageId);
		virtual void mSubscribeWithRCProduct(const QString& inProductId);
		virtual void mRestore(void);
		virtual void mIsSubscribed(const QString& inEntitlementId);
		virtual void mManageSubscriptions(void);
		virtual void mLogIn(const QString& inUserId);
		virtual void mLogOut(void);

		void mProcessNativeEvent(const QString& inJSON);

		static QList<QVariantMap> mProductsFromJSON(const QString& inJSON);

	public slots:

		virtual void mInit(const QString& inApplicationID, bool inLogging);

	signals:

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

	protected:

		QString pApplicationID;
		bool pLogging = true;
		bool pInitiating = false;

		void mUndefinedPlatform(const QString& inOperation);
};

} // namespace ARB

#endif // ARCDRIVER_H
