#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_AX_1) {
    .name = "PDP Afterglow AX.1",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0xF900} },
};
