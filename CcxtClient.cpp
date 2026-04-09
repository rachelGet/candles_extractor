#include "CcxtClient.h"
#include "logs.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkRequest>
#include <QUrl>
#include <QDateTime>
#include <ctime>
#include <cmath>
#include <iostream>

extern Logger* globalLogger;

CcxtClient::CcxtClient(const std::string& exchange,
                       const std::string& symbol,
                       int pollIntervalMs,
                       double whaleThreshold,
                       double megaWhaleThreshold,
                       QObject* parent)
    : QObject(parent)
    , m_manager(new QNetworkAccessManager(this))
    , m_pollTimer(new QTimer(this))
    , m_tradesPollTimer(new QTimer(this))
    , m_pollIntervalMs(pollIntervalMs)
    , m_exchange(exchange)
    , m_symbol(symbol)
    , m_whaleThreshold(whaleThreshold)
    , m_megaWhaleThreshold(megaWhaleThreshold)
{
    // Build API symbol: "BTC/USDT" -> "BTCUSDT"
    m_apiSymbol = QString::fromStdString(symbol);
    m_apiSymbol.remove('/');

    // CCXT-compatible exchange base URLs
    if (exchange == "binance") {
        m_baseUrl = "https://api.binance.com";
    } else if (exchange == "bybit") {
        m_baseUrl = "https://api.bybit.com";
    } else {
        m_baseUrl = "https://api.binance.com";
    }

    connect(m_manager, &QNetworkAccessManager::finished,
            this, &CcxtClient::onNetworkReply);
    connect(m_pollTimer, &QTimer::timeout,
            this, &CcxtClient::onPollTimeout);
    connect(m_tradesPollTimer, &QTimer::timeout,
            this, &CcxtClient::onTradesPollTimeout);

    if (globalLogger) {
        globalLogger->log("CcxtClient initialized: " + exchange + " " + symbol
                         + " poll=" + std::to_string(pollIntervalMs) + "ms"
                         + " whale>=" + std::to_string(whaleThreshold)
                         + " mega>=" + std::to_string(megaWhaleThreshold));
    }
}

CcxtClient::~CcxtClient() {
    stop();
}

void CcxtClient::start() {
    if (globalLogger) {
        globalLogger->log("CcxtClient starting...");
    }
    fetchHistory(60);
    m_pollTimer->start(m_pollIntervalMs);
    m_tradesPollTimer->start(m_tradesPollIntervalMs);
}

void CcxtClient::stop() {
    m_pollTimer->stop();
    m_tradesPollTimer->stop();
}

bool CcxtClient::isRunning() const {
    return m_pollTimer->isActive();
}

// ─── URL Builders ───

QString CcxtClient::buildKlineUrl(int limit) const {
    return m_baseUrl + "/api/v3/klines?symbol=" + m_apiSymbol
           + "&interval=1m&limit=" + QString::number(limit);
}

QString CcxtClient::buildAggTradesUrl() const {
    // GET /api/v3/aggTrades?symbol=BTCUSDT&limit=1000[&fromId=N]
    QString url = m_baseUrl + "/api/v3/aggTrades?symbol=" + m_apiSymbol
                  + "&limit=1000";
    if (m_lastAggTradeId > 0) {
        url += "&fromId=" + QString::number(m_lastAggTradeId + 1);
    }
    return url;
}

// ─── Poll Timeouts ───

void CcxtClient::fetchHistory(int limit) {
    QString url = buildKlineUrl(limit);
    QNetworkRequest request{QUrl(url)};
    request.setAttribute(QNetworkRequest::User, QVariant("history"));

    if (globalLogger) {
        globalLogger->log("Fetching history: " + url.toStdString());
    }

    m_manager->get(request);
}

void CcxtClient::onPollTimeout() {
    QString url = buildKlineUrl(2);
    QNetworkRequest request{QUrl(url)};
    request.setAttribute(QNetworkRequest::User, QVariant("poll"));
    m_manager->get(request);
}

void CcxtClient::onTradesPollTimeout() {
    QString url = buildAggTradesUrl();
    QNetworkRequest request{QUrl(url)};
    request.setAttribute(QNetworkRequest::User, QVariant("aggtrades"));
    m_manager->get(request);
}

