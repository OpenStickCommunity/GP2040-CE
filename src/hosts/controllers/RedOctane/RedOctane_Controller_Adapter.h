#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(RedOctane_Controller_Adapter) {
    .name = "RedOctane Controller Adapter",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1430, 0x02A0} },
};
