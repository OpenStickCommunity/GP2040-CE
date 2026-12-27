#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Valve_Steam_Controller_2026) {
    .name = "Valve Steam Controller 2026",
    .protocol = HostProtocol::SteamController2,
    .ids = { {0x28DE, 0x1302}, {0x28DE, 0x1304}, {0x28DE, 0x1305} },
};
