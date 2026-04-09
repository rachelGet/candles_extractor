#include "ChartWindow.h"
#include <QPainterPath>
#include <algorithm>
#include <cmath>

// ─── ChartWindow ───

ChartWindow::ChartWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("CCXT BTC/USDT - Real Time Candles");
    resize(1800, 900);
    m_chartWidget = new ChartWidget(this);
    setCentralWidget(m_chartWidget);
}

static CandleData parse(const QString &t, double o, double h, double l, double c, long v) {
    CandleData d;
    d.time = QDateTime::fromString(t, "yyyy-MM-dd HH:mm:ss");
    if (!d.time.isValid()) d.time = QDateTime::fromString(t, "yyyy-MM-dd H:mm:ss");
    if (!d.time.isValid()) d.time = QDateTime::fromString(t, "yyyyMMdd-HH:mm:ss");
    d.open = o; d.high = h; d.low = l; d.close = c; d.volume = v;
    return d;
}

void ChartWindow::onNewCandle(QString t, double o, double h, double l, double c, long v) {
    m_chartWidget->addCandle(parse(t, o, h, l, c, v));
}
void ChartWindow::onUpdateCandle(QString t, double o, double h, double l, double c, long v) {
    m_chartWidget->updateLastCandle(parse(t, o, h, l, c, v));
}
void ChartWindow::onWhaleDetected(WhaleEvent evt) {
    m_chartWidget->addWhaleEvent(evt);
}
void ChartWindow::onMomentumUpdate(MomentumSnapshot snap) {
    m_chartWidget->updateMomentumSnapshot(snap);
}
void ChartWindow::onMomentumReady(MomentumSnapshot snap) {
    m_chartWidget->addMomentumSnapshot(snap);
}

// ─── ChartWidget ───

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent), m_scrollOffset(0), m_priceMin(0), m_priceMax(0),
      m_volumeMax(0), m_candleWidth(14), m_dragging(false),
      m_crosshairActive(false), m_cacheDirty(true)
{
    setMinimumSize(400, 300);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::CrossCursor);
}

static CandleData sanitize(CandleData c) {
    double hi = qMax(c.open, c.close), lo = qMin(c.open, c.close);
    double th = hi * 0.02; if (th < 1) th = 1;
    if (c.high > hi + th) c.high = hi + th;
    if (c.low  < lo - th) c.low  = lo - th;
    c.high = qMax(c.high, hi);
    c.low  = qMin(c.low,  lo);
    return c;
}

void ChartWidget::addCandle(const CandleData &candle) {
    m_candles.append(sanitize(candle));
    // Keep momentum vector in sync (pad with empty snapshot if no data yet)
    while (m_momentumData.size() < m_candles.size()) {
        MomentumSnapshot empty;
        empty.minuteTime = m_candles[m_momentumData.size()].time;
        m_momentumData.append(empty);
    }
    int vis = visibleCandleCount();
    if (m_candles.size() > vis) m_scrollOffset = m_candles.size() - vis;
    recalcRange();
    m_cacheDirty = true;
    update();
}

void ChartWidget::updateLastCandle(const CandleData &candle) {
    if (m_candles.isEmpty()) { addCandle(candle); return; }
    m_candles.last() = sanitize(candle);
    recalcRange();
    m_cacheDirty = true;
    update();
}

void ChartWidget::addWhaleEvent(const WhaleEvent &evt) {
    // Find the matching minute in m_momentumData and add the event there
    QDateTime evtMin = QDateTime::fromMSecsSinceEpoch(evt.timestampMs, Qt::UTC);
    evtMin.setTime(QTime(evtMin.time().hour(), evtMin.time().minute(), 0));

    for (int i = m_momentumData.size() - 1; i >= 0; --i) {
        if (m_momentumData[i].minuteTime == evtMin) {
            m_momentumData[i].whaleEvents.append(evt);
            break;
        }
    }
    m_cacheDirty = true;
    update();
}

