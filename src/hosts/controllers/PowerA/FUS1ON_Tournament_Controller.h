#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(FUS1ON_Tournament_Controller) {
    .name = "FUS1ON Tournament Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5397} },
};
