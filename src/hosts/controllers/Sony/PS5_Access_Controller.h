#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PS5_Access_Controller) {
    .name = "PS5 Access Controller",
    .protocol = HostProtocol::PS5,
    .ids = { {0x054C, 0x0E5F} },
};
