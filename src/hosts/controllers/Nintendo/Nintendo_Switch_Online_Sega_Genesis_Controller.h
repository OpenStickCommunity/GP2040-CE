#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_Switch_Online_Sega_Genesis_Controller) {
    .name = "Nintendo Switch Online Sega Genesis Controller",
    .protocol = HostProtocol::SwitchPro,
    .ids = { {0x057E, 0x201E} },
};
