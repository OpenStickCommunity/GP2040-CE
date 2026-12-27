#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Drone_HID) {
    .name = "Qanba Drone (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2C22, 0x2003} },
};

HOST_CONTROLLER(Qanba_Drone_PS4) {
    .name = "Qanba Drone (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2000} },
};
