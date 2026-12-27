/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _XBOXONEHOST_H_
#define _XBOXONEHOST_H_

#include "hosts/ControllerHost.h"

class XboxOneHost : public ControllerHost {
public:
    virtual void process(uint8_t const* report, uint16_t len);
    virtual void update();
protected:
    virtual void start(uint8_t const* desc_report, uint16_t desc_len);
private:
    static constexpr uint8_t ACK_QUEUE_SIZE = 4;
    static constexpr uint8_t ACK_LENGTH = 13;

    void decodeInput(uint8_t const* data, uint16_t len);
    void queueAck(uint8_t command, uint8_t sequence, uint32_t received);
    bool sendNextStartupPacket();
    uint8_t nextSequence();

    uint8_t _acks[ACK_QUEUE_SIZE][ACK_LENGTH];
    uint8_t _ackCount = 0;

    uint32_t _startTime = 0;
    uint32_t _lastSendTime = 0;
    uint8_t _startupStep = 0;
    uint8_t _sequence = 0;
    bool _passive = false;
    bool _announced = false;
    bool _guidePressed = false;
    Rumble _shownRumble;
};

#endif // _XBOXONEHOST_H_
