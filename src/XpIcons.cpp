#include "XpIcons.h"

#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <cmath>

static QPixmap drawRoundedXpBadge(int size, const QColor& topCol, const QColor& botCol, const QColor& borderCol) {
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    QRectF r(1.5, 1.5, size - 3.0, size - 3.0);
    QLinearGradient bg(0, 0, 0, size);
    bg.setColorAt(0.0, topCol);
    bg.setColorAt(1.0, botCol);

    p.setBrush(bg);
    p.setPen(QPen(borderCol, 1.5));
    p.drawRoundedRect(r, size * 0.18, size * 0.18);

    // Classic XP top gloss highlight
    QRectF gloss(3.0, 2.5, size - 6.0, size * 0.42);
    QLinearGradient gg(0, gloss.top(), 0, gloss.bottom());
    gg.setColorAt(0.0, QColor(255, 255, 255, 130));
    gg.setColorAt(1.0, QColor(255, 255, 255, 10));
    p.setBrush(gg);
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(gloss, size * 0.14, size * 0.14);

    return pm;
}

QIcon XpIcons::appIcon() {
    QIcon icon;
    for (int sz : {16, 32, 48, 64}) {
        QPixmap pm = drawRoundedXpBadge(sz, QColor(0x5E, 0x76, 0xA8), QColor(0x2D, 0x41, 0x70), QColor(0x1E, 0x2D, 0x52));
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing, true);

        // Mini calculator screen + buttons
        double m = sz * 0.20;
        double w = sz - 2 * m;
        // Screen
        p.setBrush(QColor(0xC9, 0xDE, 0xC6));
        p.setPen(QPen(QColor(0x1F, 0x33, 0x24), std::max(1.0, sz / 32.0)));
        p.drawRoundedRect(QRectF(m, m, w, sz * 0.22), 2, 2);

        // Keypad dots
        double topY = m + sz * 0.29;
        double cellW = w / 3.0;
        double cellH = (sz - topY - m) / 2.0;
        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 3; ++c) {
                QRectF b(m + c * cellW + 1.5, topY + r * cellH + 1.5, cellW - 3.0, cellH - 3.0);
                p.setBrush((r == 1 && c == 2) ? QColor(0xF0, 0xA6, 0x2B) : QColor(0xE6, 0xEA, 0xF2));
                p.setPen(Qt::NoPen);
                p.drawRoundedRect(b, 1.5, 1.5);
            }
        }
        icon.addPixmap(pm);
    }
    return icon;
}

QIcon XpIcons::electricalIcon(int size) {
    QPixmap pm = drawRoundedXpBadge(size, QColor(0xF6, 0xC2, 0x44), QColor(0xD4, 0x7F, 0x17), QColor(0x8C, 0x52, 0x0C));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Classic lightning bolt
    QPainterPath bolt;
    double s = size;
    bolt.moveTo(s * 0.56, s * 0.16);
    bolt.lineTo(s * 0.28, s * 0.54);
    bolt.lineTo(s * 0.48, s * 0.54);
    bolt.lineTo(s * 0.42, s * 0.85);
    bolt.lineTo(s * 0.74, s * 0.44);
    bolt.lineTo(s * 0.53, s * 0.44);
    bolt.closeSubpath();

    p.setBrush(QColor(0xFF, 0xF7, 0xCC));
    p.setPen(QPen(QColor(0x6E, 0x3D, 0x05), 1.4));
    p.drawPath(bolt);
    return QIcon(pm);
}

QIcon XpIcons::mechanicalIcon(int size) {
    QPixmap pm = drawRoundedXpBadge(size, QColor(0x72, 0x8D, 0xB8), QColor(0x41, 0x5B, 0x85), QColor(0x28, 0x3B, 0x5C));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Gear icon
    double cx = size * 0.5;
    double cy = size * 0.5;
    double rOuter = size * 0.34;
    double rInner = size * 0.24;
    int teeth = 8;

    QPainterPath gear;
    for (int i = 0; i < teeth * 2; ++i) {
        double a1 = (i * M_PI) / teeth;
        double a2 = ((i + 0.55) * M_PI) / teeth;
        double r = (i % 2 == 0) ? rOuter : rInner;
        QPointF pt1(cx + r * std::cos(a1), cy + r * std::sin(a1));
        QPointF pt2(cx + r * std::cos(a2), cy + r * std::sin(a2));
        if (i == 0) gear.moveTo(pt1);
        else gear.lineTo(pt1);
        gear.lineTo(pt2);
    }
    gear.closeSubpath();

    QPainterPath hole;
    hole.addEllipse(QPointF(cx, cy), size * 0.11, size * 0.11);
    gear = gear.subtracted(hole);

    p.setBrush(QColor(0xE8, 0xEC, 0xF5));
    p.setPen(QPen(QColor(0x23, 0x33, 0x52), 1.3));
    p.drawPath(gear);
    return QIcon(pm);
}