void ChartWidget::addMomentumSnapshot(const MomentumSnapshot &snap) {
    // Find matching candle minute and replace the momentum entry
    for (int i = m_momentumData.size() - 1; i >= 0; --i) {
        if (m_momentumData[i].minuteTime == snap.minuteTime) {
            // Preserve whale events already tracked via addWhaleEvent
            MomentumSnapshot merged = snap;
            if (merged.whaleEvents.isEmpty() && !m_momentumData[i].whaleEvents.isEmpty()) {
                merged.whaleEvents = m_momentumData[i].whaleEvents;
            }
            m_momentumData[i] = merged;
            recalcRange();
            m_cacheDirty = true;
            update();
            return;
        }
    }
    // No matching candle yet — append
    m_momentumData.append(snap);
    recalcRange();
    m_cacheDirty = true;
    update();
}

void ChartWidget::updateMomentumSnapshot(const MomentumSnapshot &snap) {
    // Update the last momentum entry (current forming minute)
    if (m_momentumData.isEmpty()) {
        m_momentumData.append(snap);
    } else {
        // Find or update last matching minute
        for (int i = m_momentumData.size() - 1; i >= 0; --i) {
            if (m_momentumData[i].minuteTime == snap.minuteTime) {
                MomentumSnapshot merged = snap;
                if (merged.whaleEvents.isEmpty() && !m_momentumData[i].whaleEvents.isEmpty()) {
                    merged.whaleEvents = m_momentumData[i].whaleEvents;
                }
                m_momentumData[i] = merged;
                recalcRange();
                m_cacheDirty = true;
                update();
                return;
            }
        }
        m_momentumData.last() = snap;
    }
    recalcRange();
    m_cacheDirty = true;
    update();
}

int ChartWidget::visibleCandleCount() const {
    return qMax(1, (int)((width() - kLeftMargin - kRightMargin) / m_candleWidth));
}

void ChartWidget::recalcRange() {
    if (m_candles.isEmpty()) return;
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    m_priceMin = 1e18; m_priceMax = -1e18; m_volumeMax = 0;
    m_maxNetFlow = 0; m_maxWhaleQty = 0;
    for (int i = s; i < e; ++i) {
        m_priceMin = qMin(m_priceMin, m_candles[i].low);
        m_priceMax = qMax(m_priceMax, m_candles[i].high);
        m_volumeMax = qMax(m_volumeMax, m_candles[i].volume);
        if (i < m_momentumData.size()) {
            m_maxNetFlow = qMax(m_maxNetFlow, qAbs(m_momentumData[i].netFlow));
            for (const auto &evt : m_momentumData[i].whaleEvents) {
                m_maxWhaleQty = qMax(m_maxWhaleQty, evt.quantity);
            }
        }
    }
    double r = m_priceMax - m_priceMin, mid = (m_priceMax + m_priceMin) / 2;
    double minR = mid * 0.01; if (minR < 1) minR = 1;
    if (r < minR) { m_priceMin = mid - minR / 2; m_priceMax = mid + minR / 2; }
    else { m_priceMin -= r * 0.06; m_priceMax += r * 0.06; }
    if (m_volumeMax == 0) m_volumeMax = 1;
    if (m_maxNetFlow == 0) m_maxNetFlow = 1;
    if (m_maxWhaleQty == 0) m_maxWhaleQty = 1;
}

// ─── Area geometry (4-panel layout) ───

QRectF ChartWidget::priceArea() const {
    double ch = height() - kTopMargin - kBottomMargin;
    return QRectF(kLeftMargin, kTopMargin,
                  width() - kLeftMargin - kRightMargin, ch * kPriceHeightPct);
}

QRectF ChartWidget::volumeArea() const {
    double ch = height() - kTopMargin - kBottomMargin;
    double y = kTopMargin + ch * (kPriceHeightPct + kGapPct);
    return QRectF(kLeftMargin, y,
                  width() - kLeftMargin - kRightMargin, ch * kVolumeHeightPct);
}

QRectF ChartWidget::whaleArea() const {
    double ch = height() - kTopMargin - kBottomMargin;
    double y = kTopMargin + ch * (kPriceHeightPct + kGapPct + kVolumeHeightPct + kGap2Pct);
    return QRectF(kLeftMargin, y,
                  width() - kLeftMargin - kRightMargin, ch * kWhaleHeightPct);
}

