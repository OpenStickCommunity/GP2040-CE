/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// BLE connection, controller side, for a radio that cannot answer a packet in the same event.
//
// Bluetooth wants the answer 150 us after the other side's packet. The Ci24R1 needs about 160 us just to change
// from receiving to sending. But a packet that got no answer is repeated in the next event, so its length is known:
//   event N    listen, take the packet, stay silent
//   event N+1  do not listen, send the answer at the moment the repeated packet has ended + 150 us
#pragma once
#include <stdint.h>
#include <string.h>
#include "ble_crypto.h"

namespace ble {

struct Outgoing { uint16_t at; uint8_t length; uint8_t pdu[32]; };       // at = us after the anchor
struct Event {
    uint8_t channel;
    bool listen;
    bool fast;                  // 2 Mbps
    bool resync;                // the anchor is only known roughly, use offset and window
    uint32_t offset, window;    // us
    uint8_t count;              // packets to send
    Outgoing out[3];
};

static inline uint16_t airTime(uint8_t pduLength, bool fast = false) { return fast ? (2 + 4 + pduLength + 3) * 4 : (1 + 4 + pduLength + 3) * 8; }
static inline uint16_t le16(const uint8_t * p) { return p[0] | p[1] << 8; }

// What sits on top: gets whole L2CAP payloads of the ATT channel
class AttHandler {
public:
    virtual ~AttHandler() {}
    virtual uint8_t request(const uint8_t * in, uint8_t length, uint8_t * answer) = 0;      // 0 = no answer
    virtual uint8_t notification(uint8_t * out) = 0;                                        // 0 = nothing to send
    virtual bool mayBurst() const { return true; }
};

class Link {
public:
    explicit Link(AttHandler & h) : att(h) {}

    uint32_t access, crcInit;
    uint32_t interval = 0;
    bool lastSendWorked = false;
    bool burst = true;

    // Encryption. The key is most significant byte first, the random numbers must be new for each connection.
    uint8_t ltk[16]; bool hasLtk = false;
    uint8_t randomSkd[8] = {1}, randomIv[4] = {1};
    bool isEncrypted() const { return txOn; }
    bool checkFailed = false;
    uint8_t lengthRx = 27, lengthTx = 27, askTx = 251, features[3] = {0x21, 0x01, 0};
    static void lengths(uint8_t * r, uint8_t rx, uint8_t tx) { const uint16_t a = (rx + 14) * 8, b = (tx + 14) * 8; r[1] = rx; r[2] = 0; r[3] = a; r[4] = a >> 8; r[5] = tx; r[6] = 0; r[7] = b; r[8] = b >> 8; }
    bool askLength = false;         // a Switch 2 waits until the controller asks for the packet length

    // Our address also ends a scan request, and what follows it there is noise. The allowed ranges are narrow
    // enough to tell: about 1 in 10 million random packets passes.
    static bool plausible(const uint8_t * d) {
        const uint16_t in = le16(d + 10), to = le16(d + 14); const uint8_t h = d[21] & 31;
        return d[7] >= 1 && d[7] <= 8 && le16(d + 8) <= in && in >= 4 && in <= 3200 && le16(d + 12) < 500 && to >= 10 && to <= 3200 && !(d[20] & 0xE0) && h >= 1 && h <= 16;     // the rules say 5-16, a Switch 2 uses 1
    }

    bool start(const uint8_t * d) {
        access = le16(d) | (uint32_t)le16(d + 2) << 16;
        crcInit = le16(d + 4) | (uint32_t)d[6] << 16;
        window = d[7] * 1250u; offset = le16(d + 8) * 1250u + 1250;
        interval = le16(d + 10) * 1250u; timeout = le16(d + 14) * 10000u;
        memcpy(map, d + 16, 5); hop = d[21] & 31;
        used = 0; for (uint8_t i = 0; i < 37; i++) used += inMap(i);
        counter = 0xFFFF; unmapped = 0; sn = nesn = 0; known = false; sent = 0; silent = 0;
        controlLength = attLength = attAt = inLength = 0; resync = true; ended = false; lastLength = 0; updatePending = mapPending = false;
        version = false; pending.length = 0; rxOn = txOn = checkFailed = false; rxCounter = txCounter = 0;
        laterLength = 0; fast = phyPending = false; why = 0;
        if (askLength) { uint8_t r[9] = {0x14}; lengths(r, lengthRx, askTx); reply(r, 9); }
        return used >= 2 && plausible(d);
    }

