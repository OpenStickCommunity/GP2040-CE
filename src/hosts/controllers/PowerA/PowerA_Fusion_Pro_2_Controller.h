#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Fusion_Pro_2_Controller) {
    .name = "PowerA Fusion Pro 2 Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x4001} },
};
