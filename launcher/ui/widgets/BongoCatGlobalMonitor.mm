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
#import <AppKit/AppKit.h>
#import <ApplicationServices/ApplicationServices.h>

#include "BongoCatGlobalMonitor.h"

static id s_bongoCatMonitor = nil;
static void (*s_bongoCatCallback)(int) = nullptr;

extern "C" void BongoCatInstallGlobalMonitor(void (*callback)(int button))
{
    s_bongoCatCallback = callback;

    if (s_bongoCatMonitor != nil) {
        return;
    }

    // Ask for the accessibility permission once; until it is granted the
    // global monitor simply receives no events from other applications.
    NSDictionary* options = @{(__bridge NSString*)kAXTrustedCheckOptionPrompt : @YES};
    AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)options);

    s_bongoCatMonitor = [NSEvent
        addGlobalMonitorForEventsMatchingMask:(NSEventMaskLeftMouseDown | NSEventMaskRightMouseDown |
                                              NSEventMaskOtherMouseDown)
                                     handler:^(NSEvent* event) {
        if (s_bongoCatCallback != nullptr) {
            s_bongoCatCallback((int)event.buttonNumber);
        }
    }];
}
