/*
 * SPDX-License-Identifier: MIT AND Zlib
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 *
 * The controller protocol is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt.
 */

#include "hosts/XboxOneHost.h"

#include "tusb.h"
#include "drivermanager.h"
#include "drivers/shared/xinput_host.h"

namespace {

enum GipCommand : uint8_t {
    GIP_CMD_ACK = 0x01,
    GIP_CMD_ANNOUNCE = 0x02,
    GIP_CMD_POWER = 0x05,
    GIP_CMD_AUTH = 0x06,
    GIP_CMD_GUIDE = 0x07,
    GIP_CMD_RUMBLE = 0x09,
    GIP_CMD_LED = 0x0A,
    GIP_CMD_INPUT = 0x20,
};

constexpr uint8_t GIP_FLAG_ACK_REQUESTED = 0x10;
constexpr uint8_t GIP_FLAG_INTERNAL = 0x20;
constexpr uint8_t GIP_FLAG_CHUNKED = 0x80;

// Some controllers never announce themselves and just wait to be powered on
constexpr uint32_t ANNOUNCE_TIMEOUT_MS = 500;
constexpr uint32_t STARTUP_INTERVAL_MS = 10;

constexpr uint16_t VENDOR_MICROSOFT = 0x045E;
constexpr uint16_t PRODUCT_ELITE = 0x02E3;
constexpr uint16_t PRODUCT_ELITE_2 = 0x0B00;
constexpr uint16_t PRODUCT_SERIES = 0x0B12;

struct StartupPacket {
    uint8_t length;
    bool powerAOnly;
    uint8_t data[13];
};

// Byte 2 is the sequence number, filled in when sending
constexpr StartupPacket STARTUP_PACKETS[] = {
    { 5, false, { GIP_CMD_POWER, 0x20, 0, 0x01, 0x00 } },
    { 7, false, { GIP_CMD_LED, 0x20, 0, 0x03, 0x00, 0x01, 0x14 } },
    { 6, false, { GIP_CMD_AUTH, 0x20, 0, 0x02, 0x01, 0x00 } },
    // Older PowerA pads only start reporting after a rumble command
    { 13, true, { GIP_CMD_RUMBLE, 0x00, 0, 0x09, 0x00, 0x0F, 0x00, 0x00, 0x1D, 0x1D, 0xFF, 0x00, 0x00 } },
    { 13, true, { GIP_CMD_RUMBLE, 0x00, 0, 0x09, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00 } },
};
constexpr uint8_t STARTUP_PACKET_COUNT = sizeof(STARTUP_PACKETS) / sizeof(STARTUP_PACKETS[0]);

bool needsPowerAStartup(uint16_t vid, uint16_t pid) {
    return vid == 0x24C6 && (pid == 0x541A || pid == 0x542A || pid == 0x543A);
}

// Lengths are stored 7 bits per byte, lowest first
bool readLength(uint8_t const* data, uint16_t len, uint16_t & pos, uint32_t & value) {
    value = 0;
    for (uint8_t shift = 0; shift < 28; shift += 7) {
        if ( pos >= len ) return false;
        const uint8_t byte = data[pos++];
        value |= static_cast<uint32_t>(byte & 0x7F) << shift;
        if ( !(byte & 0x80) ) return true;
    }
    return false;
}

uint16_t readU16(uint8_t const* data) { return data[0] | (data[1] << 8); }
int16_t readS16(uint8_t const* data) { return static_cast<int16_t>(readU16(data)); }

// Triggers are 10 bits
uint8_t readTrigger(uint8_t const* data) {
    const uint16_t value = readU16(data) >> 2;
    return value > 0xFF ? 0xFF : value;
}

} // namespace

void XboxOneHost::start(uint8_t const* desc_report, uint16_t desc_len) {
    // In Xbox One mode the auth listener owns the conversation with every GIP
    // device, so this host only listens
    _passive = DriverManager::getInstance().getInputMode() == INPUT_MODE_XBONE;
    _startTime = getMillis();
    _lastSendTime = _startTime;
    // The xinput driver starts receiving by itself for this controller type
}

uint8_t XboxOneHost::nextSequence() {
    if ( ++_sequence == 0 ) _sequence = 1;
    return _sequence;
}

void XboxOneHost::update() {
    if ( _passive ) return;

    if ( _ackCount > 0 ) {
        if ( tuh_xinput_send_report(_dev_addr, _instance, _acks[0], ACK_LENGTH) ) {
            _ackCount--;
            memmove(_acks[0], _acks[1], _ackCount * ACK_LENGTH);
        }
        return;
    }

    const uint32_t now = getMillis();
    if ( _startupStep < STARTUP_PACKET_COUNT ) {
        const bool ready = _announced || (now - _startTime) > ANNOUNCE_TIMEOUT_MS;
        if ( ready && (now - _lastSendTime) >= STARTUP_INTERVAL_MS && sendNextStartupPacket() ) {
            _lastSendTime = now;
        }
        return;
    }

    const Rumble rumble = requestedRumble();
    if ( rumble != _shownRumble ) {
        const uint8_t out[] = {
            GIP_CMD_RUMBLE, 0x00, nextSequence(), 0x09,
            0x00, 0x0F, 0x00, 0x00,
            static_cast<uint8_t>(rumble.left * 100 / 255), static_cast<uint8_t>(rumble.right * 100 / 255),
            0xFF, 0x00, 0xEB,
        };
        if ( tuh_xinput_send_report(_dev_addr, _instance, out, sizeof(out)) ) _shownRumble = rumble;
    }
}

