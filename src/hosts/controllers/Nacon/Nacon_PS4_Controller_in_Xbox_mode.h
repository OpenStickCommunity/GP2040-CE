#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_PS4_Controller_in_Xbox_mode) {
    .name = "Nacon PS4 Controller in Xbox mode",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0605} },
};