// ─── Network Reply Router ───

void CcxtClient::onNetworkReply(QNetworkReply* reply) {
    if (reply->error() != QNetworkReply::NoError) {
        if (globalLogger) {
            globalLogger->log("CCXT request error: " + reply->errorString().toStdString());
        }
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    QString reqType = reply->request().attribute(QNetworkRequest::User).toString();

    if (reqType == "aggtrades") {
        parseAggTrades(data);
    } else {
        bool isHistory = (reqType == "history");
        parseKlines(data, isHistory);
    }

    reply->deleteLater();
}

// ─── Kline Parsing (existing logic, unchanged) ───

void CcxtClient::parseKlines(const QByteArray& data, bool isHistory) {
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        if (globalLogger) {
            globalLogger->log("CCXT parse error: response is not a JSON array");
        }
        return;
    }

    QJsonArray klines = doc.array();

    for (int i = 0; i < klines.size(); ++i) {
        QJsonArray k = klines[i].toArray();
        if (k.size() < 6) continue;

        qint64 openTimeMs = k[0].toVariant().toLongLong();
        double open  = k[1].toString().toDouble();
        double high  = k[2].toString().toDouble();
        double low   = k[3].toString().toDouble();
        double close = k[4].toString().toDouble();
        double vol   = k[5].toString().toDouble();
        long volume  = static_cast<long>(vol);

        QDateTime dt = QDateTime::fromMSecsSinceEpoch(openTimeMs, Qt::UTC);
        QString fullTime = dt.toString("yyyy-MM-dd HH:mm:ss");
        std::string minutoActual = dt.toString("HH:mm").toStdString();

        if (isHistory) {
            bool isLastCandle = (i == klines.size() - 1);

            if (!isLastCandle) {
                emit candlestickDataReady(fullTime, open, high, low, close, volume);

                if (globalLogger) {
                    globalLogger->log("History candle: " + fullTime.toStdString()
                                     + " C=" + std::to_string(close));
                }
            } else {
                m_candleActive = true;
                m_candleMinute = minutoActual;
                m_candleTime = fullTime.toStdString();
                m_candleOpen = open;
                m_candleHigh = high;
                m_candleLow = low;
                m_candleClose = close;
                m_candleVolume = volume;

                emit candlestickUpdate(fullTime, open, high, low, close, volume);
            }
        } else {
            bool isLastKline = (i == klines.size() - 1);

            if (!isLastKline) {
                // Completed candle from Binance — emit only if we
                // haven't already emitted this exact minute.
                if (minutoActual != m_lastEmittedMinute) {
                    emit candlestickDataReady(fullTime, open, high, low, close, volume);
                    m_lastEmittedMinute = minutoActual;

                    if (globalLogger) {
                        globalLogger->log("Completed 1m candle: " + fullTime.toStdString()
                                         + " O=" + std::to_string(open)
                                         + " H=" + std::to_string(high)
                                         + " L=" + std::to_string(low)
                                         + " C=" + std::to_string(close)
                                         + " V=" + std::to_string(volume));
                    }
                }
            } else {
                // Currently forming candle — just track and update chart
                m_candleActive = true;
                m_candleMinute = minutoActual;
                m_candleTime = fullTime.toStdString();
                m_candleOpen = open;
                m_candleHigh = high;
                m_candleLow = low;
                m_candleClose = close;
                m_candleVolume = volume;

                emit candlestickUpdate(fullTime, open, high, low, close, volume);

                if (globalLogger) {
                    globalLogger->log("5s update: " + std::to_string(close) + " min=" + minutoActual);
                }
            }
        }
    }

    if (isHistory) {
        m_historyFetched = true;
        if (globalLogger) {
            globalLogger->log("History loaded: " + std::to_string(klines.size()) + " candles");
        }
    }
}

// ─── AggTrades Parsing & Whale Detection ───

