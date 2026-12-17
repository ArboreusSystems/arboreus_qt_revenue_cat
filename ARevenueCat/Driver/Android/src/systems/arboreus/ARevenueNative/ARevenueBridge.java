// ----------------------------------------------------------
/*!
	\class ARevenueBridge class
	\title
	\brief Java part of the ARevenueCat Android driver

	\list
	\li @notice Called from C++ (ARCDriverAndroid) with QJniObject.
	\li Results go back to C++ through the native method mNativeEvent
	\li as JSON objects {"Event": <name>, ...}.
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 14/11/2026 at 15:36:47
	\endlist
*/
// ----------------------------------------------------------

package systems.arboreus.ARevenueNative;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;

import androidx.annotation.NonNull;

import com.revenuecat.purchases.CustomerInfo;
import com.revenuecat.purchases.EntitlementInfo;
import com.revenuecat.purchases.LogHandler;
import com.revenuecat.purchases.LogLevel;
import com.revenuecat.purchases.Offering;
import com.revenuecat.purchases.Offerings;
import com.revenuecat.purchases.Package;
import com.revenuecat.purchases.PurchaseParams;
import com.revenuecat.purchases.Purchases;
import com.revenuecat.purchases.PurchasesConfiguration;
import com.revenuecat.purchases.PurchasesError;
import com.revenuecat.purchases.interfaces.LogInCallback;
import com.revenuecat.purchases.interfaces.PurchaseCallback;
import com.revenuecat.purchases.interfaces.ReceiveCustomerInfoCallback;
import com.revenuecat.purchases.interfaces.ReceiveOfferingsCallback;
import com.revenuecat.purchases.models.PricingPhase;
import com.revenuecat.purchases.models.StoreProduct;
import com.revenuecat.purchases.models.StoreTransaction;
import com.revenuecat.purchases.models.SubscriptionOption;

import org.json.JSONArray;
import org.json.JSONObject;

import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Date;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.TimeZone;


// Class definitions
public class ARevenueBridge {

	private static final String pLogTAG = "ARevenueBridge";
	private static final String pManageSubscriptionsURL = "https://play.google.com/store/account/subscriptions";
	private static volatile Offerings pCachedOfferings = null;
	private static volatile Context pContext = null;

	// Registered from C++ by ARCDriverAndroid
	private static native void mNativeEvent(String inJSON);


	// -----------
	/*!
		\fn

		Doc.
	*/