QRectF ChartWidget::momentumArea() const {
    double ch = height() - kTopMargin - kBottomMargin;
    double y = kTopMargin + ch * (kPriceHeightPct + kGapPct + kVolumeHeightPct + kGap2Pct
                                  + kWhaleHeightPct + kGap3Pct);
    return QRectF(kLeftMargin, y,
                  width() - kLeftMargin - kRightMargin, ch * kMomentumHeightPct);
}

double ChartWidget::priceToY(double price, const QRectF &a) const {
    if (m_priceMax <= m_priceMin) return a.center().y();
    return a.bottom() - (price - m_priceMin) / (m_priceMax - m_priceMin) * a.height();
}

// ─── Paint ───

void ChartWidget::paintEvent(QPaintEvent *) {
    if (m_cacheDirty || m_cache.size() != size()) {
        rebuildCache();
        m_cacheDirty = false;
    }
    QPainter p(this);
    p.drawPixmap(0, 0, m_cache);

    if (m_crosshairActive && !m_candles.isEmpty()) {
        QRectF pa = priceArea(), va = volumeArea();
        QRectF wa = whaleArea(), ma = momentumArea();
        drawCrosshair(p, pa, va, wa, ma);
    }
}

void ChartWidget::rebuildCache() {
    m_cache = QPixmap(size());
    m_cache.fill(m_colorBg);
    QPainter p(&m_cache);

    if (m_candles.isEmpty()) {
        p.setPen(m_colorText);
        QFont f = font(); f.setPixelSize(14); f.setFamily(m_fontFamily); p.setFont(f);
        p.drawText(rect(), Qt::AlignCenter, "Waiting for candle data...");
        return;
    }

    QRectF pa = priceArea(), va = volumeArea();
    QRectF wa = whaleArea(), ma = momentumArea();

    QFont f = font(); f.setPixelSize(m_fontSize); f.setFamily(m_fontFamily); p.setFont(f);

    drawGrid(p, pa, va, wa, ma);
    drawVolume(p, va);
    drawCandles(p, pa);
    drawWhaleMarkers(p, wa);
    drawMomentum(p, ma);
    drawPriceGuide(p, pa);
    drawPriceAxis(p, pa);
    drawVolumeAxis(p, va);
    drawTimeAxis(p, ma);
}

// ─── Grid (4-panel) ───

void ChartWidget::drawGrid(QPainter &p, const QRectF &pa, const QRectF &va,
                            const QRectF &wa, const QRectF &ma) {
    p.setRenderHint(QPainter::Antialiasing, false);

    p.fillRect(pa, m_colorPanelBg);
    p.fillRect(va, m_colorPanelBg);
    p.fillRect(wa, m_colorPanelBg);
    p.fillRect(ma, m_colorPanelBg);

    // Horizontal grid — price
    int nh = 6;
    QPen gridPen(m_colorGrid, 1); p.setPen(gridPen);
    for (int i = 1; i < nh; ++i) {
        double y = pa.top() + pa.height() * i / nh;
        p.drawLine(QPointF(pa.left(), y), QPointF(pa.right(), y));
    }
    QPen subPen(m_colorGridSub, 1); p.setPen(subPen);
    for (int i = 0; i < nh; ++i) {
        double y = pa.top() + pa.height() * (i + 0.5) / nh;
        p.drawLine(QPointF(pa.left(), y), QPointF(pa.right(), y));
    }

    // Horizontal grid — volume
    p.setPen(gridPen);
    for (int i = 1; i < 3; ++i) {
        double y = va.top() + va.height() * i / 3.0;
        p.drawLine(QPointF(va.left(), y), QPointF(va.right(), y));
    }

    // Momentum zero-line
    p.setPen(QPen(m_colorFlowZeroLine, 1));
    double zeroY = ma.top() + ma.height() / 2.0;
    p.drawLine(QPointF(ma.left(), zeroY), QPointF(ma.right(), zeroY));

    // Vertical grid across all panels
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    int cnt = e - s; if (cnt <= 0) { p.setRenderHint(QPainter::Antialiasing, true); return; }
    int step = qMax(1, cnt / 8);
    p.setPen(gridPen);
    for (int i = s; i < e; i += step) {
        double x = pa.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        p.drawLine(QPointF(x, pa.top()), QPointF(x, pa.bottom()));
        p.drawLine(QPointF(x, va.top()), QPointF(x, va.bottom()));
        p.drawLine(QPointF(x, wa.top()), QPointF(x, wa.bottom()));
        p.drawLine(QPointF(x, ma.top()), QPointF(x, ma.bottom()));
    }

    // Border lines
    p.setPen(QPen(m_colorAxisLine, 1));
    p.drawRect(pa); p.drawRect(va); p.drawRect(wa); p.drawRect(ma);

    // Panel labels on right margin
    p.setPen(m_colorText);
    QFont f = p.font(); f.setPixelSize(9); p.setFont(f);
    p.drawText(QRectF(wa.right() + 4, wa.top(), 60, 14), Qt::AlignLeft | Qt::AlignVCenter, "WHALES");
    p.drawText(QRectF(ma.right() + 4, ma.top(), 60, 14), Qt::AlignLeft | Qt::AlignVCenter, "FLOW");
    f.setPixelSize(m_fontSize); p.setFont(f);

    p.setRenderHint(QPainter::Antialiasing, true);
}

