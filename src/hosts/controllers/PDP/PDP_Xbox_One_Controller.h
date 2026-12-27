#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_One_Controller) {
    .name = "PDP Xbox One Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x013A}, {0x0E6F, 0x02A8}, {0x0E6F, 0x02B2} },
};
