#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Saitek_P3200_Rumble_Pad_PC_Xbox_360) {
    .name = "Saitek P3200 Rumble Pad - PC/Xbox 360",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0xCB03} },
};
