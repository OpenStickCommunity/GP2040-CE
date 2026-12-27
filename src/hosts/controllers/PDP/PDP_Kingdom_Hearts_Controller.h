#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Kingdom_Hearts_Controller) {
    .name = "PDP Kingdom Hearts Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02C8} },
};