// ─── Candles ───

void ChartWidget::drawCandles(QPainter &p, const QRectF &area) {
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    if (e <= s) return;
    p.setRenderHint(QPainter::Antialiasing, false);

    double bw = qBound(3.0, m_candleWidth * 0.62, 20.0);

    for (int i = s; i < e; ++i) {
        const auto &c = m_candles[i];
        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        double prev = (i > 0) ? m_candles[i - 1].close : c.open;
        bool bull = c.close >= prev;
        QColor col = bull ? m_colorBull : m_colorBear;

        double yH = priceToY(c.high, area), yL = priceToY(c.low, area);
        double yO = priceToY(c.open, area), yC = priceToY(c.close, area);

        double wt = qMin(yH, yL), wb = qMax(yH, yL);
        if (wb - wt < 4) { double m = (wt + wb) / 2; wt = m - 2; wb = m + 2; }
        p.setPen(QPen(col, 1));
        p.drawLine(QPointF(x, wt), QPointF(x, wb));

        double bt = qMin(yO, yC), bh = qAbs(yO - yC);
        if (bh < 2) { double m = (yO + yC) / 2; bt = m - 1; bh = 2; }
        p.setPen(Qt::NoPen);
        p.setBrush(col);
        p.drawRect(QRectF(x - bw / 2, bt, bw, bh));
    }
    p.setBrush(Qt::NoBrush);
    p.setRenderHint(QPainter::Antialiasing, true);
}

// ─── Volume area chart ───

void ChartWidget::drawVolume(QPainter &p, const QRectF &area) {
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    if (e <= s) return;

    QPainterPath fill, line;
    double fx = 0, lx = 0;
    for (int i = s; i < e; ++i) {
        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        double y = area.bottom() - area.height() * m_candles[i].volume / m_volumeMax;
        if (i == s) { fill.moveTo(x, y); line.moveTo(x, y); fx = x; }
        else        { fill.lineTo(x, y); line.lineTo(x, y); }
        lx = x;
    }
    fill.lineTo(lx, area.bottom());
    fill.lineTo(fx, area.bottom());
    fill.closeSubpath();

    QLinearGradient g(0, area.top(), 0, area.bottom());
    g.setColorAt(0, m_colorVolFillTop); g.setColorAt(1, m_colorVolFillBot);
    p.setPen(Qt::NoPen); p.setBrush(g);
    p.drawPath(fill);

    p.setPen(QPen(m_colorVolLine, 1.2)); p.setBrush(Qt::NoBrush);
    p.drawPath(line);
}

// ─── Whale Markers (buy above zero, sell below) ───

