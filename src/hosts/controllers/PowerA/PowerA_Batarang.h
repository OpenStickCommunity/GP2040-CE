#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Batarang) {
    .name = "PowerA Batarang",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x15E4, 0x3F10} },
};
