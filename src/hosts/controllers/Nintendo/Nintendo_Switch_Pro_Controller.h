#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_Switch_Pro_Controller) {
    .name = "Nintendo Switch Pro Controller",
    .protocol = HostProtocol::SwitchPro,
    .ids = { {0x057E, 0x2009} },
};
