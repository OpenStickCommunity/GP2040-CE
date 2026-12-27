#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_G29) {
    .name = "Logitech G29",
    .protocol = HostProtocol::PS4,
    .ids = { {0x046D, 0xC260} },
};
