#include "DaprCandleStore.h"
#include "logs.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkRequest>
#include <QUrl>
using namespace std;
extern Logger* globalLogger;

DaprCandleStore::DaprCandleStore(const string& daprHost,
                                 int daprPort,
                                 const string& storeName,
                                 QObject* parent, const string& appId)
    : QObject(parent), m_appId(appId)
    , m_manager(new QNetworkAccessManager(this))
{
    m_stateUrl = QString("http://%1:%2/v1.0/state/%3")
                     .arg(QString::fromStdString(daprHost))
                     .arg(daprPort)
                     .arg(QString::fromStdString(storeName));

    connect(m_manager, &QNetworkAccessManager::finished,
            this, &DaprCandleStore::onReplyFinished);

    if (globalLogger) {
        globalLogger->log("DaprCandleStore initialized -> " + m_stateUrl.toStdString());
    }
}

DaprCandleStore::~DaprCandleStore() {}

void DaprCandleStore::saveCandle(QString time, double open, double high,
                                 double low, double close, long volume)
{
    // Build a unique key from the candle timestamp: "candle-2025-04-06 14:30:00"
    QString key = "candle-" + time;
    key.replace(" ", "_");
    key.replace(":", "-");

    // Build the candle value object
    QJsonObject candleValue;
    candleValue["time"]   = time;
    candleValue["open"]   = open;
    candleValue["high"]   = high;
    candleValue["low"]    = low;
    candleValue["close"]  = close;
    candleValue["volume"] = static_cast<qint64>(volume);

    // Dapr state store expects: [{ "key": "...", "value": {...} }]
    QJsonObject stateEntry;
    stateEntry["key"]   = key;
    stateEntry["value"] = candleValue;

    QJsonArray stateArray;
    stateArray.append(stateEntry);

    QJsonDocument doc(stateArray);
    QByteArray payload = doc.toJson(QJsonDocument::Compact);

    // POST to Dapr state store
    QNetworkRequest request{QUrl(m_stateUrl)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("dapr-app-id", QByteArray::fromStdString(m_appId));
    m_manager->post(request, payload);

    if (globalLogger) {
        globalLogger->log("Dapr save candle: " + key.toStdString()
                          + " O=" + std::to_string(open)
                          + " H=" + std::to_string(high)
                          + " L=" + std::to_string(low)
                          + " C=" + std::to_string(close)
                          + " V=" + std::to_string(volume));
    }
}

void DaprCandleStore::onReplyFinished(QNetworkReply* reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        if (globalLogger) {
            globalLogger->log("Dapr state store error: "
                              + reply->errorString().toStdString());
        }
    } else {
        globalLogger-> log("Candles Data Correctly Store it");
    }
    reply->deleteLater();
}
