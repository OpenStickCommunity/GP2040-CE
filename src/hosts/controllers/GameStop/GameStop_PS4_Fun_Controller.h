#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GameStop_PS4_Fun_Controller) {
    .name = "GameStop PS4 Fun Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x11C0, 0x4001} },
};
