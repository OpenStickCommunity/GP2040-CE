#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Valve_Steam_Controller_2015) {
    .name = "Valve Steam Controller 2015",
    .protocol = HostProtocol::SteamController,
    .ids = { {0x28DE, 0x1102}, {0x28DE, 0x1142} },
};
