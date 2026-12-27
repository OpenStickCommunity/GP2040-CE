#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Wii_RB3_Midi_Pro_Adapter_Mustang_Guitar_Mode) {
    .name = "Wii RB3 Midi Pro Adapter - Mustang Guitar Mode",
    .protocol = HostProtocol::HID,
    .ids = { {0x1BAD, 0x3438} },
};
