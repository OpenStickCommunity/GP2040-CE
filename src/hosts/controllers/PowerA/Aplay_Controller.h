#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Aplay_Controller) {
    .name = "Aplay Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0xFAFA}, {0x24C6, 0xFAFB} },
};
