/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file tablemodel.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 16/12/2026 at 12:14:41
 * */// --------------------------------------------------------------


// Precompiled includes
#include <main_pch.h>

// System includes

// Application includes
#include <arevenuecat.h>
#include <aappconfig.h>

// Namespace
using namespace ARB;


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

	oEngine.rootContext()->setContextProperty("ARevenueCat",oRevenueCat);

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
