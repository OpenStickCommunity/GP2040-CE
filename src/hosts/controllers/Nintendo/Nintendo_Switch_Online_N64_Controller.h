#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_Switch_Online_N64_Controller) {
    .name = "Nintendo Switch Online N64 Controller",
    .protocol = HostProtocol::SwitchPro,
    .ids = { {0x057E, 0x2019} },
};
