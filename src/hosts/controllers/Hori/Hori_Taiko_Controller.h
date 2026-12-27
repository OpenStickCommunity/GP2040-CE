#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Taiko_Controller) {
    .name = "Hori Taiko Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x00C9} },
};
