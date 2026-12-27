#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Asymmetric_Controller_146B_0D06) {
    .name = "Nacon Asymmetric Controller (146B:0D06)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D06} },
};

HOST_CONTROLLER(Nacon_Asymmetric_Controller_146B_1103) {
    .name = "Nacon Asymmetric Controller (146B:1103)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x1103} },
};

HOST_CONTROLLER(Nacon_Asymmetric_Controller_Xbox_360) {
    .name = "Nacon Asymmetric Controller (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0609} },
};
