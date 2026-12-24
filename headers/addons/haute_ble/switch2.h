/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// A Pro Controller 2 over Bluetooth LE, as a Switch 2 sees it. Protocol notes: ndeadly/switch2_controller_research.
// The command answers follow Switch2ProDriver.
#pragma once
#include "ble_link.h"
namespace ble {

class Switch2 : public AttHandler {
public:
    uint8_t address[6] = {0};           // our own, least significant byte first
    uint8_t ltk[16]; bool hasLtk = false, paired = false;
    uint32_t reports = 0;
    uint8_t host[6] = {0};
    uint8_t reportLength = 63;
    uint8_t maxSkip = 0, skipped = 0, sentInput[9] = {0};     // how many turns without news may pass without a report
    void (*input)(uint8_t s[9]) = nullptr;      // 3 bytes buttons, 3 left stick, 3 right stick
    void (*taken)() = nullptr;

    void reset() { mtu = 23; queued = 0; streaming = false; reports = 0; }
    bool isStreaming() const { return streaming; }
    uint16_t mtu = 23;

    bool mayBurst() const override { return !queued; }

    uint8_t notification(uint8_t * out) override {
        out[0] = 0x1B; out[2] = 0;
        if (queued) {
            const uint8_t n = replyLength[0];
            out[1] = 0x1E; memcpy(out + 3, reply[0], n);
            queued--; for (uint8_t i = 0; i < queued; i++) { memcpy(reply[i], reply[i + 1], sizeof(reply[0])); replyLength[i] = replyLength[i + 1]; }
            return n + 3;
        }
        if (!streaming) return 0;
        // Nothing changed: rather keep the link free, so the next press does not have to wait for a report under way
        uint8_t now[9] = {0, 0, 0, 0x00, 0x08, 0x80, 0x00, 0x08, 0x80}; if (input) input(now);
        if (reports > 60 && skipped < maxSkip && !memcmp(now, sentInput, 9)) { skipped++; return 0; }
        skipped = 0; memcpy(sentInput, now, 9); if (taken) taken();
        out[1] = 0x0E;
        uint8_t * r = out + 3; memset(r, 0, 63);
        r[0] = reports++; r[1] = 0x1C;
        memcpy(r + 2, now, 9);
        r[11] = 0x38;
        return reportLength + 3;
    }

    uint8_t request(const uint8_t * q, uint8_t n, uint8_t * a) override {
        const uint16_t h = n > 2 ? le16(q + 1) : 0;
        switch (q[0]) {
            case 0x02: mtu = h < 23 ? 23 : h; a[0] = 3; a[1] = 0; a[2] = 2; return 3;
            case 0x08: {            // read by type: the console asks for two values by their UUID
                static const uint8_t base[15] = {0xD2, 0x6B, 0xF9, 0x56, 0x19, 0x51, 0x8F, 0x30, 0x4E, 0x64, 0x19, 0x5D, 0xAF, 0xC5, 0x00};
                if (n == 21 && !memcmp(q + 6, base, 15) && h <= 2 && q[5] == 0x81) { static const uint8_t r[] = {9, 9, 2, 0, 4, 0, 5, 0, 1, 1, 0}; memcpy(a, r, 11); return 11; }
                if (n == 21 && !memcmp(q + 6, base, 15) && h <= 6 && q[5] == 0x83) { static const uint8_t r[] = {9, 10, 6, 0, 0x44, 0x3D, 0xD0, 0x15, 0xF8, 0x9E, 0x93, 0x2E}; memcpy(a, r, 12); return 12; }
                return error(q[0], h, 0x0A, a);
            }
            case 0x12: case 0x52:
                if (h == 0x0F && n >= 4) streaming = q[3] & 1;
                // Vibration in front, the command behind it. Handle 14 has only the command.
                if (h == 0x16 && n >= 3 + 33 + 8) command(q + 36, n - 36);
                else if (h == 0x14 && n >= 3 + 8) command(q + 3, n - 3);
                if (q[0] == 0x52) return 0;
                a[0] = 0x13; return 1;
            case 0x1E: return 0;
            default: return q[0] & 0x40 ? 0 : error(q[0], h, 0x0A, a);
        }
    }

private:
    static uint8_t error(uint8_t op, uint16_t h, uint8_t code, uint8_t * a) { a[0] = 1; a[1] = op; a[2] = h; a[3] = h >> 8; a[4] = code; return 5; }