	private static void mSend(JSONObject inEvent) {

		try {
			mNativeEvent(inEvent.toString());
		} catch (UnsatisfiedLinkError inError) {
			Log.e(pLogTAG,"Native event receiver is not registered: " + inError.getMessage());
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	private static void mSendEvent(String inEvent) {

		try {
			JSONObject oEvent = new JSONObject();
			oEvent.put("Event",inEvent);
			mSend(oEvent);
		} catch (Exception inErrorCatched) {
			Log.e(pLogTAG,"Failed to serialize event " + inEvent + ": " + inErrorCatched.getMessage());
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	private static void mSendError(String inOperation, String inMessage) {

		Log.e(pLogTAG,"Error in " + inOperation + ": " + inMessage);

		try {
			JSONObject oEvent = new JSONObject();
			oEvent.put("Event","Error");
			oEvent.put("Operation",inOperation);
			oEvent.put("Message",inMessage);
			mSend(oEvent);
		} catch (Exception inErrorCatched) {
			Log.e(pLogTAG,"Failed to serialize error: " + inErrorCatched.getMessage());
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	private static void mSendCustomerInfo(String inEvent, CustomerInfo inCustomerInfo) {

		try {
			JSONObject oEvent = new JSONObject();
			oEvent.put("Event",inEvent);
			oEvent.put("CustomerInfo",mCustomerInfo(inCustomerInfo));
			mSend(oEvent);
		} catch (Exception inErrorCatched) {
			Log.e(pLogTAG,"Failed to serialize event " + inEvent + ": " + inErrorCatched.getMessage());
		}
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	private static JSONObject mCustomerInfo(CustomerInfo inCustomerInfo) throws Exception {

		JSONObject oOutput = new JSONObject();
		if (inCustomerInfo == null) return oOutput;

		SimpleDateFormat oDateFormat = new SimpleDateFormat("yyyy-MM-dd'T'HH:mm:ss'Z'",Locale.US);
		oDateFormat.setTimeZone(TimeZone.getTimeZone("UTC"));

		JSONArray oEntitlements = new JSONArray();
		for (Map.Entry<String,EntitlementInfo> iEntry : inCustomerInfo.getEntitlements().getAll().entrySet()) {
			EntitlementInfo iEntitlement = iEntry.getValue();
			JSONObject iEntitlementObject = new JSONObject();
			iEntitlementObject.put("Identifier",iEntitlement.getIdentifier());
			iEntitlementObject.put("ProductIdentifier",iEntitlement.getProductIdentifier());
			iEntitlementObject.put("IsActive",iEntitlement.isActive());
			iEntitlementObject.put("WillRenew",iEntitlement.getWillRenew());
			Date iExpirationDate = iEntitlement.getExpirationDate();
			if (iExpirationDate != null) {
				iEntitlementObject.put("ExpirationDate",oDateFormat.format(iExpirationDate));
			}
			oEntitlements.put(iEntitlementObject);
		}

		List<String> oActiveEntitlements = new ArrayList<>(inCustomerInfo.getEntitlements().getActive().keySet());
		Collections.sort(oActiveEntitlements);
		List<String> oActiveSubscriptions = new ArrayList<>(inCustomerInfo.getActiveSubscriptions());
		Collections.sort(oActiveSubscriptions);

		oOutput.put("AppUserID",inCustomerInfo.getOriginalAppUserId());
		oOutput.put("ActiveEntitlements",new JSONArray(oActiveEntitlements));
		oOutput.put("ActiveSubscriptions",new JSONArray(oActiveSubscriptions));
		oOutput.put("Entitlements",oEntitlements);

		return oOutput;
	}


	// -----------
	/*!
		\fn

		Runs RevenueCat calls on the Android main thread.
	*/

	private static void mRunOnMain(Runnable inRunnable) {

		new Handler(Looper.getMainLooper()).post(inRunnable);
	}


	// -----------
	/*!
		\fn

		Returns false and sends an error when RevenueCat isn't configured,
		Purchases.getSharedInstance() throws in this case.
	*/

	private static boolean mIsConfigured(String inOperation) {

		if (Purchases.isConfigured()) return true;
		mSendError(inOperation,"RevenueCat is not configured, call mConfigure() first");
		return false;
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mConfigure(Context inContext, String inAPIKey, boolean inLogging) {

		Log.d(pLogTAG,"ARevenueBridge.configure started");

		if (inAPIKey == null || inAPIKey.isEmpty()) {
			mSendError("Configure","Empty RevenueCat application ID");
			return;
		}

		pContext = inContext.getApplicationContext();

		mRunOnMain(() -> {

			// RevenueCat SDK logging: verbose to logcat, or disabled (no-op handler)
			if (inLogging) {
				Purchases.setLogLevel(LogLevel.VERBOSE);
			} else {
				Purchases.setLogLevel(LogLevel.ERROR);
				Purchases.setLogHandler(new LogHandler() {
					@Override public void v(@NonNull String inTag, @NonNull String inMessage) {}
					@Override public void d(@NonNull String inTag, @NonNull String inMessage) {}
					@Override public void i(@NonNull String inTag, @NonNull String inMessage) {}
					@Override public void w(@NonNull String inTag, @NonNull String inMessage) {}
					@Override public void e(@NonNull String inTag, @NonNull String inMessage, Throwable inThrowable) {}
				});
			}
			Purchases.configure(
				new PurchasesConfiguration.Builder(inContext.getApplicationContext(),inAPIKey).build()
			);
			Purchases.getSharedInstance().setUpdatedCustomerInfoListener(
				inCustomerInfo -> mSendCustomerInfo("CustomerInfoUpdated",inCustomerInfo)
			);
			Log.d(pLogTAG,"ARevenueBridge.configure finished");
			mSendEvent("Configured");
		});
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mGetOfferings() {

		Log.d(pLogTAG,"ARevenueBridge.getOfferings started");

		mRunOnMain(() -> {

			if (!mIsConfigured("GetOfferings")) return;

			Purchases.getSharedInstance().getOfferings(new ReceiveOfferingsCallback() {

				@Override
				public void onReceived(@NonNull Offerings inOfferings) {

					pCachedOfferings = inOfferings;
					Offering oCurrentOffering = inOfferings.getCurrent();
					if (oCurrentOffering != null) {
						Log.d(pLogTAG,"offerings.current.description: " + oCurrentOffering.getServerDescription());
						Log.d(pLogTAG,"offerings.current.identifier: " + oCurrentOffering.getIdentifier());
						Log.d(pLogTAG,"offerings.current.availablePackages: " + oCurrentOffering.getAvailablePackages());
					} else {
						Log.d(pLogTAG,"offerings.current is null");
					}
					mSendEvent("OfferingsReceived");
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("GetOfferings","Error while getting offerings from server: " + inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Products of the current cached offering as JSON array.
	*/

	public static String mGetProducts() {

		JSONArray oOutput = new JSONArray();

		Offerings oCachedOfferings = pCachedOfferings;
		if (oCachedOfferings == null || oCachedOfferings.getCurrent() == null) {
			Log.w(pLogTAG,"getProducts: cachedOfferings or current offering is null. Call getOfferings() first.");
			return oOutput.toString();
		}

		List<Package> oAvailablePackages = oCachedOfferings.getCurrent().getAvailablePackages();
		for (Package iPackage : oAvailablePackages) {

			StoreProduct iStoreProduct = iPackage.getProduct();

			String iIntroPriceString = "";
			SubscriptionOption iDefaultOption = iStoreProduct.getDefaultOption();
			if (iDefaultOption != null) {
				PricingPhase iIntroPhase = iDefaultOption.getIntroPhase();
				if (iIntroPhase != null) {
					iIntroPriceString = iIntroPhase.getPrice().getFormatted();
				} else if (iDefaultOption.getFreePhase() != null) {
					iIntroPriceString = iDefaultOption.getFreePhase().getPrice().getFormatted();
				}
			}

			String iSubscriptionGroupID = "";
			if (iDefaultOption != null) iSubscriptionGroupID = iDefaultOption.getId();

			Log.d(pLogTAG,"------------------------------------");
			Log.d(pLogTAG,"iStoreProduct.hashCode: " + iStoreProduct.hashCode());
			Log.d(pLogTAG,"iStoreProduct.currencyCode: " + iStoreProduct.getPrice().getCurrencyCode());
			Log.d(pLogTAG,"iStoreProduct.title: " + iStoreProduct.getTitle());
			Log.d(pLogTAG,"iStoreProduct.subscriptionOptions (discounts/offers): " + iStoreProduct.getSubscriptionOptions());
			Log.d(pLogTAG,"iStoreProduct.description: " + iStoreProduct.getDescription());
			Log.d(pLogTAG,"iStoreProduct.introductoryPriceString: " + iIntroPriceString);
			Log.d(pLogTAG,"iStoreProduct.price (amountMicros): " + iStoreProduct.getPrice().getAmountMicros());
			Log.d(pLogTAG,"iStoreProduct.id (productIdentifier): " + iStoreProduct.getId());
			Log.d(pLogTAG,"iStoreProduct.basePlanId (subscriptionGroup): " + iSubscriptionGroupID);
			Log.d(pLogTAG,"iStoreProduct.formattedPrice: " + iStoreProduct.getPrice().getFormatted());

			try {

				JSONObject iProduct = new JSONObject();
				iProduct.put("RCIdentifier",iPackage.getIdentifier());
				iProduct.put("SKIdentifier",iStoreProduct.getId());
				iProduct.put("Title",iStoreProduct.getTitle());
				iProduct.put("Description",iStoreProduct.getDescription());
				iProduct.put("Price",iStoreProduct.getPrice().getFormatted());
				iProduct.put("Currency",iStoreProduct.getPrice().getCurrencyCode());
				oOutput.put(iProduct);

			} catch (Exception inErrorCatched) {
				Log.e(pLogTAG,"Failed to serialize product JSON: " + inErrorCatched.getMessage());
			}
		}

		return oOutput.toString();
	}


	// -----------
	/*!
		\fn

		Purchases a package of the current cached offering: by store product
		ID when inIsRCIdentifier is false, by RevenueCat package ID otherwise.
	*/

	private static void mPurchase(String inOperation, Activity inActivity, String inID, boolean inIsRCIdentifier) {

		Log.d(pLogTAG,inOperation + ": " + inID);

		Offerings oCachedOfferings = pCachedOfferings;
		if (oCachedOfferings == null || oCachedOfferings.getCurrent() == null) {
			mSendError(inOperation,"No cached offerings, get offerings first");
			return;
		}

		Package oPackage = null;
		List<Package> oAvailablePackages = oCachedOfferings.getCurrent().getAvailablePackages();
		for (Package iPackage : oAvailablePackages) {
			Log.d(pLogTAG,"iPackage.identifier: " + iPackage.getIdentifier());
			String iID = inIsRCIdentifier ? iPackage.getIdentifier() : iPackage.getProduct().getId();
			if (iID.equals(inID)) {
				oPackage = iPackage;
				break;
			}
		}

		if (oPackage == null) {
			mSendError(inOperation,"No package " + inID + " in current offering");
			return;
		}

		final Package oTargetPackage = oPackage;
		inActivity.runOnUiThread(() -> {

			if (!mIsConfigured(inOperation)) return;

			PurchaseParams oParams = new PurchaseParams.Builder(inActivity,oTargetPackage).build();
			Purchases.getSharedInstance().purchase(oParams,new PurchaseCallback() {

				@Override
				public void onCompleted(@NonNull StoreTransaction inTransaction, @NonNull CustomerInfo inCustomerInfo) {

					Log.d(pLogTAG,"Purchase successful, active entitlements: " + inCustomerInfo.getEntitlements().getActive().keySet());
					try {
						JSONObject oEvent = new JSONObject();
						oEvent.put("Event","PurchaseSucceeded");
						oEvent.put("PackageID",inID);
						oEvent.put("CustomerInfo",mCustomerInfo(inCustomerInfo));
						mSend(oEvent);
					} catch (Exception inErrorCatched) {
						Log.e(pLogTAG,"Failed to serialize purchase: " + inErrorCatched.getMessage());
					}
				}

				@Override
				public void onError(@NonNull PurchasesError inError, boolean inUserCancelled) {

					if (inUserCancelled) {
						Log.d(pLogTAG,"Purchase canceled");
						try {
							JSONObject oEvent = new JSONObject();
							oEvent.put("Event","PurchaseCancelled");
							oEvent.put("PackageID",inID);
							mSend(oEvent);
						} catch (Exception inErrorCatched) {
							Log.e(pLogTAG,"Failed to serialize cancel: " + inErrorCatched.getMessage());
						}
						return;
					}
					mSendError(inOperation,inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Purchases the package whose store product ID is inPackageId.
	*/

	public static void mSubscribe(Activity inActivity, String inPackageId) {

		mPurchase("Subscribe",inActivity,inPackageId,false);
	}


	// -----------
	/*!
		\fn

		Purchases the package whose RevenueCat package ID is inProductId.
	*/

	public static void mSubscribeWithRCProduct(Activity inActivity, String inProductId) {

		mPurchase("SubscribeWithRCProduct",inActivity,inProductId,true);
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mRestore() {

		Log.d(pLogTAG,"ARevenueBridge.restore");

		mRunOnMain(() -> {

			if (!mIsConfigured("Restore")) return;

			Purchases.getSharedInstance().restorePurchases(new ReceiveCustomerInfoCallback() {

				@Override
				public void onReceived(@NonNull CustomerInfo inCustomerInfo) {

					mSendCustomerInfo("Restored",inCustomerInfo);
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("Restore","Error restoring purchases: " + inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mIsSubscribed(String inEntitlementId) {

		Log.d(pLogTAG,"ARevenueBridge.isSubscribed: " + inEntitlementId);

		mRunOnMain(() -> {

			if (!mIsConfigured("IsSubscribed")) return;

			Purchases.getSharedInstance().getCustomerInfo(new ReceiveCustomerInfoCallback() {

				@Override
				public void onReceived(@NonNull CustomerInfo inCustomerInfo) {

					EntitlementInfo oEntitlement = inCustomerInfo.getEntitlements().get(inEntitlementId);
					boolean oIsActive = oEntitlement != null && oEntitlement.isActive();
					try {
						JSONObject oEvent = new JSONObject();
						oEvent.put("Event","SubscriptionStatus");
						oEvent.put("EntitlementID",inEntitlementId);
						oEvent.put("IsActive",oIsActive);
						oEvent.put("CustomerInfo",mCustomerInfo(inCustomerInfo));
						mSend(oEvent);
					} catch (Exception inErrorCatched) {
						Log.e(pLogTAG,"Failed to serialize subscription status: " + inErrorCatched.getMessage());
					}
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("IsSubscribed","Error getting customer info: " + inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Opens Google Play subscription management: the customer's management
		URL from RevenueCat, or the Google Play subscriptions page.
	*/

	public static void mManageSubscriptions() {

		Log.d(pLogTAG,"ARevenueBridge.manageSubscriptions");

		mRunOnMain(() -> {

			if (!mIsConfigured("ManageSubscriptions")) return;

			Purchases.getSharedInstance().getCustomerInfo(new ReceiveCustomerInfoCallback() {

				@Override
				public void onReceived(@NonNull CustomerInfo inCustomerInfo) {

					Context oContext = pContext;
					if (oContext == null) {
						mSendError("ManageSubscriptions","No application context");
						return;
					}

					Uri oURL = inCustomerInfo.getManagementURL();
					if (oURL == null) {
						oURL = Uri.parse(pManageSubscriptionsURL + "?package=" + oContext.getPackageName());
					}

					try {
						Intent oIntent = new Intent(Intent.ACTION_VIEW,oURL);
						oIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
						oContext.startActivity(oIntent);
					} catch (Exception inErrorCatched) {
						mSendError("ManageSubscriptions","Failed to open subscription management: " + inErrorCatched.getMessage());
					}
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("ManageSubscriptions","Error getting customer info: " + inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mLogIn(String inUserId) {

		Log.d(pLogTAG,"ARevenueBridge.logIn: " + inUserId);

		mRunOnMain(() -> {

			if (!mIsConfigured("LogIn")) return;

			Purchases.getSharedInstance().logIn(inUserId,new LogInCallback() {

				@Override
				public void onReceived(@NonNull CustomerInfo inCustomerInfo, boolean inCreated) {

					try {
						JSONObject oEvent = new JSONObject();
						oEvent.put("Event","LoggedIn");
						oEvent.put("UserID",inUserId);
						oEvent.put("IsCreated",inCreated);
						oEvent.put("CustomerInfo",mCustomerInfo(inCustomerInfo));
						mSend(oEvent);
					} catch (Exception inErrorCatched) {
						Log.e(pLogTAG,"Failed to serialize log in: " + inErrorCatched.getMessage());
					}
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("LogIn",inError.getMessage());
				}
			});
		});
	}


	// -----------
	/*!
		\fn

		Doc.
	*/

	public static void mLogOut() {

		Log.d(pLogTAG,"ARevenueBridge.logOut");

		mRunOnMain(() -> {

			if (!mIsConfigured("LogOut")) return;

			Purchases.getSharedInstance().logOut(new ReceiveCustomerInfoCallback() {

				@Override
				public void onReceived(@NonNull CustomerInfo inCustomerInfo) {

					mSendCustomerInfo("LoggedOut",inCustomerInfo);
				}

				@Override
				public void onError(@NonNull PurchasesError inError) {

					mSendError("LogOut",inError.getMessage());
				}
			});
		});
	}
}
