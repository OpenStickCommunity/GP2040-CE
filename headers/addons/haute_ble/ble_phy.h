/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// BLE link layer packets in software: bit order, whitening, CRC.
#pragma once
#include <stdint.h>
#include <string.h>

namespace ble {

static const uint32_t ADV_ACCESS = 0x8E89BED6;
static const uint32_t ADV_CRC = 0x555555;

inline uint8_t rev8(uint8_t v) {
    v = (v >> 4) | (v << 4);
    v = ((v & 0xCC) >> 2) | ((v & 0x33) << 2);
    return ((v & 0xAA) >> 1) | ((v & 0x55) << 1);
}

// Channel index 0-39 to the offset from 2400 MHz
inline uint8_t frequency(uint8_t index) {
    if (index == 37) return 2;
    if (index == 38) return 26;
    if (index == 39) return 80;
    return index <= 10 ? 4 + index * 2 : 6 + index * 2;
}

// x^7 + x^4 + 1, position 0 = 1, positions 1-6 = channel index, most significant bit first
inline void whiten(uint8_t index, uint8_t * data, uint8_t length, uint16_t skipBits = 0) {
    uint8_t lfsr = rev8(index) | 2;
    for (uint32_t bit = 0; bit < skipBits + length * 8u; bit++) {
        const uint8_t out = lfsr >> 7;
        if (bit >= skipBits && out) data[(bit - skipBits) / 8] ^= 1 << ((bit - skipBits) & 7);
        lfsr <<= 1;
        if (out) lfsr ^= 0x22;
    }
}

// 24 bit CRC over the header and payload. Result is in the order the bytes go out.
inline void crc24(uint32_t init, const uint8_t * data, uint8_t length, uint8_t out[3]) {
    uint32_t state = 0;
    for (uint8_t i = 0; i < 24; i++)
        if (init & (1u << i)) state |= 1u << (23 - i);
    while (length--) {
        state ^= *data++;
        for (uint8_t i = 0; i < 8; i++)
            state = (state & 1) ? (state >> 1) ^ 0xDA6000 : state >> 1;
    }
    out[0] = state;
    out[1] = state >> 8;
    out[2] = state >> 16;
}

// The radio sends the most significant bit first, Bluetooth the least significant one
inline void toAir(uint8_t * data, uint8_t length) {
    while (length--) { *data = rev8(*data); data++; }
}

// PDU to raw air bytes (whitened, CRC added). Returns the length.
inline uint8_t encode(uint8_t index, uint32_t crcInit, const uint8_t * pdu, uint8_t length, uint8_t * out) {
    memmove(out, pdu, length);
    crc24(crcInit, out, length, out + length);
    whiten(index, out, length + 3);
    toAir(out, length + 3);
    return length + 3;
}

// Raw air bytes to a PDU in place. Returns the PDU length, 0 if the CRC is wrong or it did not fit.
inline uint8_t decode(uint8_t index, uint32_t crcInit, uint8_t * data, uint8_t available, uint8_t lengthMask = 0x3F) {
    toAir(data, available);
    whiten(index, data, available);
    const uint8_t length = 2 + (data[1] & lengthMask);
    if (length + 3 > available) return 0;
    uint8_t crc[3];
    crc24(crcInit, data, length, crc);
    return memcmp(crc, data + length, 3) == 0 ? length : 0;
}

// The address as the radio's registers want it (it sends the last byte first)
inline void accessToRegister(uint32_t access, uint8_t out[4]) {
    for (uint8_t i = 0; i < 4; i++) out[3 - i] = rev8(access >> (8 * i));
}

}  // namespace ble
