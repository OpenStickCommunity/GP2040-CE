#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Victrix_Gambit_Tournament_Controller) {
    .name = "Victrix Gambit Tournament Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02D6} },
};
