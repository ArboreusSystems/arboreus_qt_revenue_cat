// ----------------------------------------------------------
/*!
	\headerfile ARevenueCatQML
	\title
	\brief QML wrapper for the ARevenueCat core library

	\list
	\li @notice QML type "ARevenueCat" of module ARevenueCatQML.
	\li The application creates the core ARB::ARevenueCat, initiates it
	\li and passes it with ARevenueCatQML::mSetRevenueCat() before loading QML,
	\li every ARevenueCat created in QML wraps this core.
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 16/12/2026 at 13:23:02
	\endlist
*/
// ----------------------------------------------------------

#ifndef AREVENUECATQML_H
#define AREVENUECATQML_H

// Precompiled includes
#include <arevenuecatqml_pch.h>

// System includes

// Application includes
#include <alogger.h>
#include <arevenuecat.h>

// Namespace
namespace ARB {

// Class definitions
class ARevenueCatQML : public QObject {

	Q_OBJECT
	QML_NAMED_ELEMENT(ARevenueCat)

	Q_PROPERTY(bool pIsConfigured READ mIsConfigured NOTIFY sgIsConfiguredChanged)
	Q_PROPERTY(QVariantList pProducts READ mProducts NOTIFY sgProductsChanged)
	Q_PROPERTY(QVariantMap pCustomerInfo READ mCustomerInfo NOTIFY sgCustomerInfoChanged)
	Q_PROPERTY(QStringList pActiveEntitlements READ mActiveEntitlements NOTIFY sgCustomerInfoChanged)
	Q_PROPERTY(QString pLastError READ mLastError NOTIFY sgLastErrorChanged)

	public:

		explicit ARevenueCatQML(QObject* parent = nullptr);
		virtual ~ARevenueCatQML(void);

		static void mSetRevenueCat(ARevenueCat* inRevenueCat);

		bool mIsConfigured(void) const;
		QVariantList mProducts(void) const;
		QVariantMap mCustomerInfo(void) const;
		QStringList mActiveEntitlements(void) const;
		QString mLastError(void) const;

		Q_INVOKABLE void mConfigure(void);
		Q_INVOKABLE void mGetOfferings(void);
		Q_INVOKABLE QVariantList mGetProducts(void);
		Q_INVOKABLE void mSubscribe(const QString& inPackageId);
		Q_INVOKABLE void mSubscribeWithRCProduct(const QString& inProductId);
		Q_INVOKABLE void mRestore(void);
		Q_INVOKABLE void mIsSubscribed(const QString& inEntitlementId);
		Q_INVOKABLE void mManageSubscriptions(void);
		Q_INVOKABLE void mLogIn(const QString& inUserId);
		Q_INVOKABLE void mLogOut(void);

	signals:

		void sgIsConfiguredChanged(void);
		void sgProductsChanged(void);
		void sgCustomerInfoChanged(void);
		void sgLastErrorChanged(void);

		void sgConfigured(void);
		void sgOfferingsReceived(void);
		void sgPurchaseSucceeded(const QString& inPackageId);
		void sgPurchaseCancelled(const QString& inPackageId);
		void sgRestored(void);
		void sgSubscriptionStatus(const QString& inEntitlementId, bool inIsActive);
		void sgLoggedIn(const QString& inUserId, bool inIsCreated);
		void sgLoggedOut(void);
		void sgError(const QString& inOperation, const QString& inMessage);

	private:

		static QPointer<ARevenueCat> pSharedRevenueCat;

		QPointer<ARevenueCat> pRevenueCat;
		bool pConfigured = false;
		QVariantList pProductList;
		QVariantMap pCustomerInfoMap;
		QString pLastErrorString;

		bool mHasRevenueCat(const QString& inOperation);
		void mUpdateCustomerInfo(const QVariantMap& inCustomerInfo);
		void mSetLastError(const QString& inError);
};

} // namespace ARB

#endif // AREVENUECATQML_H
