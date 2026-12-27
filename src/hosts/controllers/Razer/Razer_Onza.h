#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Onza) {
    .name = "Razer Onza",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xFD01} },
};
