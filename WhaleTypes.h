#pragma once
#ifndef WHALE_TYPES_H
#define WHALE_TYPES_H

#include <QDateTime>
#include <QVector>
#include <QMetaType>

/// A single aggregated trade from Binance /api/v3/aggTrades
struct AggTrade {
    qint64  aggTradeId;     // "a" — aggregate trade ID
    double  price;          // "p"
    double  quantity;       // "q" — in base asset (BTC)
    qint64  timestampMs;    // "T"
    bool    isBuyerMaker;   // "m" — true = taker sold (SELL pressure),
                            //        false = taker bought (BUY pressure)
};

/// A whale event: a single large trade that crossed the threshold
struct WhaleEvent {
    qint64  timestampMs;
    double  price;
    double  quantity;       // in BTC
    bool    isBuy;          // !isBuyerMaker = buy pressure
    bool    isMegaWhale;    // quantity >= megaWhaleThreshold
};

/// Per-minute momentum snapshot, aligned to CandleData by minute key
struct MomentumSnapshot {
    QDateTime minuteTime;
    double  buyVolume    = 0;   // sum of qty where taker bought (!isBuyerMaker)
    double  sellVolume   = 0;   // sum of qty where taker sold  (isBuyerMaker)
    double  netFlow      = 0;   // buyVolume - sellVolume
    int     tradeCount   = 0;
    double  avgTradeSize = 0;   // (buyVolume + sellVolume) / tradeCount
    int     whaleTradeCount   = 0;
    double  whaleBuyVolume    = 0;
    double  whaleSellVolume   = 0;
    QVector<WhaleEvent> whaleEvents;
};

Q_DECLARE_METATYPE(WhaleEvent)
Q_DECLARE_METATYPE(MomentumSnapshot)

#endif // WHALE_TYPES_H
