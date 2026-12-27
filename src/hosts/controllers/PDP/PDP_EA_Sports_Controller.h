#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_EA_Sports_Controller) {
    .name = "PDP EA Sports Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x0131} },
};
