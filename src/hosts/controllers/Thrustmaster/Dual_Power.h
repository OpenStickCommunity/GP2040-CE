#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Dual_Power) {
    .name = "Dual Power",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x044F, 0x0F07} },
};
