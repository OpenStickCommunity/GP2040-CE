#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_T_Flight_Hotas_4) {
    .name = "Thrustmaster T-Flight Hotas 4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x044F, 0xB67B} },
};
