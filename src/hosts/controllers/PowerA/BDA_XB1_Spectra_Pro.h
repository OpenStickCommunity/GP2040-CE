#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(BDA_XB1_Spectra_Pro) {
    .name = "BDA XB1 Spectra Pro",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x592A} },
};
