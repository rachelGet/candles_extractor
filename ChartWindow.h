#ifndef CHARTWINDOW_H
#define CHARTWINDOW_H

#include "WhaleTypes.h"

#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <QPixmap>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVector>
#include <QDateTime>
#include <QMouseEvent>
#include <QWheelEvent>

struct CandleData {
    QDateTime time;
    double open;
    double high;
    double low;
    double close;
    long volume;
};

class ChartWidget : public QWidget {
    Q_OBJECT

    // ── Theme colors exposed to QSS via qproperty-* ──
    Q_PROPERTY(QColor colorBg            READ colorBg            WRITE setColorBg)
    Q_PROPERTY(QColor colorPanelBg       READ colorPanelBg       WRITE setColorPanelBg)
    Q_PROPERTY(QColor colorGrid          READ colorGrid          WRITE setColorGrid)
    Q_PROPERTY(QColor colorGridSub       READ colorGridSub       WRITE setColorGridSub)
    Q_PROPERTY(QColor colorAxisLine      READ colorAxisLine      WRITE setColorAxisLine)
    Q_PROPERTY(QColor colorText          READ colorText          WRITE setColorText)
    Q_PROPERTY(QColor colorTextBright    READ colorTextBright    WRITE setColorTextBright)
    Q_PROPERTY(QColor colorBull          READ colorBull          WRITE setColorBull)
    Q_PROPERTY(QColor colorBear          READ colorBear          WRITE setColorBear)
    Q_PROPERTY(QColor colorBullDim       READ colorBullDim       WRITE setColorBullDim)
    Q_PROPERTY(QColor colorBearDim       READ colorBearDim       WRITE setColorBearDim)
    Q_PROPERTY(QColor colorGuideBull     READ colorGuideBull     WRITE setColorGuideBull)
    Q_PROPERTY(QColor colorGuideBear     READ colorGuideBear     WRITE setColorGuideBear)
    Q_PROPERTY(QColor colorCrosshair     READ colorCrosshair     WRITE setColorCrosshair)
    Q_PROPERTY(QColor colorTooltipBg     READ colorTooltipBg     WRITE setColorTooltipBg)
    Q_PROPERTY(QColor colorLabelBg       READ colorLabelBg       WRITE setColorLabelBg)
    Q_PROPERTY(QColor colorVolLine       READ colorVolLine       WRITE setColorVolLine)
    Q_PROPERTY(QColor colorVolFillTop    READ colorVolFillTop    WRITE setColorVolFillTop)
    Q_PROPERTY(QColor colorVolFillBot    READ colorVolFillBot    WRITE setColorVolFillBot)
    Q_PROPERTY(QColor colorWhaleBuy      READ colorWhaleBuy      WRITE setColorWhaleBuy)
    Q_PROPERTY(QColor colorWhaleSell     READ colorWhaleSell     WRITE setColorWhaleSell)
    Q_PROPERTY(QColor colorMegaWhale     READ colorMegaWhale     WRITE setColorMegaWhale)
    Q_PROPERTY(QColor colorWhaleRing     READ colorWhaleRing     WRITE setColorWhaleRing)
    Q_PROPERTY(QColor colorMomentumBuy   READ colorMomentumBuy   WRITE setColorMomentumBuy)
    Q_PROPERTY(QColor colorMomentumSell  READ colorMomentumSell  WRITE setColorMomentumSell)
    Q_PROPERTY(QColor colorMomentumLine  READ colorMomentumLine  WRITE setColorMomentumLine)
    Q_PROPERTY(QColor colorFlowZeroLine  READ colorFlowZeroLine  WRITE setColorFlowZeroLine)
    Q_PROPERTY(QString fontFamily        READ fontFamily         WRITE setFontFamily)
    Q_PROPERTY(int fontSize              READ fontSize           WRITE setFontSize)

public:
    explicit ChartWidget(QWidget *parent = nullptr);
    void addCandle(const CandleData &candle);
    void updateLastCandle(const CandleData &candle);
    void addWhaleEvent(const WhaleEvent &evt);
    void addMomentumSnapshot(const MomentumSnapshot &snap);
    void updateMomentumSnapshot(const MomentumSnapshot &snap);

