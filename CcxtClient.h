#pragma once
#ifndef CCXT_CLIENT_H
#define CCXT_CLIENT_H

#include "WhaleTypes.h"

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <string>

/**
 * CcxtClient fetches BTC/USDT data from a cryptocurrency exchange
 * using CCXT-compatible REST APIs (e.g. Binance).
 *
 * Two data streams:
 *   1) Klines (/api/v3/klines) — 1-minute OHLCV candles, polled every 5s
 *   2) AggTrades (/api/v3/aggTrades) — individual trades for whale
 *      detection and momentum analysis, polled every 3s
 */
class CcxtClient : public QObject
{
    Q_OBJECT

public:
    explicit CcxtClient(const std::string& exchange = "binance",
                        const std::string& symbol = "BTC/USDT",
                        int pollIntervalMs = 5000,
                        double whaleThreshold = 1.0,
                        double megaWhaleThreshold = 5.0,
                        QObject* parent = nullptr);
    ~CcxtClient();

    void start();
    void stop();
    bool isRunning() const;

    /// Fetch last N historical candles to seed the chart
    void fetchHistory(int limit = 60);

signals:
    // ── Candle signals (existing) ──
    void candlestickDataReady(QString time, double open, double high, double low, double close, long volume);
    void candlestickUpdate(QString time, double open, double high, double low, double close, long volume);

    // ── Whale & Momentum signals (new) ──
    void whaleDetected(WhaleEvent event);
    void momentumUpdate(MomentumSnapshot snapshot);   // partial, every poll cycle
    void momentumReady(MomentumSnapshot snapshot);    // completed minute

private slots:
    void onPollTimeout();
    void onTradesPollTimeout();
    void onNetworkReply(QNetworkReply* reply);

private:
    // ── Klines ──
    void parseKlines(const QByteArray& data, bool isHistory);
    QString buildKlineUrl(int limit) const;

    // ── AggTrades ──
    void parseAggTrades(const QByteArray& data);
    void processAggTrade(const AggTrade& trade);
    void flushMomentumSnapshot();
    QString buildAggTradesUrl() const;

    QNetworkAccessManager* m_manager;

    // ── Timers ──
    QTimer* m_pollTimer;
    QTimer* m_tradesPollTimer;
    int m_pollIntervalMs;
    int m_tradesPollIntervalMs = 3000;

    std::string m_exchange;
    std::string m_symbol;
    QString m_baseUrl;
    QString m_apiSymbol;  // "BTCUSDT" (no slash, for Binance API)

    // ── 1-minute candle aggregation (same pattern as TestCppClient) ──
    bool m_candleActive = false;
    std::string m_candleMinute = "";
    std::string m_candleTime = "";
    double m_candleOpen = 0;
    double m_candleHigh = 0;
    double m_candleLow = 0;
    double m_candleClose = 0;
    long m_candleVolume = 0;
    bool m_historyFetched = false;
    std::string m_lastEmittedMinute = "";  // dedup: avoid re-emitting same completed candle

    // ── Whale detection thresholds ──
    double m_whaleThreshold;        // >= this is a whale (BTC)
    double m_megaWhaleThreshold;    // >= this is a mega-whale (BTC)

    // ── Trade deduplication ──
    qint64 m_lastAggTradeId = 0;

    // ── Per-minute momentum accumulator ──
    std::string m_momentumMinute = "";
    MomentumSnapshot m_currentMomentum;
};

#endif // CCXT_CLIENT_H
