/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// Packets longer than the radio's 32 bytes. A packet that got no answer is sent again, so it can be caught in pieces:
// first the start as usual, then in the next event the radio is told that 4 bytes we already know are the address,
// and delivers what follows. Whitening differs on each channel, so those 4 bytes are worked out anew every time.
#pragma once
#include "ble_phy.h"
namespace ble {

class LongPacket {
public:
    static const uint8_t MOST = 120;
    uint8_t d[MOST];
    uint8_t total = 0;              // with the CRC, 0 = nothing started
    uint8_t failures = 0, run = 0;

    bool active() const { return total; }
    void drop() { total = 0; }

    // The first 32 bytes, already without whitening
    bool begin(const uint8_t * first) {
        total = 0;
        const uint8_t id = first[0] & 3;
        if (!id || (first[0] & 0xE0) || first[1] <= 27 || first[1] + 5 > MOST) return false;
        memcpy(d, first, 32); total = first[1] + 5; have = 256; failures = 0;
        return true;
    }

    // Address for the radio's registers, and how many bits of the packet are over when the radio delivers 32 bytes
    uint16_t sync(uint8_t channel, uint8_t reg[4]) {
        uint8_t air[MOST]; memcpy(air, d, have / 8 + 1); whiten(channel, air, have / 8);
        const uint16_t last = have - 32, first = have > 256 + 24 ? have - 256 - 24 : 16;
        uint8_t best = 0, bestRun = 0; at = last;
        for (uint16_t i = first; i <= last; i++) {
            // The radio wants 0101 in front of an address, so take a place that looks like it. Finishing the packet counts more.
            uint8_t r = 0; while (r < 8 && bit(air, i - 1 - r) != bit(air, i - r)) r++;
            const uint8_t score = r + (i + 288 >= total * 8 ? 6 : 0) + (i - first) / 64;
            // Whitened zeros repeat every 127 bits. The radio would stop at the first copy, so there must be none.
            if (score >= best && !earlier(air, i)) { best = score; bestRun = r; at = i; }
        }
        run = bestRun;
        for (uint8_t i = 0; i < 4; i++) { uint8_t v = 0; for (uint8_t k = 0; k < 8; k++) v = v << 1 | bit(air, at + i * 8 + k); reg[3 - i] = v; }
        return at + 32 + 256;
    }

    // 32 raw bytes after that address. True = the whole packet is there and its CRC is right.
    bool add(uint8_t channel, uint32_t crcInit, const uint8_t * raw) {
        uint8_t key[MOST] = {0}; whiten(channel, key, MOST);
        const uint16_t from = at + 32; uint16_t end = from + 256; if (end > total * 8) end = total * 8;
        for (uint16_t i = from; i < end; i++) {
            const bool v = (raw[(i - from) / 8] >> (7 - (i - from) % 8) & 1) ^ bit(key, i);
            if (i < have) { if (v != bit(d, i)) return fail(); }
            else if (v) d[i / 8] |= 1 << (i & 7); else d[i / 8] &= ~(1 << (i & 7));
        }
        if (end > have) have = end;
        if (have < total * 8) return false;
        for (uint8_t t = 0; t < 2; t++) {
            uint8_t c[3]; crc24(crcInit, d, total - 3, c);
            if (!memcmp(c, d + total - 3, 3)) return true;
            d[0] ^= 0x10;               // "more data" may have changed since the first piece
        }
        total = 0; return false;
    }
    bool fail() { if (++failures >= 6) total = 0; return false; }
    uint8_t length() const { return total - 3; }

private:
    static bool earlier(const uint8_t * air, uint16_t from) {
        uint32_t want = 0, now = 0; for (uint8_t k = 0; k < 32; k++) want = want << 1 | bit(air, from + k);
        for (uint16_t i = 0; i < from + 31; i++) { now = now << 1 | bit(air, i); if (i >= 31 && now == want) return true; }
        return false;
    }
    static bool bit(const uint8_t * p, uint16_t i) { return p[i >> 3] >> (i & 7) & 1; }
    uint16_t have = 0, at = 0;
};
}  // namespace ble