    // ── QSS property accessors — existing ──
    QColor colorBg()         const { return m_colorBg; }
    QColor colorPanelBg()    const { return m_colorPanelBg; }
    QColor colorGrid()       const { return m_colorGrid; }
    QColor colorGridSub()    const { return m_colorGridSub; }
    QColor colorAxisLine()   const { return m_colorAxisLine; }
    QColor colorText()       const { return m_colorText; }
    QColor colorTextBright() const { return m_colorTextBright; }
    QColor colorBull()       const { return m_colorBull; }
    QColor colorBear()       const { return m_colorBear; }
    QColor colorBullDim()    const { return m_colorBullDim; }
    QColor colorBearDim()    const { return m_colorBearDim; }
    QColor colorGuideBull()  const { return m_colorGuideBull; }
    QColor colorGuideBear()  const { return m_colorGuideBear; }
    QColor colorCrosshair()  const { return m_colorCrosshair; }
    QColor colorTooltipBg()  const { return m_colorTooltipBg; }
    QColor colorLabelBg()    const { return m_colorLabelBg; }
    QColor colorVolLine()    const { return m_colorVolLine; }
    QColor colorVolFillTop() const { return m_colorVolFillTop; }
    QColor colorVolFillBot() const { return m_colorVolFillBot; }
    QString fontFamily()     const { return m_fontFamily; }
    int fontSize()           const { return m_fontSize; }

    // ── QSS property accessors — whale & momentum ──
    QColor colorWhaleBuy()      const { return m_colorWhaleBuy; }
    QColor colorWhaleSell()     const { return m_colorWhaleSell; }
    QColor colorMegaWhale()     const { return m_colorMegaWhale; }
    QColor colorWhaleRing()     const { return m_colorWhaleRing; }
    QColor colorMomentumBuy()   const { return m_colorMomentumBuy; }
    QColor colorMomentumSell()  const { return m_colorMomentumSell; }
    QColor colorMomentumLine()  const { return m_colorMomentumLine; }
    QColor colorFlowZeroLine()  const { return m_colorFlowZeroLine; }

    // ── Setters — existing ──
    void setColorBg(const QColor &c)         { m_colorBg = c; m_cacheDirty = true; }
    void setColorPanelBg(const QColor &c)    { m_colorPanelBg = c; m_cacheDirty = true; }
    void setColorGrid(const QColor &c)       { m_colorGrid = c; m_cacheDirty = true; }
    void setColorGridSub(const QColor &c)    { m_colorGridSub = c; m_cacheDirty = true; }
    void setColorAxisLine(const QColor &c)   { m_colorAxisLine = c; m_cacheDirty = true; }
    void setColorText(const QColor &c)       { m_colorText = c; m_cacheDirty = true; }
    void setColorTextBright(const QColor &c) { m_colorTextBright = c; m_cacheDirty = true; }
    void setColorBull(const QColor &c)       { m_colorBull = c; m_cacheDirty = true; }
    void setColorBear(const QColor &c)       { m_colorBear = c; m_cacheDirty = true; }
    void setColorBullDim(const QColor &c)    { m_colorBullDim = c; m_cacheDirty = true; }
    void setColorBearDim(const QColor &c)    { m_colorBearDim = c; m_cacheDirty = true; }
    void setColorGuideBull(const QColor &c)  { m_colorGuideBull = c; m_cacheDirty = true; }
    void setColorGuideBear(const QColor &c)  { m_colorGuideBear = c; m_cacheDirty = true; }
    void setColorCrosshair(const QColor &c)  { m_colorCrosshair = c; m_cacheDirty = true; }
    void setColorTooltipBg(const QColor &c)  { m_colorTooltipBg = c; m_cacheDirty = true; }
    void setColorLabelBg(const QColor &c)    { m_colorLabelBg = c; m_cacheDirty = true; }
    void setColorVolLine(const QColor &c)    { m_colorVolLine = c; m_cacheDirty = true; }
    void setColorVolFillTop(const QColor &c) { m_colorVolFillTop = c; m_cacheDirty = true; }
    void setColorVolFillBot(const QColor &c) { m_colorVolFillBot = c; m_cacheDirty = true; }
    void setFontFamily(const QString &f)     { m_fontFamily = f; m_cacheDirty = true; }
    void setFontSize(int s)                  { m_fontSize = s; m_cacheDirty = true; }

