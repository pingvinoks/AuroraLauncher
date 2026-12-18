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
#pragma once

#include <QWidget>

class QTimer;

/**
 * A small always-on-top, click-through overlay showing a cat that
 * slaps its paws and counts mouse clicks (the "Bongo Cat" meme).
 *
 * Clicks inside the launcher are counted via an application event
 * filter; on macOS clicks anywhere in the system are additionally
 * counted through a global NSEvent monitor (needs the accessibility
 * permission, see BongoCatGlobalMonitor).
 */
class BongoCatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BongoCatWidget(QWidget* parent = nullptr);
    ~BongoCatWidget() override;

public slots:
    void noteClick(int button = 0);

protected:
    void paintEvent(QPaintEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void placeBottomRight();

    int m_clicks = 0;
    qreal m_leftPaw = 0.0;   // 0..1 slap animation progress
    qreal m_rightPaw = 0.0;
    qreal m_pop = 0.0;       // counter pop animation progress
    QTimer* m_anim = nullptr;
};
