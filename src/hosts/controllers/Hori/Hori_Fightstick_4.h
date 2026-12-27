#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fightstick_4) {
    .name = "Hori Fightstick 4",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0F0D, 0x00C0} },
};
