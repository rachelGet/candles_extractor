#pragma once
#ifndef DAPR_CANDLE_STORE_H
#define DAPR_CANDLE_STORE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <string>

/**
 * DaprCandleStore sends completed 1-minute candlestick data to a Dapr sidecar,
 * which persists it in the MSSQL state store component ("candlestore").
 *
 * Dapr state store HTTP API:
 *   POST http://localhost:<daprPort>/v1.0/state/<storeName>
 *   Body: [{ "key": "...", "value": {...} }]
 */
class DaprCandleStore : public QObject
{
    Q_OBJECT

public:
    explicit DaprCandleStore(const std::string& daprHost = "127.0.0.1",
                             int daprPort = 3501,
                             const std::string& storeName = "candlestore",
                             QObject* parent = nullptr, const std::string& appId = "ccxtextractor");
    ~DaprCandleStore();

public slots:
    /// Called when a completed 1-minute candle is ready
    void saveCandle(QString time, double open, double high,
                    double low, double close, long volume);

private slots:
    void onReplyFinished(QNetworkReply* reply);

private:
    QNetworkAccessManager* m_manager;
    QString m_stateUrl;  // e.g. "http://127.0.0.1:3500/v1.0/state/candlestore"
    std::string m_appId;
};

#endif // DAPR_CANDLE_STORE_H
