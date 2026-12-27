#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zuiki_Controller) {
    .name = "Zuiki Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x33DD, 0x0002} },
};
