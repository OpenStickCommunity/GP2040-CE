#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Harmonix_Rock_Band_Drumkit) {
    .name = "Harmonix Rock Band Drumkit",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x0003} },
};
