/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _HauteBle_H
#define _HauteBle_H

#include <cstdint>

// A Pro Controller 2 over Bluetooth LE with the Ci24R1 radio. Needs only the Pico SDK.
class HauteBle {
public:
    static const uint8_t BOND_SIZE = 28;        // own address, console address, key

    struct Input {
        uint8_t buttons[3];                     // as in a Pro Controller 2 report
        uint8_t sticks[6];
    };

    struct Stats {
        uint32_t adverts, links, events, heard, sent, accepted, late, skipped, reports, slowest, slow, behind, interval;
        uint8_t lastEnd;                        // Bluetooth error code of the last end, 8 = lost, 13 = ended by the console
    };

    static bool begin();                                    // false: no radio found
    static void start(const uint8_t * bond);                // nullptr = pair with a new console
    static void stop();
    static bool isRunning();
    static bool isPairing();
    static bool isLinked();
    static void setInput(const Input & input);
    static void wake();
    static bool takeNewBond(uint8_t bond[BOND_SIZE]);       // true once after a new pairing, save it then
    static Stats getStats();
};

#endif  // _HauteBle_H