void CcxtClient::parseAggTrades(const QByteArray& data) {
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        if (globalLogger) {
            globalLogger->log("AggTrades parse error: response is not a JSON array");
        }
        return;
    }

    QJsonArray trades = doc.array();
    if (trades.isEmpty()) return;

    for (int i = 0; i < trades.size(); ++i) {
        QJsonObject t = trades[i].toObject();

        AggTrade agg;
        agg.aggTradeId  = t["a"].toVariant().toLongLong();
        agg.price       = t["p"].toString().toDouble();
        agg.quantity    = t["q"].toString().toDouble();
        agg.timestampMs = t["T"].toVariant().toLongLong();
        agg.isBuyerMaker = t["m"].toBool();

        // Skip already-processed trades
        if (agg.aggTradeId <= m_lastAggTradeId) continue;

        processAggTrade(agg);
        m_lastAggTradeId = agg.aggTradeId;
    }

    // Emit partial momentum update once per poll cycle
    if (m_momentumMinute.length() > 0) {
        m_currentMomentum.netFlow = m_currentMomentum.buyVolume - m_currentMomentum.sellVolume;
        double totalVol = m_currentMomentum.buyVolume + m_currentMomentum.sellVolume;
        m_currentMomentum.avgTradeSize = (m_currentMomentum.tradeCount > 0)
            ? totalVol / m_currentMomentum.tradeCount : 0;
        emit momentumUpdate(m_currentMomentum);
    }
}

void CcxtClient::processAggTrade(const AggTrade& trade) {
    // Determine minute key
    QDateTime dt = QDateTime::fromMSecsSinceEpoch(trade.timestampMs, Qt::UTC);
    std::string minute = dt.toString("HH:mm").toStdString();

    // Minute boundary: flush previous momentum snapshot
    if (m_momentumMinute.length() > 0 && minute != m_momentumMinute) {
        flushMomentumSnapshot();
    }

    // Initialize new minute if needed
    if (m_momentumMinute.empty() || minute != m_momentumMinute) {
        m_momentumMinute = minute;
        m_currentMomentum = MomentumSnapshot();
        m_currentMomentum.minuteTime = QDateTime(dt.date(), QTime(dt.time().hour(), dt.time().minute(), 0), Qt::UTC);
    }

    // Accumulate: isBuyerMaker=true means taker SOLD, false means taker BOUGHT
    bool isBuy = !trade.isBuyerMaker;
    if (isBuy) {
        m_currentMomentum.buyVolume += trade.quantity;
    } else {
        m_currentMomentum.sellVolume += trade.quantity;
    }
    m_currentMomentum.tradeCount++;

    // Whale detection
    if (trade.quantity >= m_whaleThreshold) {
        WhaleEvent evt;
        evt.timestampMs = trade.timestampMs;
        evt.price       = trade.price;
        evt.quantity    = trade.quantity;
        evt.isBuy       = isBuy;
        evt.isMegaWhale = (trade.quantity >= m_megaWhaleThreshold);

        m_currentMomentum.whaleTradeCount++;
        if (isBuy) {
            m_currentMomentum.whaleBuyVolume += trade.quantity;
        } else {
            m_currentMomentum.whaleSellVolume += trade.quantity;
        }
        m_currentMomentum.whaleEvents.append(evt);

        emit whaleDetected(evt);

        if (globalLogger) {
            globalLogger->log(std::string(evt.isMegaWhale ? "MEGA-WHALE" : "Whale")
                             + " detected: " + std::to_string(trade.quantity) + " BTC"
                             + " @ " + std::to_string(trade.price)
                             + (isBuy ? " BUY" : " SELL"));
        }
    }
}

void CcxtClient::flushMomentumSnapshot() {
    m_currentMomentum.netFlow = m_currentMomentum.buyVolume - m_currentMomentum.sellVolume;
    double totalVol = m_currentMomentum.buyVolume + m_currentMomentum.sellVolume;
    m_currentMomentum.avgTradeSize = (m_currentMomentum.tradeCount > 0)
        ? totalVol / m_currentMomentum.tradeCount : 0;

    emit momentumReady(m_currentMomentum);

    if (globalLogger) {
        globalLogger->log("Momentum flush: "
                         + m_currentMomentum.minuteTime.toString("HH:mm").toStdString()
                         + " buy=" + std::to_string(m_currentMomentum.buyVolume)
                         + " sell=" + std::to_string(m_currentMomentum.sellVolume)
                         + " net=" + std::to_string(m_currentMomentum.netFlow)
                         + " whales=" + std::to_string(m_currentMomentum.whaleTradeCount));
    }
}
