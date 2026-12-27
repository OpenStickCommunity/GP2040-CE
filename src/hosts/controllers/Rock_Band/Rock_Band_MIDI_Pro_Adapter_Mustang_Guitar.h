#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_MIDI_Pro_Adapter_Mustang_Guitar) {
    .name = "Rock Band MIDI Pro Adapter (Mustang Guitar)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1438} },
};
