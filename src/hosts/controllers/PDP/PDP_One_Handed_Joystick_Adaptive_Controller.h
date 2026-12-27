#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_One_Handed_Joystick_Adaptive_Controller) {
    .name = "PDP One-Handed Joystick Adaptive Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02B6} },
};