void ChartWidget::drawWhaleMarkers(QPainter &p, const QRectF &area) {
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    if (e <= s) return;

    p.setRenderHint(QPainter::Antialiasing, true);

    double zeroY = area.top() + area.height() / 2.0;
    double halfH = area.height() / 2.0 - 2;  // small padding

    // Zero line
    p.setPen(QPen(m_colorFlowZeroLine, 1));
    p.drawLine(QPointF(area.left(), zeroY), QPointF(area.right(), zeroY));

    for (int i = s; i < e; ++i) {
        if (i >= m_momentumData.size()) break;
        const auto &snap = m_momentumData[i];
        if (snap.whaleEvents.isEmpty()) continue;

        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;

        for (const auto &evt : snap.whaleEvents) {
            // Y position: quantity maps to distance from zero line
            // Buys go up (above zero), sells go down (below zero)
            double qFrac = qBound(0.0, evt.quantity / m_maxWhaleQty, 1.0);
            double y;
            if (evt.isBuy) {
                y = zeroY - qFrac * halfH;   // above
            } else {
                y = zeroY + qFrac * halfH;   // below
            }

            // Bubble radius scaled by quantity
            double radius;
            if (evt.isMegaWhale) {
                radius = qBound(6.0, qFrac * 18.0, 20.0);
            } else {
                radius = qBound(3.0, qFrac * 10.0, 12.0);
            }

            // Color
            QColor fillColor;
            if (evt.isMegaWhale) {
                fillColor = m_colorMegaWhale;
            } else {
                fillColor = evt.isBuy ? m_colorWhaleBuy : m_colorWhaleSell;
            }

            p.setPen(QPen(m_colorWhaleRing, 1));
            p.setBrush(fillColor);
            p.drawEllipse(QPointF(x, y), radius, radius);
        }
    }
    p.setBrush(Qt::NoBrush);
}

// ─── Momentum Histogram ───

