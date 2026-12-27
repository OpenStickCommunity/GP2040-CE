#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Atrox_Arcade_Stick_Xbox_One) {
    .name = "Razer Atrox Arcade Stick (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x1532, 0x0A00} },
};