    uint8_t why = 0;                // Bluetooth error code of the end, 8 = lost, 13 = the console ended it, 3D = check failed
    bool isFast() const { return fast; }
    bool allowFast = true;
    bool isEnded() const { return ended; }
    uint16_t eventCounter() const { return counter; }

    void next(Event & e) {
        counter++;
        if (mapPending && counter == mapInstant) {
            memcpy(map, newMap, 5); mapPending = false;
            used = 0; for (uint8_t i = 0; i < 37; i++) used += inMap(i);
        }
        if (phyPending && counter == phyInstant) { phyPending = false; fast = newFast; }
        e.fast = fast;
        e.resync = resync; e.offset = offset; e.window = window; e.count = 0;
        if (updatePending && counter == updateInstant) {
            updatePending = false;
            e.resync = resync = true;
            e.offset = interval + newOffset; e.window = window = newWindow;
            interval = newInterval; timeout = newTimeout; known = false;
        }
        offset = interval;
        unmapped = (unmapped + hop) % 37;
        e.channel = inMap(unmapped) ? unmapped : remap(unmapped % used);
        e.listen = !known;
        silent += interval;
        if (silent > timeout) { ended = true; why = 0x08; }
        if (known) prepare(e);
    }

    // The packet of a listening event, or length 0 for nothing
    // A full encrypted packet is 33 bytes, one more than the radio holds. Then length is 33, but only 32 are there.
    bool sendsNext() const { return known; }

    // Part of a long packet was heard: the connection is alive, but there is nothing to answer yet
    void heardPart() { silent = 0; resync = false; window = 0; }

    // Vibration is long and comes all the time. Its start is enough to know what it is, then it counts as received.
    // "first" = the 32 bytes that fit. False = not vibration, get the rest.
    bool receivedVibration(const uint8_t * first) {
        const uint8_t length = first[1] + 2;
        uint8_t t[32]; memcpy(t, first, 32);
        const bool fresh = (first[0] >> 3 & 1) == nesn;
        if (rxOn) { uint8_t c[4]; cipher.crypt(true, fresh ? rxCounter : rxCounter - 1, t[0], t + 2, 30, false, c); }
        const uint8_t body = first[1] - (rxOn ? 4 : 0);
        if ((t[0] & 3) != 2 || t[2] != body - 4 || t[3] || t[4] != 4 || t[5] || t[6] != 0x52 || t[7] != 0x12 || t[8]) return false;
        skipBody = true; received(first, length); skipBody = false;
        return true;
    }

    void received(const uint8_t * p, uint8_t length) {
        if (!length) return;
        silent = 0; resync = false; window = 0;
        const bool theirSn = p[0] >> 3 & 1, theirNesn = p[0] >> 2 & 1;
        if (sent) settleBurst(theirNesn, length > 2 && length == lastLength && !memcmp(p + 1, last + 1, stored(length) - 1) && theirSn == (last[0] >> 3 & 1));
        if (theirSn == nesn) { nesn ^= 1; if (skipBody) { if (rxOn) rxCounter++; } else if (!rxOn || length <= 2) fresh(p, length); else decrypted(p, length); }
        knownLength = lastLength = length; memcpy(last, p, stored(length));
        known = true;
    }

private:
    static uint8_t stored(uint8_t length) { return length > 32 ? 32 : length; }

    void decrypted(const uint8_t * p, uint8_t length) {
        uint8_t d[128], check[4];
        if (length < 7) { ended = checkFailed = true; why = 0x3D; return; }
        const uint8_t n = length - 6;
        memcpy(d, p, 2 + n);
        cipher.crypt(true, rxCounter++, p[0], d + 2, n, false, check);
        if (memcmp(check, p + 2 + n, length == 33 ? 3 : 4)) { ended = checkFailed = true; why = 0x3D; return; }
        d[1] = n;
        fresh(d, n + 2);
    }

    bool inMap(uint8_t c) const { return map[c >> 3] >> (c & 7) & 1; }
    uint8_t remap(uint8_t n) const { for (uint8_t c = 0; c < 37; c++) if (inMap(c) && !n--) return c; return 0; }

