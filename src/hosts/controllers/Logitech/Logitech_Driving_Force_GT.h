#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Driving_Force_GT) {
    .name = "Logitech Driving Force GT",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC29A} },
};