    // ── Setters — whale & momentum ──
    void setColorWhaleBuy(const QColor &c)     { m_colorWhaleBuy = c; m_cacheDirty = true; }
    void setColorWhaleSell(const QColor &c)    { m_colorWhaleSell = c; m_cacheDirty = true; }
    void setColorMegaWhale(const QColor &c)    { m_colorMegaWhale = c; m_cacheDirty = true; }
    void setColorWhaleRing(const QColor &c)    { m_colorWhaleRing = c; m_cacheDirty = true; }
    void setColorMomentumBuy(const QColor &c)  { m_colorMomentumBuy = c; m_cacheDirty = true; }
    void setColorMomentumSell(const QColor &c) { m_colorMomentumSell = c; m_cacheDirty = true; }
    void setColorMomentumLine(const QColor &c) { m_colorMomentumLine = c; m_cacheDirty = true; }
    void setColorFlowZeroLine(const QColor &c) { m_colorFlowZeroLine = c; m_cacheDirty = true; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void rebuildCache();
    void drawGrid(QPainter &p, const QRectF &pa, const QRectF &va,
                  const QRectF &wa, const QRectF &ma);
    void drawCandles(QPainter &p, const QRectF &area);
    void drawVolume(QPainter &p, const QRectF &area);
    void drawWhaleMarkers(QPainter &p, const QRectF &area);
    void drawMomentum(QPainter &p, const QRectF &area);
    void drawPriceGuide(QPainter &p, const QRectF &area);
    void drawPriceAxis(QPainter &p, const QRectF &area);
    void drawVolumeAxis(QPainter &p, const QRectF &area);
    void drawTimeAxis(QPainter &p, const QRectF &area);
    void drawCrosshair(QPainter &p, const QRectF &pa, const QRectF &va,
                       const QRectF &wa, const QRectF &ma);

    void recalcRange();
    int visibleCandleCount() const;
    double priceToY(double price, const QRectF &area) const;

    // ── Candle data ──
    QVector<CandleData> m_candles;

    // ── Whale & Momentum data ──
    QVector<MomentumSnapshot> m_momentumData;  // parallel to m_candles
    double m_maxNetFlow = 0;
    double m_maxWhaleQty = 0;

    int m_scrollOffset;
    double m_priceMin, m_priceMax;
    long m_volumeMax;
    double m_candleWidth;

    bool m_dragging;
    QPoint m_lastMousePos;
    QPoint m_crosshairPos;
    bool m_crosshairActive;

    // Double-buffer cache
    QPixmap m_cache;
    bool m_cacheDirty;

    // ── Layout: 4-panel chart ──
    static constexpr int kLeftMargin = 64;
    static constexpr int kRightMargin = 130;
    static constexpr int kTopMargin = 12;
    static constexpr int kBottomMargin = 32;
    static constexpr double kPriceHeightPct    = 0.54;
    static constexpr double kGapPct            = 0.02;
    static constexpr double kVolumeHeightPct   = 0.14;
    static constexpr double kGap2Pct           = 0.02;
    static constexpr double kWhaleHeightPct    = 0.10;
    static constexpr double kGap3Pct           = 0.02;
    static constexpr double kMomentumHeightPct = 0.10;

    QRectF priceArea() const;
    QRectF volumeArea() const;
    QRectF whaleArea() const;
    QRectF momentumArea() const;

    // ── Theme colors (defaults = TradingView dark, overridden by QSS) ──
    QColor m_colorBg           = QColor("#131722");
    QColor m_colorPanelBg      = QColor("#1e222d");
    QColor m_colorGrid         = QColor("#2a2e39");
    QColor m_colorGridSub      = QColor("#222630");
    QColor m_colorAxisLine     = QColor("#363a45");
    QColor m_colorText         = QColor("#787b86");
    QColor m_colorTextBright   = QColor("#d1d4dc");
    QColor m_colorBull         = QColor("#26a69a");
    QColor m_colorBear         = QColor("#ef5350");
    QColor m_colorBullDim      = QColor(38, 166, 154, 60);
    QColor m_colorBearDim      = QColor(239, 83, 80, 60);
    QColor m_colorGuideBull    = QColor("#059669");
    QColor m_colorGuideBear    = QColor("#dc2626");
    QColor m_colorCrosshair    = QColor("#9598a1");
    QColor m_colorTooltipBg    = QColor(30, 34, 45, 220);
    QColor m_colorLabelBg      = QColor("#363a45");
    QColor m_colorVolLine      = QColor(100, 181, 246, 160);
    QColor m_colorVolFillTop   = QColor(100, 181, 246, 50);
    QColor m_colorVolFillBot   = QColor(100, 181, 246, 8);
    QColor m_colorWhaleBuy     = QColor(0, 230, 118, 180);
    QColor m_colorWhaleSell    = QColor(255, 82, 82, 180);
    QColor m_colorMegaWhale    = QColor(255, 215, 0, 220);
    QColor m_colorWhaleRing    = QColor(255, 255, 255, 100);
    QColor m_colorMomentumBuy  = QColor(38, 166, 154, 140);
    QColor m_colorMomentumSell = QColor(239, 83, 80, 140);
    QColor m_colorMomentumLine = QColor(156, 39, 176, 160);
    QColor m_colorFlowZeroLine = QColor(120, 123, 134, 80);
    QString m_fontFamily       = "sans-serif";
    int m_fontSize             = 11;
};

class ChartWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit ChartWindow(QWidget *parent = nullptr);

public slots:
    void onNewCandle(QString time, double o, double h, double l, double c, long v);
    void onUpdateCandle(QString time, double o, double h, double l, double c, long v);
    void onWhaleDetected(WhaleEvent evt);
    void onMomentumUpdate(MomentumSnapshot snap);
    void onMomentumReady(MomentumSnapshot snap);

private:
    ChartWidget *m_chartWidget;
};

#endif
