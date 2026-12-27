#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS3_Midi_Pro_Adapter_Keyboard_Mode) {
    .name = "PS3 Midi Pro Adapter - Keyboard Mode",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BA, 0x2338} },
};