    // How many of the packets sent blind have arrived. Only odd or even is certain, take the most likely number.
    void settleBurst(bool theirNesn, bool repeated) {
        uint8_t got = repeated ? 0 : sent;
        if (got && ((got & 1) != 0) != (theirNesn != snAtStart)) got--;
        sn = snAtStart ^ (got & 1);
        // Each one that arrived also confirmed one of theirs. The first was really received here, the rest were guesses.
        nesn = got ? nesnAtStart ^ ((got - 1) & 1) : nesnAtStart;
        lastSendWorked = got;
        for (uint8_t i = 0; i < got; i++) advance();
        sent = 0;
    }

    void advance() {
        if (pending.length && pending.locked) txCounter++;
        if (pending.length) { if (pending.kind == 1) { controlLength = 0; if (control[0] == 0x04) { control[0] = 0x05; controlLength = 1; rxOn = true; } else if (laterLength) { memcpy(control, later, laterLength); controlLength = laterLength; laterLength = 0; } } else if (pending.kind == 2) { attAt += pending.length; if (attAt >= attLength) attLength = attAt = 0; } }
        pending = queue1; queue1 = queue2; queue2.length = 0;
    }

    struct Piece { uint8_t kind = 0, length = 0; bool locked = false; };     // 1 = control, 2 = part of the ATT message, 0 = empty

    void prepare(Event & e) {
        known = false;
        snAtStart = sn; nesnAtStart = nesn; sent = 0;
        if (!attLength && rxOn == txOn) careful = !att.mayBurst(), attLength = wrap(att.notification(attOut + 4)), attAt = 0;
        pending = queue1 = queue2 = Piece();
        const bool notify = attLength && attOut[4] == 0x1B;
        // Encrypted packets are counted, so there it must be certain what arrived
        const uint8_t most = burst && !careful && !txOn && notify && !controlLength ? 3 : 1;
        uint16_t at = airTime(knownLength, fast) + 150, from = attAt;
        bool s = sn, n = nesn;
        for (uint8_t i = 0; i < most; i++) {
            Outgoing & o = e.out[i];
            Piece & piece = i == 0 ? pending : i == 1 ? queue1 : queue2;
            uint8_t body = 0, id = 1;
            if (controlLength) { id = 3; body = controlLength; memcpy(o.pdu + 2, control, body); piece.kind = 1; }
            else if (from < attLength) {
                const uint8_t room = txOn ? 24 : 27;      // the radio sends the first byte as part of the address, so one more fits
                body = attLength - from > room ? room : attLength - from;
                id = from ? 1 : 2; memcpy(o.pdu + 2, attOut + from, body); piece.kind = 2; from += body;
            }
            piece.length = body; piece.locked = false;
            const bool more = i + 1 < most && from < attLength;
            o.pdu[0] = id | n << 2 | s << 3 | more << 4; o.pdu[1] = body; o.length = 2 + body; o.at = at;
            if (body && id == 3 && control[0] == 0x06) txOn = true;
            if (body && txOn) { cipher.crypt(false, txCounter, o.pdu[0], o.pdu + 2, body, true, o.pdu + 2 + body); o.pdu[1] += 4; o.length += 4; piece.locked = true; }
            e.count = ++sent;
            at += airTime(o.length, fast) + 150 + airTime(2, fast) + 150;
            s ^= 1; n ^= 1;
            if (!more) break;
        }
    }

    uint16_t wrap(uint8_t n) {
        if (!n) return 0;
        attOut[0] = n; attOut[1] = 0; attOut[2] = 4; attOut[3] = 0;
        return n + 4;
    }

    void fresh(const uint8_t * p, uint8_t length) {
        const uint8_t id = p[0] & 3, n = p[1]; p += 2;
        if (!n || length < n + 2) return;
        if (id == 3) { controlPacket(p, n); return; }
        if (id == 2) { inLength = 0; }
        if (inLength + n > sizeof(in)) { inLength = 0; return; }
        memcpy(in + inLength, p, n); inLength += n;
        if (inLength >= 4 && inLength >= le16(in) + 4) {
            if (le16(in + 2) == 4) {
                const uint8_t a = att.request(in + 4, le16(in), answer);
                if (a) { memcpy(attOut + 4, answer, a); attLength = wrap(a); attAt = 0; }
            } else if (le16(in + 2) == 5 && in[4] != 0x01) {
                const uint8_t r[] = {6, 0, 5, 0, 1, in[5], 2, 0, 0, 0}; memcpy(attOut, r, 10); attLength = 10; attAt = 0;
            } else if (le16(in + 2) == 6) {
                const uint8_t r[] = {2, 0, 6, 0, 5, 5}; if (in[4] == 1) { memcpy(attOut, r, 6); attLength = 6; attAt = 0; }
            }
            inLength = 0;
        }
    }