void ChartWidget::drawMomentum(QPainter &p, const QRectF &area) {
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    if (e <= s) return;

    p.setRenderHint(QPainter::Antialiasing, false);

    double zeroY = area.top() + area.height() / 2.0;
    double halfH = area.height() / 2.0;
    double bw = qBound(2.0, m_candleWidth * 0.55, 16.0);

    // Draw histogram bars
    for (int i = s; i < e; ++i) {
        if (i >= m_momentumData.size()) break;
        const auto &snap = m_momentumData[i];
        if (snap.tradeCount == 0) continue;

        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        double barH = (snap.netFlow / m_maxNetFlow) * halfH;

        QColor col = (snap.netFlow >= 0) ? m_colorMomentumBuy : m_colorMomentumSell;
        p.setPen(Qt::NoPen);
        p.setBrush(col);

        if (snap.netFlow >= 0) {
            p.drawRect(QRectF(x - bw / 2, zeroY - barH, bw, barH));
        } else {
            p.drawRect(QRectF(x - bw / 2, zeroY, bw, -barH));
        }
    }

    // Draw net-flow line overlay
    p.setRenderHint(QPainter::Antialiasing, true);
    QPainterPath flowLine;
    bool started = false;
    for (int i = s; i < e; ++i) {
        if (i >= m_momentumData.size()) break;
        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        double y = zeroY - (m_momentumData[i].netFlow / m_maxNetFlow) * halfH;
        if (!started) { flowLine.moveTo(x, y); started = true; }
        else          { flowLine.lineTo(x, y); }
    }
    if (started) {
        p.setPen(QPen(m_colorMomentumLine, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawPath(flowLine);
    }
}

// ─── Price guide ───

void ChartWidget::drawPriceGuide(QPainter &p, const QRectF &area) {
    if (m_candles.isEmpty()) return;
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    if (e <= s) return;

    const auto &last = m_candles[e - 1];
    double price = last.close;
    double y = priceToY(price, area);
    double prev = (e >= 2) ? m_candles[e - 2].close : last.open;
    bool bull = price >= prev;
    QColor gc = bull ? m_colorGuideBull : m_colorGuideBear;

    QPen dp(gc, 1, Qt::CustomDashLine);
    dp.setDashPattern({6, 4});
    p.setPen(dp);
    p.drawLine(QPointF(area.left(), y), QPointF(area.right(), y));

    int dec = (price > 1000) ? 0 : (price > 100) ? 1 : 2;
    QString txt = QString::number(price, 'f', dec) + " $";
    QFont f = p.font(); f.setPixelSize(12); f.setBold(true); p.setFont(f);
    QFontMetrics fm(f);
    int tw = fm.horizontalAdvance(txt) + 20, th = 22;
    double lx = area.right() + 10, ly = y - th / 2.0;

    QPainterPath pill;
    pill.addRoundedRect(QRectF(lx, ly, tw, th), 11, 11);
    p.setPen(Qt::NoPen); p.setBrush(gc);
    p.drawPath(pill);
    p.setPen(Qt::white);
    p.drawText(QRectF(lx, ly, tw, th), Qt::AlignCenter, txt);
    f.setBold(false); p.setFont(f);
    p.setBrush(Qt::NoBrush);
}

// ─── Price axis ───

void ChartWidget::drawPriceAxis(QPainter &p, const QRectF &area) {
    p.setPen(m_colorText);
    int dec = (m_priceMax > 1000) ? 0 : (m_priceMax > 100) ? 1 : 2;
    int n = 6;
    double step = (m_priceMax - m_priceMin) / n;
    for (int i = 0; i <= n; ++i) {
        double pr = m_priceMin + step * i;
        double y = priceToY(pr, area);
        p.drawText(QRectF(2, y - 8, kLeftMargin - 8, 16),
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(pr, 'f', dec));
    }
}

// ─── Volume axis ───

void ChartWidget::drawVolumeAxis(QPainter &p, const QRectF &area) {
    p.setPen(m_colorText);
    auto fmt = [](long v) -> QString {
        if (v >= 1000000) return QString::number(v / 1e6, 'f', 1) + "M";
        if (v >= 1000)    return QString::number(v / 1e3, 'f', 0) + "K";
        return QString::number(v);
    };
    p.drawText(QRectF(2, area.top() - 8, kLeftMargin - 8, 16), Qt::AlignRight | Qt::AlignVCenter, fmt(m_volumeMax));
    p.drawText(QRectF(2, area.bottom() - 8, kLeftMargin - 8, 16), Qt::AlignRight | Qt::AlignVCenter, "0");
}

// ─── Time axis ───

void ChartWidget::drawTimeAxis(QPainter &p, const QRectF &area) {
    int s = qMax(0, m_scrollOffset), e = qMin(m_candles.size(), s + visibleCandleCount());
    int cnt = e - s; if (cnt <= 0) return;
    p.setPen(m_colorText);
    int step = qMax(1, cnt / 8);
    double ly = area.bottom() + 4;
    for (int i = s; i < e; i += step) {
        double x = area.left() + (i - m_scrollOffset) * m_candleWidth + m_candleWidth / 2.0;
        p.drawText(QRectF(x - 25, ly, 50, 16), Qt::AlignCenter, m_candles[i].time.toString("HH:mm"));
    }
}

// ─── Crosshair overlay (not cached) ───

void ChartWidget::drawCrosshair(QPainter &p, const QRectF &pa, const QRectF &va,
                                 const QRectF &wa, const QRectF &ma) {
    double mx = m_crosshairPos.x(), my = m_crosshairPos.y();
    bool inPrice = pa.contains(m_crosshairPos);
    bool inVol   = va.contains(m_crosshairPos);
    bool inWhale = wa.contains(m_crosshairPos);
    bool inMom   = ma.contains(m_crosshairPos);
    if (!inPrice && !inVol && !inWhale && !inMom) return;

    QPen cp(m_colorCrosshair, 1, Qt::DashLine);
    cp.setDashPattern({4, 3});
    p.setPen(cp);

    // Horizontal in price area
    if (inPrice) {
        p.drawLine(QPointF(pa.left(), my), QPointF(pa.right(), my));
        double pr = m_priceMin + (pa.bottom() - my) / pa.height() * (m_priceMax - m_priceMin);
        int dec = (pr > 1000) ? 0 : (pr > 100) ? 1 : 2;
        QString txt = QString::number(pr, 'f', dec);
        QFont f = p.font(); f.setPixelSize(10); p.setFont(f);
        QRectF lb(2, my - 9, kLeftMargin - 8, 18);
        p.setPen(Qt::NoPen); p.setBrush(m_colorLabelBg);
        p.drawRoundedRect(lb, 3, 3);
        p.setPen(m_colorTextBright);
        p.drawText(lb, Qt::AlignCenter, txt);
        p.setBrush(Qt::NoBrush);
        p.setPen(cp);
    }

    // Vertical across all panels
    p.drawLine(QPointF(mx, pa.top()), QPointF(mx, pa.bottom()));
    p.drawLine(QPointF(mx, va.top()), QPointF(mx, va.bottom()));
    p.drawLine(QPointF(mx, wa.top()), QPointF(mx, wa.bottom()));
    p.drawLine(QPointF(mx, ma.top()), QPointF(mx, ma.bottom()));

    // Time label below momentum panel
    int idx = m_scrollOffset + (int)((mx - pa.left()) / m_candleWidth);
    if (idx >= 0 && idx < m_candles.size()) {
        QString tl = m_candles[idx].time.toString("HH:mm:ss");
        QFont f = p.font(); f.setPixelSize(10); p.setFont(f);
        QFontMetrics fm(f);
        int tw = fm.horizontalAdvance(tl) + 12;
        QRectF tb(mx - tw / 2.0, ma.bottom() + 2, tw, 16);
        p.setPen(Qt::NoPen); p.setBrush(m_colorLabelBg);
        p.drawRoundedRect(tb, 3, 3);
        p.setPen(m_colorTextBright);
        p.drawText(tb, Qt::AlignCenter, tl);
        p.setBrush(Qt::NoBrush);

        // OHLCV tooltip
        const auto &c = m_candles[idx];
        int d = (c.close > 1000) ? 0 : 2;
        QString info = QString("O %1  H %2  L %3  C %4  V %5")
            .arg(c.open, 0, 'f', d).arg(c.high, 0, 'f', d)
            .arg(c.low, 0, 'f', d).arg(c.close, 0, 'f', d).arg(c.volume);

        // Append momentum info if available
        if (idx < m_momentumData.size() && m_momentumData[idx].tradeCount > 0) {
            const auto &snap = m_momentumData[idx];
            info += QString("  |  Buy %1  Sell %2  Net %3  W %4")
                .arg(snap.buyVolume, 0, 'f', 2)
                .arg(snap.sellVolume, 0, 'f', 2)
                .arg(snap.netFlow, 0, 'f', 2)
                .arg(snap.whaleTradeCount);
        }

        int iw = fm.horizontalAdvance(info) + 16;
        double ix = qMin(mx + 14, (double)(width() - iw - 4));
        double iy = qMax(my - 28, (double)pa.top());
        QRectF ib(ix, iy, iw, 18);
        p.setPen(Qt::NoPen); p.setBrush(m_colorTooltipBg);
        p.drawRoundedRect(ib, 4, 4);
        p.setPen(m_colorTextBright);
        p.drawText(ib, Qt::AlignCenter, info);
        p.setBrush(Qt::NoBrush);
    }
}

// ─── Interaction ───

void ChartWidget::wheelEvent(QWheelEvent *event) {
    if (m_candles.isEmpty()) return;
    double mx = event->position().x() - kLeftMargin;
    double oldIdx = m_scrollOffset + mx / m_candleWidth;

    double factor = (event->angleDelta().y() > 0) ? 1.15 : (1.0 / 1.15);
    m_candleWidth = qBound(3.0, m_candleWidth * factor, 60.0);

    double newScroll = oldIdx - mx / m_candleWidth;
    m_scrollOffset = qBound(0, (int)qRound(newScroll), qMax(0, m_candles.size() - visibleCandleCount()));
    recalcRange();
    m_cacheDirty = true;
    update();
}

void ChartWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) { m_dragging = true; m_lastMousePos = event->pos(); }
}

void ChartWidget::mouseMoveEvent(QMouseEvent *event) {
    m_crosshairPos = event->pos();
    m_crosshairActive = true;

    if (m_dragging) {
        int dx = event->pos().x() - m_lastMousePos.x();
        int shift = -(int)(dx / m_candleWidth);
        if (shift != 0) {
            m_scrollOffset = qBound(0, m_scrollOffset + shift, qMax(0, m_candles.size() - visibleCandleCount()));
            m_lastMousePos = event->pos();
            recalcRange();
            m_cacheDirty = true;
        }
    }
    update();
}

void ChartWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) m_dragging = false;
}

void ChartWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    recalcRange();
    m_cacheDirty = true;
}
