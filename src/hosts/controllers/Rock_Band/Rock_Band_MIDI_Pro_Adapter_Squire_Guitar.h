#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_MIDI_Pro_Adapter_Squire_Guitar) {
    .name = "Rock Band MIDI Pro Adapter (Squire Guitar)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1538} },
};
