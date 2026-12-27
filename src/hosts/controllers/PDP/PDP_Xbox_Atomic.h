#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_Atomic) {
    .name = "PDP Xbox Atomic",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0E6F, 0x02F1} },
};
