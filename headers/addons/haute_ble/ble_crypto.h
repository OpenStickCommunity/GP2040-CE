/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// AES-128 and the BLE packet encryption (CCM, 4 byte check). Plain code, no tables to fetch at odd times.
#pragma once
#include <stdint.h>
#include <string.h>
namespace ble {

class Aes {
public:
    void key(const uint8_t k[16]) {         // most significant byte first
        if (!ready()) build();
        memcpy(round, k, 16);
        uint8_t rc = 1;
        for (uint8_t i = 16; i < 176; i += 4) {
            uint8_t t[4]; memcpy(t, round + i - 4, 4);
            if (i % 16 == 0) { const uint8_t f = t[0]; t[0] = sbox()[t[1]] ^ rc; t[1] = sbox()[t[2]]; t[2] = sbox()[t[3]]; t[3] = sbox()[f]; rc = twice(rc); }
            for (uint8_t j = 0; j < 4; j++) round[i + j] = round[i - 16 + j] ^ t[j];
        }
    }
    void encrypt(const uint8_t in[16], uint8_t out[16]) const {
        uint8_t s[16], t[16];
        for (uint8_t i = 0; i < 16; i++) s[i] = in[i] ^ round[i];
        for (uint8_t r = 1; r <= 10; r++) {
            for (uint8_t i = 0; i < 16; i++) t[i] = sbox()[s[(i + 4 * (i & 3)) & 15]];
            if (r < 10) for (uint8_t c = 0; c < 16; c += 4) {
                const uint8_t all = t[c] ^ t[c + 1] ^ t[c + 2] ^ t[c + 3];
                for (uint8_t i = 0; i < 4; i++) s[c + i] = t[c + i] ^ all ^ twice(t[c + i] ^ t[c + ((i + 1) & 3)]);
            } else memcpy(s, t, 16);
            for (uint8_t i = 0; i < 16; i++) s[i] ^= round[r * 16 + i];
        }
        memcpy(out, s, 16);
    }
private:
    static uint8_t twice(uint8_t v) { return v << 1 ^ (v & 0x80 ? 0x1B : 0); }
    static uint8_t * sbox() { static uint8_t s[256]; return s; }
    static bool & ready() { static bool r = false; return r; }
    static void build() {
        uint8_t p = 1, q = 1;
        do {
            p = p ^ twice(p);
            q ^= q << 1; q ^= q << 2; q ^= q << 4; if (q & 0x80) q ^= 0x09;
            const auto rot = [](uint8_t v, uint8_t n) { return (uint8_t)(v << n | v >> (8 - n)); };
            sbox()[p] = q ^ rot(q, 1) ^ rot(q, 2) ^ rot(q, 3) ^ rot(q, 4) ^ 0x63;
        } while (p != 1);
        sbox()[0] = 0x63; ready() = true;
    }
    uint8_t round[176];
};

class Cipher {
public:
    // ltk most significant byte first, the others as they are in the packets (least significant first)
    void start(const uint8_t ltk[16], const uint8_t skdCentral[8], const uint8_t skdOwn[8], const uint8_t ivCentral[4], const uint8_t ivOwn[4]) {
        uint8_t skd[16], session[16];
        for (uint8_t i = 0; i < 8; i++) { skd[15 - i] = skdCentral[i]; skd[7 - i] = skdOwn[i]; }
        aes.key(ltk); aes.encrypt(skd, session); aes.key(session);
        memcpy(iv, ivCentral, 4); memcpy(iv + 4, ivOwn, 4);
    }
    // In place. mic = where the 4 check bytes go when encrypting. Returns the check bytes in "check".
    void crypt(bool fromCentral, uint64_t counter, uint8_t header, uint8_t * data, uint8_t n, bool encrypting, uint8_t check[4]) const {
        uint8_t nonce[13], x[16], b[16], pad[16];
        for (uint8_t i = 0; i < 5; i++) nonce[i] = counter >> (8 * i);
        nonce[4] = (nonce[4] & 0x7F) | (fromCentral ? 0x80 : 0);
        memcpy(nonce + 5, iv, 8);
        b[0] = 0x49; memcpy(b + 1, nonce, 13); b[14] = 0; b[15] = n;
        aes.encrypt(b, x);
        x[1] ^= 1; x[2] ^= header & 0xE3;
        aes.encrypt(x, x);
        b[0] = 1;
        for (uint8_t at = 0, block = 1; at < n; at += 16, block++) {
            const uint8_t k = n - at < 16 ? n - at : 16;
            if (encrypting) for (uint8_t i = 0; i < k; i++) x[i] ^= data[at + i];
            b[15] = block; aes.encrypt(b, pad);
            for (uint8_t i = 0; i < k; i++) data[at + i] ^= pad[i];
            if (!encrypting) for (uint8_t i = 0; i < k; i++) x[i] ^= data[at + i];
            aes.encrypt(x, x);
        }
        b[15] = 0; aes.encrypt(b, pad);
        for (uint8_t i = 0; i < 4; i++) check[i] = x[i] ^ pad[i];
    }
private:
    Aes aes; uint8_t iv[8];
};
}  // namespace ble
