#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Magic_S_Pro) {
    .name = "Mayflash Magic S Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2F24, 0x00F7} },
};
