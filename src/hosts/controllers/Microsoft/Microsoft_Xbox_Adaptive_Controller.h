#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_Adaptive_Controller) {
    .name = "Microsoft Xbox Adaptive Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x045E, 0x0B0A} },
};