    void reply(const uint8_t * d, uint8_t n) {
        if (controlLength) { memcpy(later, d, n); laterLength = n; }
        else { memcpy(control, d, n); controlLength = n; }
    }

    void controlPacket(const uint8_t * p, uint8_t n) {
        switch (p[0]) {
            case 0x00:              // connection update
                newWindow = p[1] * 1250u; newOffset = le16(p + 2) * 1250u; newInterval = le16(p + 4) * 1250u;
                newTimeout = le16(p + 8) * 10000u; updateInstant = le16(p + 10); updatePending = true; break;
            case 0x01: memcpy(newMap, p + 1, 5); mapInstant = le16(p + 6); mapPending = true; break;
            case 0x02: ended = true; why = p[1]; break;
            case 0x08: case 0x0E: { const uint8_t r[9] = {0x09, features[0], features[1], features[2]}; reply(r, 9); break; }  // encryption, packet length, 2 Mbps (then refused): a Switch 2 stops without
            case 0x0C: { const uint8_t r[6] = {0x0C, 8, 0xFF, 0xFF, 0, 0}; if (!version) reply(r, 6); version = true; break; }
            case 0x14: { uint8_t r[9] = {0x15}; lengths(r, lengthRx, lengthTx); reply(r, 9); break; }     // packet length: the smallest
            case 0x12: { const uint8_t r[1] = {0x13}; reply(r, 1); break; }                         // ping
            case 0x16: { const uint8_t v = allowFast ? 3 : 1, r[3] = {0x17, v, v}; reply(r, 3); break; }
            case 0x03:              // encryption: p = rand 8, ediv 2, skd 8, iv 4
                if (!hasLtk) { const uint8_t r[2] = {0x0D, 0x06}; reply(r, 2); break; }
                { uint8_t r[13] = {0x04}; memcpy(r + 1, randomSkd, 8); memcpy(r + 9, randomIv, 4); reply(r, 13); }
                cipher.start(ltk, p + 11, randomSkd, p + 19, randomIv); rxCounter = txCounter = 0; attLength = attAt = 0; break;
            case 0x06: { const uint8_t r[1] = {0x06}; reply(r, 1); break; }
            case 0x18: if (p[1] | p[2]) { newFast = p[1] == 2; phyInstant = le16(p + 3); phyPending = true; } break;       // both directions together
            case 0x07: case 0x0D: case 0x11: case 0x09: case 0x13: case 0x15: break;
            default: { const uint8_t r[2] = {0x07, p[0]}; reply(r, 2); }
        }
        (void)n;
    }

    AttHandler & att;
    Cipher cipher; uint64_t rxCounter = 0, txCounter = 0; bool rxOn = false, txOn = false;
    uint32_t timeout = 0, offset = 0, window = 0, silent = 0, newWindow = 0, newOffset = 0, newInterval = 0, newTimeout = 0;
    uint8_t map[5], newMap[5], used = 0, hop = 0, unmapped = 0;
    uint16_t counter = 0, updateInstant = 0, mapInstant = 0;
    bool sn = false, nesn = false, snAtStart = false, nesnAtStart = false, known = false, resync = true, ended = false;
    bool fast = false, newFast = false, phyPending = false; uint16_t phyInstant = 0;
    bool skipBody = false;
    bool careful = false, updatePending = false, mapPending = false, version = false;
    uint8_t knownLength = 2, sent = 0, lastLength = 0, last[32];
    Piece pending, queue1, queue2;
    uint8_t control[27], controlLength = 0, later[27], laterLength = 0;
    uint8_t attOut[132], answer[128], in[132];
    uint16_t attLength = 0, attAt = 0, inLength = 0;
};

}  // namespace ble
