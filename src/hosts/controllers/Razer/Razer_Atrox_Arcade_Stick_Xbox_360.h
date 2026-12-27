#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Atrox_Arcade_Stick_Xbox_360) {
    .name = "Razer Atrox Arcade Stick (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5000} },
};
