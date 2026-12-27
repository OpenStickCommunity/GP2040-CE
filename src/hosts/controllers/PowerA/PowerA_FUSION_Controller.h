#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_FUSION_Controller) {
    .name = "PowerA FUSION Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x561A} },
};
