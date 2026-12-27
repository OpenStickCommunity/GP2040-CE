#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zuiki_Evotop_Switch_Wireless) {
    .name = "Zuiki Evotop Switch Wireless",
    .protocol = HostProtocol::HID,
    .ids = { {0x33DD, 0x0018} },
};