bool XboxOneHost::sendNextStartupPacket() {
    const StartupPacket & packet = STARTUP_PACKETS[_startupStep];
    if ( packet.powerAOnly && !needsPowerAStartup(_vendor_id, _product_id) ) {
        _startupStep++;
        return false;
    }

    uint8_t out[sizeof(packet.data)];
    memcpy(out, packet.data, sizeof(out));
    out[2] = nextSequence();
    if ( !tuh_xinput_send_report(_dev_addr, _instance, out, packet.length) ) return false;
    _startupStep++;
    return true;
}

void XboxOneHost::process(uint8_t const* report, uint16_t len) {
    if ( len < 4 ) return;

    const uint8_t command = report[0];
    const uint8_t flags = report[1];
    uint16_t pos = 3;
    uint32_t payloadLength = 0;
    uint32_t chunkOffset = 0;
    if ( !readLength(report, len, pos, payloadLength) ) return;
    if ( (flags & GIP_FLAG_CHUNKED) && !readLength(report, len, pos, chunkOffset) ) return;

    if ( flags & GIP_FLAG_ACK_REQUESTED ) queueAck(command, report[2], chunkOffset + payloadLength);
    if ( flags & GIP_FLAG_CHUNKED ) return;

    uint8_t const* payload = report + pos;
    const uint16_t available = len - pos;
    if ( payloadLength > available ) payloadLength = available;

    switch ( command ) {
        case GIP_CMD_ANNOUNCE:
            // Also sent when a wireless controller connects later on
            _announced = true;
            _startupStep = 0;
            _shownRumble = Rumble();
            break;
        case GIP_CMD_GUIDE:
            if ( payloadLength < 1 ) break;
            _guidePressed = payload[0] & 0x03;
            _controller_host_state.buttons &= ~GAMEPAD_MASK_A1;
            setButton(GAMEPAD_MASK_A1, _guidePressed);
            break;
        case GIP_CMD_INPUT:
            decodeInput(payload, payloadLength);
            break;
        default:
            break;
    }
}

void XboxOneHost::decodeInput(uint8_t const* data, uint16_t len) {
    if ( len < 14 ) return;

    _controller_host_state.buttons = 0;
    setButton(GAMEPAD_MASK_A1, _guidePressed);
    setButton(GAMEPAD_MASK_S2, data[0] & 0x04);
    setButton(GAMEPAD_MASK_S1, data[0] & 0x08);
    setButton(GAMEPAD_MASK_B1, data[0] & 0x10);
    setButton(GAMEPAD_MASK_B2, data[0] & 0x20);
    setButton(GAMEPAD_MASK_B3, data[0] & 0x40);
    setButton(GAMEPAD_MASK_B4, data[0] & 0x80);

    setDpad(data[1] & 0x01, data[1] & 0x02, data[1] & 0x04, data[1] & 0x08);
    // The Razer Atrox arcade stick has its bumpers the other way around
    const bool swapBumpers = _vendor_id == 0x1532 && _product_id == 0x0A00;
    setButton(swapBumpers ? GAMEPAD_MASK_R1 : GAMEPAD_MASK_L1, data[1] & 0x10);
    setButton(swapBumpers ? GAMEPAD_MASK_L1 : GAMEPAD_MASK_R1, data[1] & 0x20);
    setButton(GAMEPAD_MASK_L3, data[1] & 0x40);
    setButton(GAMEPAD_MASK_R3, data[1] & 0x80);

    setTriggers(readTrigger(&data[2]), readTrigger(&data[4]));
    setLeftStick(readS16(&data[6]), readS16(&data[8]));
    setRightStick(readS16(&data[10]), readS16(&data[12]));

    // Extra buttons moved around between firmware versions, which can only be
    // told apart by the report length
    if ( _vendor_id == VENDOR_MICROSOFT && (_product_id == PRODUCT_ELITE || _product_id == PRODUCT_ELITE_2) ) {
        uint8_t paddles = 0;
        if ( _product_id == PRODUCT_ELITE ) {
            if ( len == 29 ) paddles = data[28];
        } else if ( len == 34 || len == 47 ) {
            paddles = data[14];
        } else if ( len == 46 ) {
            paddles = data[18];
        }
        setButton(GAMEPAD_MASK_E1, paddles & 0x01);
        setButton(GAMEPAD_MASK_E2, paddles & 0x02);
        setButton(GAMEPAD_MASK_E3, paddles & 0x04);
        setButton(GAMEPAD_MASK_E4, paddles & 0x08);
    } else if ( _vendor_id != VENDOR_MICROSOFT || _product_id == PRODUCT_SERIES ) {
        const uint8_t shareIndex = len < 44 ? 14 : len < 46 ? 18 : len < 60 ? 28 : 42;
        if ( shareIndex < len ) setButton(GAMEPAD_MASK_A2, data[shareIndex] & 0x01);
    }
}

void XboxOneHost::queueAck(uint8_t command, uint8_t sequence, uint32_t received) {
    if ( _passive || _ackCount == ACK_QUEUE_SIZE ) return;
    const uint8_t ack[ACK_LENGTH] = {
        GIP_CMD_ACK, GIP_FLAG_INTERNAL, sequence, 0x09,
        0x00, command, GIP_FLAG_INTERNAL,
        static_cast<uint8_t>(received), static_cast<uint8_t>(received >> 8),
        0x00, 0x00, 0x00, 0x00,
    };
    memcpy(_acks[_ackCount++], ack, ACK_LENGTH);
}
