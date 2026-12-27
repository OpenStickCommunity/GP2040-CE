#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Fusion_Fight_Pad) {
    .name = "PowerA Fusion Fight Pad",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x791A} },
};