    void answer(uint8_t cmd, uint8_t sub, const uint8_t * d, uint8_t n) {
        if (queued >= 3) return;
        uint8_t * r = reply[queued]; memset(r, 0, 22);
        r[14] = cmd; r[15] = 1; r[16] = 1; r[17] = sub; r[18] = 0x10; r[19] = 0x78;
        if (n) memcpy(r + 22, d, n);
        replyLength[queued++] = 22 + n;
    }

    static void overlay(uint32_t at, uint8_t * out, uint8_t n, uint32_t from, const uint8_t * block, uint8_t size) {
        for (uint8_t i = 0; i < n; i++) if (at + i >= from && at + i < from + size) out[i] = block[at + i - from];
    }

    void command(const uint8_t * q, uint8_t n) {
        const uint8_t c = q[0], s = q[3]; const uint8_t * p = q + 8;
        uint8_t d[72] = {0};
        if (c == 0x02 && (s == 1 || s == 4) && n >= 16) {
            static const uint8_t f13000[] = {1, 0, 'H', 'E', 'J', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', 0, 0, 0x7E, 5, 0x69, 0x20, 1, 6, 1, 0x23, 0x23, 0x23, 0xA0, 0xA0, 0xA0, 0xE6, 0xE6, 0xE6, 0x32, 0x32, 0x32};
            static const uint8_t f13040[] = {0x85,0x2e,0xec,0x41,0x49,0xec,0x20,0xbc,0xc5,0x5d,0x3f,0xbc,0xad,0x11,0x42,0x3b};
            static const uint8_t f13080[] = {0x01,0xad,0xd9,0x9a,0x55,0x56,0x65,0xa0,0x00,0x0a,0xa0,0x00,0x0a,0xe2,0x20,0x0e,0xe2,0x20,0x0e,0x9a,0xad,0xd9,0x9a,0xad,0xd9,0x0a,0xa5,0x50,0x0a,0xa5,0x50,0x2f,0xf6,0x62,0x2f,0xf6,0x62,0x0a,0xff,0xff,0xbc,0x97,0x85,0x4f,0x16,0x5f,0x2e,0x96,0x61};
            static const uint8_t f130c0[] = {0x01,0xad,0xd9,0x9a,0x55,0x56,0x65,0xa0,0x00,0x0a,0xa0,0x00,0x0a,0xe2,0x20,0x0e,0xe2,0x20,0x0e,0x9a,0xad,0xd9,0x9a,0xad,0xd9,0x0a,0xa5,0x50,0x0a,0xa5,0x50,0x2f,0xf6,0x62,0x2f,0xf6,0x62,0x0a,0xff,0xff,0x73,0x38,0x82,0xf5,0x55,0x60,0x2a,0x56,0x64};
            static const uint8_t f13100[] = {0,0,0,0,0,0,0,0,0,0,0,0,0xfe,0xd2,0x7e,0xbd,0x33,0x8a,0xbe,0xbe,0xaa,0x82,0x20,0x41};
            const uint8_t size = p[0] > 64 ? 64 : p[0]; const uint32_t at = le16(p + 4) | (uint32_t)le16(p + 6) << 16;
            d[0] = size; memcpy(d + 4, p + 4, 4); memset(d + 8, 0xFF, size);
            uint8_t info[sizeof(f13000)]; memcpy(info, f13000, sizeof(info));
            // The serial number comes from our address, so it is different on every controller
            for (uint8_t i = 0; i < 11; i++) info[5 + i] = '0' + (address[i % 6] * (i + 7) + address[(i + 1) % 6]) % 10;
            overlay(at, d + 8, size, 0x13000, info, sizeof(info)); overlay(at, d + 8, size, 0x13040, f13040, sizeof(f13040));
            overlay(at, d + 8, size, 0x13080, f13080, sizeof(f13080)); overlay(at, d + 8, size, 0x130C0, f130c0, sizeof(f130c0));
            overlay(at, d + 8, size, 0x13100, f13100, sizeof(f13100));
            answer(c, s, d, 8 + size);
        } else if (c == 0x07 && s == 1) answer(c, s, d, 1);
        else if (c == 0x16 && s == 1) answer(c, s, d, 24);
        else if (c == 0x15) pairing(s, p, n - 8);
        else if (c == 0x0C && s == 1) {
            const uint8_t f = p[0]; if (f & 1) d[4] = 7; if (f & 2) d[5] = 7; if (f & 4) d[6] = 1; if (f & 0x80) d[7] = 1; if (f & 0x10) d[8] = 1; if (f & 0x20) d[9] = 3;
            answer(c, s, d, 12);
        } else if (c == 0x0C) answer(c, s, d, 4);
        else if (c == 0x0B && s == 3) { d[0] = 0xA5; d[1] = 0x0E; answer(c, s, d, 4); }
        else if (c == 0x0B && s == 4) { d[0] = 0x34; d[2] = 0x83; answer(c, s, d, 4); }
        else if (c == 0x0B && s == 6) { d[0] = 0x11; answer(c, s, d, 4); }
        else if (c == 0x10 && s == 1) { static const uint8_t r[] = {2, 1, 4, 2, 0x0C, 0, 0, 0, 0, 2, 3, 0}; answer(c, s, r, 12); }
        else if ((c == 0x11 || c == 0x13) && s == 1) { d[0] = 1; answer(c, s, d, 4); }
        else if (c == 0x11 && s == 3) { static const uint8_t r[] = {1,0x20,3,0,0,0x0a,0xe8,0x1c,0x3b,0x79,0x7d,0x8b,0x3a,0x0a,0xe8,0x9c,0x42,0x58,0xa0,0x0b,0x42,0x0a,0xe8,0x9c,0x41,0x58,0xa0,0x0b,0x41}; answer(c, s, r, 29); }
        else if (c == 0x01 && s == 0x0C) { static const uint8_t r[] = {0x61, 0x12, 0x50, 0x10}; answer(c, s, r, 4); }
        else if (c == 0x18 && s == 1) { static const uint8_t r[] = {0, 0, 0x40, 0xF0, 0, 0, 0x60, 0}; answer(c, s, r, 8); }     // without it the console ignores the buttons
        else if (c == 0x18 && s == 3) { d[0] = p[0]; answer(c, s, d, 1); }
        else if (c == 0x03 && s == 0x0D) { d[0] = 1; answer(c, s, d, 4); }
        else answer(c, s, d, 0);
    }

    // Both sides swap 16 bytes, the key is one XOR the other
    void pairing(uint8_t s, const uint8_t * p, uint8_t n) {
        static const uint8_t own[16] = {0x5C, 0xF6, 0xEE, 0x79, 0x2C, 0xDF, 0x05, 0xE1, 0xBA, 0x2B, 0x63, 0x25, 0xC4, 0x1A, 0x5F, 0x10};
        uint8_t d[17] = {1};
        if (s == 1 && n >= 8) memcpy(host, p + 2, 6);
        if (s == 1) { d[1] = 4; d[2] = 1; memcpy(d + 3, address, 6); answer(0x15, s, d, 9); }
        else if (s == 4 && n >= 17) {
            for (uint8_t i = 0; i < 16; i++) ltk[15 - i] = p[1 + i] ^ own[i];
            hasLtk = true; memcpy(d + 1, own, 16); answer(0x15, s, d, 17);
        } else if (s == 2 && n >= 17) {
            uint8_t c[16]; for (uint8_t i = 0; i < 16; i++) c[i] = p[16 - i];
            Aes aes; aes.key(ltk); aes.encrypt(c, d + 1); answer(0x15, s, d, 17);
        } else { if (s == 3) paired = true; answer(0x15, s, d, s == 3 ? 1 : 0); }
    }

    uint8_t reply[3][96], replyLength[3], queued = 0;
    bool streaming = false;
};
}  // namespace ble
