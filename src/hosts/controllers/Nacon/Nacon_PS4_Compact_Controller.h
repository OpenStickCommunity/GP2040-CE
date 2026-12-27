#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_PS4_Compact_Controller) {
    .name = "Nacon PS4 Compact Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0603} },
};
