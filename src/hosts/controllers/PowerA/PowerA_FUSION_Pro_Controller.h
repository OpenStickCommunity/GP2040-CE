#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_FUSION_Pro_Controller) {
    .name = "PowerA FUSION Pro Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x551A}, {0x24C6, 0x591A} },
};
