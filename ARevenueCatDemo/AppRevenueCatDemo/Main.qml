// ----------------------------------------------------------
/*!
	\qmltype
	\brief

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 16/12/2026 at 12:14:41
	\endlist
*/
// ----------------------------------------------------------

// System includes
import QtQuick;
import QtQuick.Controls;
import QtQuick.Layouts;


// Application Main window
Window {

	property string oTitle: "AppRevenueCatDemo";

	id: oMainWindow;
	width: 640;
	height: 480;
	visible: true;
	title: qsTr(oTitle);

	function mLog(inMessage) {

		console.debug(inMessage);
		oLog.text = inMessage + "\n" + oLog.text;
	}

	function mUpdateProducts() {

		var oList = ARevenueCat.mGetProducts();
		oProducts.clear();
		for (var i = 0; i < oList.length; i++) {
			oProducts.append({
				pRCIdentifier: oList[i].RCIdentifier,
				pTitle: oList[i].Title,
				pPrice: oList[i].Price
			});
		}
		oMainWindow.mLog("Products: " + oProducts.count);
	}

	Connections {

		target: ARevenueCat;

		function onSgConfigured() {

			oMainWindow.mLog("Configured");
		}

		function onSgOfferingsReceived() {

			oMainWindow.mLog("Offerings received");
			oMainWindow.mUpdateProducts();
		}

		function onSgPurchaseSucceeded(inPackageId,inCustomerInfo) {

			oMainWindow.mLog("Purchased " + inPackageId);
		}

		function onSgPurchaseCancelled(inPackageId) {

			oMainWindow.mLog("Purchase cancelled " + inPackageId);
		}

		function onSgRestored(inCustomerInfo) {

			oMainWindow.mLog("Restored, entitlements: [" + inCustomerInfo.ActiveEntitlements.join(", ") + "]");
		}

		function onSgSubscriptionStatus(inEntitlementId,inIsActive,inCustomerInfo) {

			oMainWindow.mLog(inEntitlementId + (inIsActive ? " is active" : " is not active"));
		}

		function onSgCustomerInfoUpdated(inCustomerInfo) {

			oMainWindow.mLog("Customer info updated");
		}

		function onSgLoggedIn(inUserId,inIsCreated,inCustomerInfo) {

			oMainWindow.mLog("Logged in " + inUserId);
		}

		function onSgLoggedOut(inCustomerInfo) {

			oMainWindow.mLog("Logged out");
		}

		function onSgError(inOperation,inMessage) {

			oMainWindow.mLog("Error " + inOperation + ": " + inMessage);
		}
	}

	ColumnLayout {

		anchors.fill: parent;
		anchors.margins: 10;

		Text {

			id: oMainText;
			text: qsTr(oTitle);
		}

		Flow {

			Layout.fillWidth: true;
			spacing: 5;

			Button {

				text: "Configure";
				onClicked: ARevenueCat.mConfigure();
			}

			Button {

				text: "Get offerings";
				onClicked: ARevenueCat.mGetOfferings();
			}

			Button {

				text: "Get products";
				onClicked: oMainWindow.mUpdateProducts();
			}

			Button {

				text: "Restore";
				onClicked: ARevenueCat.mRestore();
			}

			Button {

				text: "Manage";
				onClicked: ARevenueCat.mManageSubscriptions();
			}
		}

		Flow {

			Layout.fillWidth: true;
			spacing: 5;

			TextField {

				id: oEntitlementId;
				placeholderText: "Entitlement ID";
			}

			Button {

				text: "Is subscribed";
				onClicked: ARevenueCat.mIsSubscribed(oEntitlementId.text);
			}

			TextField {

				id: oUserId;
				placeholderText: "User ID";
			}

			Button {

				text: "Log in";
				onClicked: ARevenueCat.mLogIn(oUserId.text);
			}

			Button {

				text: "Log out";
				onClicked: ARevenueCat.mLogOut();
			}
		}

		ListView {

			Layout.fillWidth: true;
			Layout.fillHeight: true;
			clip: true;

			model: ListModel {

				id: oProducts;
			}

			delegate: Button {

				required property string pRCIdentifier;
				required property string pTitle;
				required property string pPrice;

				width: ListView.view.width;
				text: pTitle + " " + pPrice;
				onClicked: ARevenueCat.mSubscribeWithRCProduct(pRCIdentifier);
			}
		}

		Text {

			id: oLog;
			Layout.fillWidth: true;
			Layout.preferredHeight: 100;
			clip: true;
			wrapMode: Text.WordWrap;
		}
	}
}
