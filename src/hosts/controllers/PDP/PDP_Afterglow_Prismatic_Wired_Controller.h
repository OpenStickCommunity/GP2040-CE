#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_Prismatic_Wired_Controller) {
    .name = "PDP Afterglow Prismatic Wired Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02B3} },
};
