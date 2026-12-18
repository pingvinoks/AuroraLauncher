// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Aurora Launcher - Bongo Cat global click monitor (macOS)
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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Install a global mouse monitor (macOS only).
 *
 * The callback receives an NSEvent button number: 0 = left, 1 = right,
 * 2 = middle/other. Events handled by this application are NOT reported
 * by the monitor (they are counted via a local event filter instead),
 * so clicks are never double-counted.
 *
 * System-wide monitoring requires the accessibility permission; macOS
 * will ask for it on first install. Until the user grants it, the
 * monitor stays inactive and only local clicks are counted.
 */
void BongoCatInstallGlobalMonitor(void (*callback)(int button));

#ifdef __cplusplus
}
#endif
