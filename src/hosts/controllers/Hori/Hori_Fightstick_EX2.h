#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fightstick_EX2) {
    .name = "Hori Fightstick EX2",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x000D} },
};
