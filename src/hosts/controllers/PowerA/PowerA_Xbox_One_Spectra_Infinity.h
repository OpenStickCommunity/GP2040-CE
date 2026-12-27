#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_One_Spectra_Infinity) {
    .name = "PowerA Xbox One Spectra Infinity",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x4002} },
};
