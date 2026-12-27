#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_One_Spectra) {
    .name = "PowerA Xbox One Spectra",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x542A} },
};
