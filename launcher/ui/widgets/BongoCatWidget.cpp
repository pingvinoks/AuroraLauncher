// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Aurora Launcher - Bongo Cat click counter overlay
 *  Copyright (C) 2026 Aurora Launcher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "BongoCatWidget.h"

#include "BongoCatGlobalMonitor.h"

#include <QApplication>
#include <QBrush>
#include <QEvent>
#include <QFont>
#include <QGuiApplication>
#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QScreen>
#include <QTimer>

#ifdef Q_OS_MACOS
static BongoCatWidget* s_bongoCatInstance = nullptr;

static void BongoCatGlobalCallback(int button)
{
    // NSEvent handlers run on the main thread; queue the update anyway.
    auto* self = s_bongoCatInstance;
    if (self) {
        QMetaObject::invokeMethod(self, "noteClick", Qt::QueuedConnection, Q_ARG(int, button));
    }
}
#endif

BongoCatWidget::BongoCatWidget(QWidget* parent) : QWidget(parent)
{
    setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);  // clicks pass through the overlay
    setAttribute(Qt::WA_ShowWithoutActivating, true);
    setFixedSize(210, 150);

    m_anim = new QTimer(this);
    m_anim->setInterval(16);
    connect(m_anim, &QTimer::timeout, this, [this] {
        bool running = false;
        if (m_leftPaw > 0.01) {
            m_leftPaw *= 0.80;
            running = true;
        } else {
            m_leftPaw = 0;
        }
        if (m_rightPaw > 0.01) {
            m_rightPaw *= 0.80;
            running = true;
        } else {
            m_rightPaw = 0;
        }
        if (m_pop > 0.01) {
            m_pop *= 0.85;
            running = true;
        } else {
            m_pop = 0;
        }
        update();
        if (!running) {
            m_anim->stop();
        }
    });

    // Local counting: every mouse press inside the launcher.
    qApp->installEventFilter(this);

#ifdef Q_OS_MACOS
    s_bongoCatInstance = this;
    BongoCatInstallGlobalMonitor(BongoCatGlobalCallback);
#endif

    placeBottomRight();
}

BongoCatWidget::~BongoCatWidget()
{
#ifdef Q_OS_MACOS
    if (s_bongoCatInstance == this) {
        s_bongoCatInstance = nullptr;
    }
#endif
    qApp->removeEventFilter(this);
}

void BongoCatWidget::placeBottomRight()
{
    QScreen* screen = QGuiApplication::primaryScreen();
    if (!screen) {
        return;
    }
    const QRect avail = screen->availableGeometry();
    move(avail.right() - width() - 24, avail.bottom() - height() - 24);
}

void BongoCatWidget::noteClick(int button)
{
    ++m_clicks;
    if (button == 1) {
        m_rightPaw = 1.0;
    } else if (button == 2) {
        m_leftPaw = 1.0;
        m_rightPaw = 1.0;
    } else {
        m_leftPaw = 1.0;
    }
    m_pop = 1.0;
    if (!m_anim->isActive()) {
        m_anim->start();
    }
    update();
}

bool BongoCatWidget::eventFilter(QObject* watched, QEvent* event)
{
    // The global NSEvent monitor does not report events handled by this
    // application, so counting local presses here never double-counts.
    if (event->type() == QEvent::MouseButtonPress) {
        noteClick(0);
    }
    return QWidget::eventFilter(watched, event);
}

void BongoCatWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Card background
    const QRectF card = rect().adjusted(1, 1, -1, -1);
    QLinearGradient bg(card.topLeft(), card.bottomRight());
    bg.setColorAt(0, QColor("#1D2749"));
    bg.setColorAt(1, QColor("#101733"));
    p.setBrush(QBrush(bg));
    p.setPen(QPen(QColor("#7C6CF2"), 1.5));
    p.drawRoundedRect(card, 14, 14);

    // Cat head
    const qreal cx = 78;
    const qreal cy = 60;
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#F5F8FF"));
    QPainterPath earL;
    earL.moveTo(cx - 20, cy - 16);
    earL.lineTo(cx - 26, cy - 34);
    earL.lineTo(cx - 6, cy - 24);
    earL.closeSubpath();
    QPainterPath earR;
    earR.moveTo(cx + 20, cy - 16);
    earR.lineTo(cx + 26, cy - 34);
    earR.lineTo(cx + 6, cy - 24);
    earR.closeSubpath();
    p.drawPath(earL);
    p.drawPath(earR);
    p.setBrush(QColor("#F2CBE0"));
    QPainterPath earLi;
    earLi.moveTo(cx - 19, cy - 18);
    earLi.lineTo(cx - 23, cy - 29);
    earLi.lineTo(cx - 11, cy - 22);
    earLi.closeSubpath();
    p.drawPath(earLi);
    p.setBrush(QColor("#F5F8FF"));
    p.drawEllipse(QPointF(cx, cy), 26, 24);

    // Eyes
    p.setBrush(QColor("#0A0F1F"));
    p.drawEllipse(QPointF(cx - 9, cy - 4), 3.2, 3.2);
    p.drawEllipse(QPointF(cx + 9, cy - 4), 3.2, 3.2);
    p.setBrush(QColor("#5AD9EA"));
    p.drawEllipse(QPointF(cx - 8, cy - 5), 1.1, 1.1);
    p.drawEllipse(QPointF(cx + 10, cy - 5), 1.1, 1.1);

    // Nose
    p.setBrush(QColor("#E05274"));
    QPainterPath nose;
    nose.moveTo(cx - 2.5, cy + 4);
    nose.lineTo(cx + 2.5, cy + 4);
    nose.lineTo(cx, cy + 7);
    nose.closeSubpath();
    p.drawPath(nose);

    // Whiskers
    p.setPen(QPen(QColor("#AAB6D8"), 1));
    p.drawLine(QPointF(cx - 16, cy + 5), QPointF(cx - 27, cy + 3));
    p.drawLine(QPointF(cx - 16, cy + 8), QPointF(cx - 27, cy + 9));
    p.drawLine(QPointF(cx + 16, cy + 5), QPointF(cx + 27, cy + 3));
    p.drawLine(QPointF(cx + 16, cy + 8), QPointF(cx + 27, cy + 9));

    // Bongo bar
    const qreal barY = 108;
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#7C6CF2"));
    p.drawRoundedRect(QRectF(30, barY, 96, 12), 6, 6);

    // Paws
    auto drawPaw = [&](qreal pawCx, qreal lift) {
        const qreal y = barY - 10 + lift * 8;
        p.setBrush(QColor("#F5F8FF"));
        p.setPen(QPen(QColor("#394672"), 1));
        p.drawRoundedRect(QRectF(pawCx - 11, y, 22, 12), 6, 6);
    };
    drawPaw(cx - 22, m_leftPaw);
    drawPaw(cx + 22, m_rightPaw);

    // Counter
    QString countText;
    if (m_clicks > 999999) {
        countText = QStringLiteral("%1M").arg(m_clicks / 1000000.0, 0, 'f', 1);
    } else {
        countText = QString::number(m_clicks);
    }
    QFont bigFont = font();
    bigFont.setPixelSize(int(20 + 4 * m_pop));
    bigFont.setBold(true);
    p.setFont(bigFont);
    p.setPen(QColor("#5AD9EA"));
    p.drawText(QRect(126, 38, 74, 36), Qt::AlignRight | Qt::AlignVCenter, countText);

    QFont smallFont = font();
    smallFont.setPixelSize(10);
    p.setFont(smallFont);
    p.setPen(QColor("#AAB6D8"));
    p.drawText(QRect(126, 76, 74, 18), Qt::AlignRight | Qt::AlignVCenter, tr("clicks"));
}
