#include "CcxtClient.h"
#include "ChartWindow.h"
#include "DaprCandleStore.h"
#include "DaprWhaleStore.h"
#include "WhaleTypes.h"
#include "logs.h"

#include <QApplication>
#include <QFile>
#include <QDir>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>

using namespace std;

Logger* globalLogger = nullptr;

static void loadStyleSheet(QApplication &app) {
    // Look for style.qss next to the executable, then in the source directory
    QStringList paths = {
        QCoreApplication::applicationDirPath() + "/style.qss",
        QCoreApplication::applicationDirPath() + "/../../style.qss",
        "style.qss"
    };
    for (const auto &path : paths) {
        QFile f(path);
        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            app.setStyleSheet(f.readAll());
            f.close();
            if (globalLogger) globalLogger->log("Loaded stylesheet: " + path.toStdString());
            return;
        }
    }
    if (globalLogger) globalLogger->log("No style.qss found, using defaults");
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    // Register custom types for signal/slot system
    qRegisterMetaType<WhaleEvent>("WhaleEvent");
    qRegisterMetaType<MomentumSnapshot>("MomentumSnapshot");

    globalLogger = new Logger("logfile.txt");
    globalLogger->log("--- Candles Extraction Active ---");

    loadStyleSheet(app);

    // Configuration from args or defaults
    std::string exchange = argc > 1 ? argv[1] : "binance";
    std::string symbol   = argc > 2 ? argv[2] : "BTC/USDT";
    int pollMs           = argc > 3 ? atoi(argv[3]) : 5000;

    ChartWindow w;
    CcxtClient client(exchange, symbol, pollMs);
    DaprCandleStore daprStore;      // Dapr sidecar on localhost:3500, store "candlestore"
    DaprWhaleStore whaleStore;      // Dapr sidecar on localhost:3500, store "whalestore"

    // ── Candle signals → chart display + persistence ──
    QObject::connect(&client, &CcxtClient::candlestickDataReady, &w, &ChartWindow::onNewCandle);
    QObject::connect(&client, &CcxtClient::candlestickUpdate, &w, &ChartWindow::onUpdateCandle);
    QObject::connect(&client, &CcxtClient::candlestickDataReady, &daprStore, &DaprCandleStore::saveCandle);

    // ── Whale & Momentum signals → chart display ──
    QObject::connect(&client, &CcxtClient::whaleDetected, &w, &ChartWindow::onWhaleDetected);
    QObject::connect(&client, &CcxtClient::momentumUpdate, &w, &ChartWindow::onMomentumUpdate);
    QObject::connect(&client, &CcxtClient::momentumReady,
                     &w, &ChartWindow::onMomentumReady);

    // ── Whale & Momentum signals → Dapr persistence ──
    QObject::connect(&client, &CcxtClient::whaleDetected,
                     &whaleStore, &DaprWhaleStore::saveWhaleEvent);
    QObject::connect(&client, &CcxtClient::momentumReady,
                     &whaleStore, &DaprWhaleStore::saveMomentumSnapshot);

    w.show();

    cout << "CCXT Extractor: " << exchange << " " << symbol
         << " (poll " << pollMs << "ms)" << endl;

    // Start fetching candles + trades (history + poll loops)
    client.start();

    return app.exec();
}
