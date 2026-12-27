#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Onza_TE) {
    .name = "Razer Onza TE",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1689, 0xFD00}, {0x1BAD, 0xFD00} },
};
