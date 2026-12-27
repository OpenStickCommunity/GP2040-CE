#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_MIDI_Pro_Adapter_Keyboard) {
    .name = "Rock Band MIDI Pro Adapter (Keyboard)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1338} },
};
