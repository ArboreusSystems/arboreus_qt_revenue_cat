/* -------------------------------------------------------------------
 *  @doc
 *  @notice Template file apch.h
 *
 *  @copyright Arboreus (http://arboreus.systems)
 *  @author Alexandr Kirilov (http://alexandr.kirilov.me)
 *  @created 26/11/2026 at 18:21:14
 * */// --------------------------------------------------------------

#ifndef AREVENUECAT_H_PCH
#define AREVENUECAT_H_PCH

#if defined __cplusplus

#pragma once

// System includes
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <QVariantMap>
#include <QVariantList>
#include <QList>
#include <QPointer>
#include <QMutex>
#include <QMutexLocker>
#include <QMetaObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>

// Android includes
#if defined(Q_OS_ANDROID)
#include <QCoreApplication>
#include <QJniObject>
#include <QJniEnvironment>
#endif

// Application includes

// Constants and defintions

// Namespace


#endif // defined __cplusplus

#endif // AREVENUECAT_H_PCH
