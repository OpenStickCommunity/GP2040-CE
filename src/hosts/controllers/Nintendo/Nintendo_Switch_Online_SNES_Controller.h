#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_Switch_Online_SNES_Controller) {
    .name = "Nintendo Switch Online SNES Controller",
    .protocol = HostProtocol::SwitchPro,
    .ids = { {0x057E, 0x2017} },
};
