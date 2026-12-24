/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// Ci24R1 on the HauteBox One: GP30 clock, GP31 data, GP32 select. Register names from the datasheet, Rev 1.4.
#pragma once
#include <initializer_list>
#include "pico/stdlib.h"
#include "hardware/sync.h"
#include "hardware/timer.h"

namespace ci24 {
static const uint CLK = 30, DATA = 31, CS = 32;
enum : uint8_t { CONFIG = 0, EN_AA, EN_RXADDR, SETUP_AW, SETUP_RETR, RF_CH, RF_SETUP, STATUS, RX_ADDR_P0 = 0x0A,
                 REG0F = 0x0F, TX_ADDR = 0x10, RX_PW_P0 = 0x11, DYNPD = 0x1C, FEATURE = 0x1D };
enum : uint8_t { CE_ON = 0x70, CE_OFF = 0x71, SELSPI = 0x74, SELIRQ = 0x75, R_PAYLOAD = 0x61, W_PAYLOAD = 0xA0,
                 FLUSH_TX = 0xE1, FLUSH_RX = 0xE2 };
enum : uint8_t { RX_DR = 0x40, TX_DS = 0x20 };

static inline void gap() { busy_wait_at_least_cycles(7); }     // about 47 ns, the chip wants 40

static void __no_inline_not_in_flash_func(out)(uint8_t v) {
    for (int i = 0; i < 8; i++, v <<= 1) {
        gpio_put(DATA, v & 0x80); gap();
        gpio_put(CLK, 1); gap();
        gpio_put(CLK, 0);
    }
}
static uint8_t __no_inline_not_in_flash_func(in)() {
    uint8_t v = 0;
    for (int i = 0; i < 8; i++) {
        gap(); gpio_put(CLK, 1); gap();
        v = v << 1 | gpio_get(DATA);
        gpio_put(CLK, 0);
    }
    return v;
}
static inline void select() { gpio_put(CS, 0); gap(); }
static inline void release() { gap(); gpio_put(CS, 1); gap(); }

static void __not_in_flash_func(command)(uint8_t c) { select(); out(c); release(); }
static void __not_in_flash_func(write)(uint8_t c, const uint8_t * d, uint8_t n) {
    select(); out(c); while (n--) out(*d++); release();
}
static void __not_in_flash_func(read)(uint8_t c, uint8_t * d, uint8_t n) {
    select(); out(c);
    gpio_set_dir(DATA, GPIO_IN);
    while (n--) *d++ = in();
    release();
    gpio_set_dir(DATA, GPIO_OUT);
}
static void __not_in_flash_func(set)(uint8_t r, uint8_t v) { write(0x20 | r, &v, 1); }
static uint8_t __not_in_flash_func(get)(uint8_t r) { uint8_t v; read(r, &v, 1); return v; }

// The data pin turns into an interrupt output (low = something happened) until irqOff()
static void __not_in_flash_func(irqOn)() { command(SELIRQ); gpio_set_dir(DATA, GPIO_IN); }
static void __not_in_flash_func(irqOff)() { gpio_set_dir(DATA, GPIO_OUT); command(SELSPI); }

// Register 0F has several banks, picked by the top bits of EN_AA and EN_RXADDR. Pipe 0 only, no acknowledge.
static void setBank(uint8_t bank, uint8_t v) {
    set(EN_AA, (bank & 3) << 6); set(EN_RXADDR, (bank >> 2) << 6 | 1);
    set(REG0F, v);
    set(EN_AA, 0); set(EN_RXADDR, 1);
}
static bool begin() {
    for (uint p : {CS, CLK, DATA}) { gpio_init(p); gpio_put(p, p == CS); gpio_set_dir(p, GPIO_OUT); }
    gpio_pull_up(DATA);
    irqOff(); command(CE_OFF);
    set(CONFIG, 0x02); sleep_ms(5);
    setBank(2, 0xB0);                       // 16.5 pF crystal capacitors
    set(SETUP_RETR, 0); set(DYNPD, 0); set(FEATURE, 0);
    set(SETUP_AW, 2);                       // 4 byte address
    set(RF_SETUP, 0x05);                    // 1 Mbps, 9 dBm
    set(STATUS, 0x70); command(FLUSH_TX); command(FLUSH_RX);
    return get(CONFIG) == 0x02 && get(SETUP_AW) == 2;
}
static void address(const uint8_t a[4]) { write(0x20 | TX_ADDR, a, 4); write(0x20 | RX_ADDR_P0, a, 4); }
}  // namespace ci24
