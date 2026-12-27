#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Driving_Force_Compatibility_Mode) {
    .name = "Logitech Driving Force Compatibility Mode",
    .protocol = HostProtocol::DrivingForce,
    .ids = { {0x046D, 0xC294} },
};
