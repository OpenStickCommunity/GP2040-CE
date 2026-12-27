#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Retro_Fighters_Xbox_S4_Pro) {
    .name = "Retro Fighters Xbox S4 Pro",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x3964, 0x1082} },
};
