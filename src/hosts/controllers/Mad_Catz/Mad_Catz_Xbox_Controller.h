#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Xbox_Controller) {
    .name = "Mad Catz Xbox Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0738, 0x4586} },
};
