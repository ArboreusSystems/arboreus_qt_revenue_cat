/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 16/12/2026 at 13:23:54
 * */// --------------------------------------------------------------


// Precompiled includes
#include <main_pch.h>

// System includes

// Application includes
#include <arevenuecat.h>
#include <arevenuecatqml.h>
#include <aappconfig.h>

// Namesapce
using namespace ARB;

// Static QML module ARevenueCatQML
Q_IMPORT_QML_PLUGIN(ARevenueCatQMLPlugin)


// Qt Quick Application
int main(int inCounter, char *inArguments[]) {

	QGuiApplication oApplication(inCounter, inArguments);
	QQmlApplicationEngine oEngine;

	AAppConfig* oConfig = new AAppConfig(&oApplication);
	ARevenueCat* oRevenueCat = new ARevenueCat(&oApplication);

	{
		bool oInitFinished = false;
		QEventLoop oInitLoop;
		QObject::connect(
			oRevenueCat,&ARevenueCat::sgInitiated,
			&oInitLoop,[&]() {
				oInitFinished = true;
				oInitLoop.quit();
			}
		);
		oRevenueCat->mInit(oConfig);
		if (!oInitFinished) oInitLoop.exec();
	}

	ARevenueCatQML::mSetRevenueCat(oRevenueCat);

	const QUrl oURL = QUrl(QStringLiteral("qrc:/Main.qml"));
	QObject::connect(
		&oEngine, &QQmlApplicationEngine::objectCreationFailed,
		&oApplication, []() {
			QCoreApplication::exit(-1);
		},
		Qt::QueuedConnection
	);
	oEngine.load(oURL);

	return oApplication.exec();
}
