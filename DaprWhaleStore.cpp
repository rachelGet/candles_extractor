#include "DaprWhaleStore.h"
#include "logs.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkRequest>
#include <QUrl>

extern Logger* globalLogger;

DaprWhaleStore::DaprWhaleStore(const std::string& daprHost,
                               int daprPort,
                               const std::string& storeName,
                               QObject* parent, const std::string& appId)
    : QObject(parent), m_appId(appId)
    , m_manager(new QNetworkAccessManager(this))
{
    m_stateUrl = QString("http://%1:%2/v1.0/state/%3")
                     .arg(QString::fromStdString(daprHost))
                     .arg(daprPort)
                     .arg(QString::fromStdString(storeName));

    connect(m_manager, &QNetworkAccessManager::finished,
            this, &DaprWhaleStore::onReplyFinished);

    if (globalLogger) {
        globalLogger->log("DaprWhaleStore initialized -> " + m_stateUrl.toStdString());
    }
}

DaprWhaleStore::~DaprWhaleStore() {}

void DaprWhaleStore::postState(const QString& key, const QJsonObject& value) {
    QJsonObject stateEntry;
    stateEntry["key"]   = key;
    stateEntry["value"] = value;

    QJsonArray stateArray;
    stateArray.append(stateEntry);

    QJsonDocument doc(stateArray);
    QByteArray payload = doc.toJson(QJsonDocument::Compact);

    QNetworkRequest request{QUrl(m_stateUrl)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("dapr-app-id", QByteArray::fromStdString(m_appId));

    m_manager->post(request, payload);
}

void DaprWhaleStore::saveWhaleEvent(WhaleEvent event) {
    QString key = "whale-" + QString::number(event.timestampMs);

    QJsonObject val;
    val["timestampMs"] = event.timestampMs;
    val["price"]       = event.price;
    val["quantity"]    = event.quantity;
    val["isBuy"]       = event.isBuy;
    val["isMegaWhale"] = event.isMegaWhale;

    postState(key, val);

    if (globalLogger) {
        globalLogger->log("WHALE " + key.toStdString()
                         + " " + std::to_string(event.quantity) + " BTC"
                         + (event.isBuy ? " BUY" : " SELL"));
    }
}

void DaprWhaleStore::saveMomentumSnapshot(MomentumSnapshot snapshot) {
    QString timeStr = snapshot.minuteTime.toString("yyyy-MM-dd_HH-mm");
    QString key = "MOMENTUM -" + timeStr;

    QJsonObject val;
    val["minuteTime"]       = snapshot.minuteTime.toString("yyyy-MM-dd HH:mm:ss");
    val["buyVolume"]        = snapshot.buyVolume;
    val["sellVolume"]       = snapshot.sellVolume;
    val["netFlow"]          = snapshot.netFlow;
    val["tradeCount"]       = snapshot.tradeCount;
    val["avgTradeSize"]     = snapshot.avgTradeSize;
    val["whaleTradeCount"]  = snapshot.whaleTradeCount;
    val["whaleBuyVolume"]   = snapshot.whaleBuyVolume;
    val["whaleSellVolume"]  = snapshot.whaleSellVolume;

    postState(key, val);

    if (globalLogger) {
        globalLogger->log("Dapr save momentum: " + key.toStdString()
                         + " net=" + std::to_string(snapshot.netFlow)
                         + " whales=" + std::to_string(snapshot.whaleTradeCount));
    }
}

void DaprWhaleStore::onReplyFinished(QNetworkReply* reply) {
    if (reply->error() != QNetworkReply::NoError) {
        if (globalLogger) {
            globalLogger->log("Dapr whale store error: "
                              + reply->errorString().toStdString());
        }
    } else {
        globalLogger->log("Whales Data Correctly Store it");
    
    }
    reply->deleteLater();
}