QIcon XpIcons::chemicalIcon(int size) {
    QPixmap pm = drawRoundedXpBadge(size, QColor(0x5E, 0xB4, 0x6E), QColor(0x2D, 0x7D, 0x41), QColor(0x1D, 0x55, 0x2B));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    double s = size;
    // Erlenmeyer flask
    QPainterPath flask;
    flask.moveTo(s * 0.40, s * 0.18);
    flask.lineTo(s * 0.60, s * 0.18);
    flask.lineTo(s * 0.58, s * 0.40);
    flask.lineTo(s * 0.78, s * 0.78);
    flask.quadTo(s * 0.80, s * 0.84, s * 0.72, s * 0.84);
    flask.lineTo(s * 0.28, s * 0.84);
    flask.quadTo(s * 0.20, s * 0.84, s * 0.22, s * 0.78);
    flask.lineTo(s * 0.42, s * 0.40);
    flask.closeSubpath();

    p.setBrush(QColor(0xE8, 0xF6, 0xEC));
    p.setPen(QPen(QColor(0x1A, 0x4E, 0x27), 1.4));
    p.drawPath(flask);

    // Liquid inside
    QPainterPath liq;
    liq.moveTo(s * 0.34, s * 0.62);
    liq.lineTo(s * 0.66, s * 0.62);
    liq.lineTo(s * 0.75, s * 0.80);
    liq.lineTo(s * 0.25, s * 0.80);
    liq.closeSubpath();
    p.setBrush(QColor(0x6C, 0xD6, 0x86));
    p.setPen(Qt::NoPen);
    p.drawPath(liq);

    return QIcon(pm);
}

QIcon XpIcons::homeIcon(int size) {
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    double s = size;

    QPainterPath roof;
    roof.moveTo(s * 0.50, s * 0.14);
    roof.lineTo(s * 0.88, s * 0.48);
    roof.lineTo(s * 0.12, s * 0.48);
    roof.closeSubpath();
    p.setBrush(QColor(0xC8, 0x52, 0x38));
    p.setPen(QPen(QColor(0x75, 0x2A, 0x1A), 1.2));
    p.drawPath(roof);

    p.setBrush(QColor(0xE8, 0xE6, 0xDC));
    p.setPen(QPen(QColor(0x52, 0x5A, 0x6E), 1.2));
    p.drawRect(QRectF(s * 0.24, s * 0.48, s * 0.52, s * 0.38));

    p.setBrush(QColor(0x4A, 0x6F, 0xA8));
    p.drawRect(QRectF(s * 0.43, s * 0.62, s * 0.15, s * 0.24));
    return QIcon(pm);
}

QIcon XpIcons::backIcon(int size) {
    QPixmap pm = drawRoundedXpBadge(size, QColor(0x6E, 0xBC, 0x5A), QColor(0x38, 0x88, 0x28), QColor(0x23, 0x5E, 0x19));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    double s = size;

    QPainterPath arrow;
    arrow.moveTo(s * 0.22, s * 0.50);
    arrow.lineTo(s * 0.52, s * 0.26);
    arrow.lineTo(s * 0.52, s * 0.40);
    arrow.lineTo(s * 0.78, s * 0.40);
    arrow.lineTo(s * 0.78, s * 0.60);
    arrow.lineTo(s * 0.52, s * 0.60);
    arrow.lineTo(s * 0.52, s * 0.74);
    arrow.closeSubpath();

    p.setBrush(QColor(0xF6, 0xFA, 0xF4));
    p.setPen(Qt::NoPen);
    p.drawPath(arrow);
    return QIcon(pm);
}

QIcon XpIcons::searchIcon(int size) {
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    double s = size;

    p.setBrush(QColor(0xC2, 0xDC, 0xF5, 190));
    p.setPen(QPen(QColor(0x2E, 0x4A, 0x7D), 1.8));
    p.drawEllipse(QRectF(s * 0.14, s * 0.14, s * 0.52, s * 0.52));

    p.setPen(QPen(QColor(0x2E, 0x4A, 0x7D), 2.4, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(s * 0.58, s * 0.58), QPointF(s * 0.86, s * 0.86));
    return QIcon(pm);
}

QIcon XpIcons::calculatorIcon(int size) {
    QPixmap pm = drawRoundedXpBadge(size, QColor(0x6D, 0x82, 0xB0), QColor(0x41, 0x55, 0x85), QColor(0x29, 0x38, 0x5E));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    double s = size;
    p.setBrush(QColor(0xCC, 0xE2, 0xC8));
    p.setPen(Qt::NoPen);
    p.drawRect(QRectF(s * 0.22, s * 0.22, s * 0.56, s * 0.22));
    p.setBrush(QColor(0xEC, 0xEE, 0xF4));
    p.drawRect(QRectF(s * 0.22, s * 0.52, s * 0.24, s * 0.12));
    p.drawRect(QRectF(s * 0.54, s * 0.52, s * 0.24, s * 0.12));
    p.drawRect(QRectF(s * 0.22, s * 0.68, s * 0.24, s * 0.12));
    p.setBrush(QColor(0xF2, 0xA8, 0x2E));
    p.drawRect(QRectF(s * 0.54, s * 0.68, s * 0.24, s * 0.12));
    return QIcon(pm);
}
