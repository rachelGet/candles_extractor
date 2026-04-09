#pragma once
#ifndef DAPR_WHALE_STORE_H
#define DAPR_WHALE_STORE_H

#include "WhaleTypes.h"

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <string>

/**
 * DaprWhaleStore persists whale events and per-minute momentum snapshots
 * to the Dapr sidecar state store ("whalestore" → MSSQL).
 *
 * Dapr state store HTTP API:
 *   POST http://localhost:<daprPort>/v1.0/state/<storeName>
 *   Body: [{ "key": "...", "value": {...} }]
 */
class DaprWhaleStore : public QObject
{
    Q_OBJECT

public:
    explicit DaprWhaleStore(const std::string& daprHost = "127.0.0.1",
                            int daprPort = 3501,
                            const std::string& storeName = "whalestore",
                            QObject* parent = nullptr, const std::string& appId="ccxtextractor");
    ~DaprWhaleStore();

public slots:
    void saveWhaleEvent(WhaleEvent event);
    void saveMomentumSnapshot(MomentumSnapshot snapshot);

private slots:
    void onReplyFinished(QNetworkReply* reply);

private:
    void postState(const QString& key, const QJsonObject& value);

    QNetworkAccessManager* m_manager;
    QString m_stateUrl;
    std::string m_appId;

};

#endif // DAPR_WHALE_STORE_H
