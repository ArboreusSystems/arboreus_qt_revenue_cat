// ----------------------------------------------------------
/*!
	\qmltype
	\brief

	\list
	\li @notice Template file classes/file.h
	\li @copyright Arboreus (http://arboreus.systems)
	\li @author Alexandr Kirilov (http://alexandr.kirilov.me)
	\li @created 16/12/2026 at 13:23:54
	\endlist
*/
// ----------------------------------------------------------

// System includes
import QtQuick 6.2
import QtQuick.Controls 6.2
import QtQuick.Layouts 6.2

// Application includes
import ARevenueCatQML


// Application Main window
Window {

	property string oTitle: "Main Window ARevenueCatQMLDemo";

	id: oMainWindow;
	width: 640;
	height: 480;
	visible: true;
	title: qsTr(oTitle);

	function mLog(inMessage) {

		console.debug(inMessage);
		oLog.text = inMessage + "\n" + oLog.text;
	}

	ARevenueCat {

		id: oRevenueCat;

		onSgConfigured: () => { oMainWindow.mLog("Configured"); }
		onSgOfferingsReceived: () => { oMainWindow.mLog("Offerings received, products: " + oRevenueCat.pProducts.length); }
		onSgPurchaseSucceeded: (inPackageId) => { oMainWindow.mLog("Purchased " + inPackageId); }
		onSgPurchaseCancelled: (inPackageId) => { oMainWindow.mLog("Purchase cancelled " + inPackageId); }
		onSgRestored: () => { oMainWindow.mLog("Restored"); }
		onSgSubscriptionStatus: (inEntitlementId, inIsActive) => { oMainWindow.mLog(inEntitlementId + (inIsActive ? " is active" : " is not active")); }
		onSgLoggedIn: (inUserId, inIsCreated) => { oMainWindow.mLog("Logged in " + inUserId); }
		onSgLoggedOut: () => { oMainWindow.mLog("Logged out"); }
		onSgError: (inOperation, inMessage) => { oMainWindow.mLog("Error " + inOperation + ": " + inMessage); }
	}

	ColumnLayout {

		anchors.fill: parent;
		anchors.margins: 10;

		Text {

			id: oMainText;
			text: qsTr(oTitle);
		}

		Text {

			id: oStatus;
			Layout.fillWidth: true;
			wrapMode: Text.WordWrap;
			text: (oRevenueCat.pIsConfigured ? "Configured" : "Not configured") +
				", entitlements: [" + oRevenueCat.pActiveEntitlements.join(", ") + "]";
		}

		Flow {

			Layout.fillWidth: true;
			spacing: 5;

			Button { text: "Configure"; onClicked: oRevenueCat.mConfigure(); }
			Button { text: "Get offerings"; onClicked: oRevenueCat.mGetOfferings(); }
			Button { text: "Get products"; onClicked: oRevenueCat.mGetProducts(); }
			Button { text: "Restore"; onClicked: oRevenueCat.mRestore(); }
			Button { text: "Manage"; onClicked: oRevenueCat.mManageSubscriptions(); }
		}

		Flow {

			Layout.fillWidth: true;
			spacing: 5;

			TextField { id: oEntitlementId; placeholderText: "Entitlement ID"; }
			Button { text: "Is subscribed"; onClicked: oRevenueCat.mIsSubscribed(oEntitlementId.text); }
			TextField { id: oUserId; placeholderText: "User ID"; }
			Button { text: "Log in"; onClicked: oRevenueCat.mLogIn(oUserId.text); }
			Button { text: "Log out"; onClicked: oRevenueCat.mLogOut(); }
		}

		ListView {

			Layout.fillWidth: true;
			Layout.fillHeight: true;
			clip: true;
			model: oRevenueCat.pProducts
			delegate: Button {

				required property var modelData;

				width: ListView.view.width;
				text: modelData.Title + " " + modelData.Price;
				onClicked: oRevenueCat.mSubscribeWithRCProduct(modelData.RCIdentifier);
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
