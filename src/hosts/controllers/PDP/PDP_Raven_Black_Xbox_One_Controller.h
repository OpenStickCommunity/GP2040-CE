#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Raven_Black_Xbox_One_Controller) {
    .name = "PDP Raven Black Xbox One Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02A7} },
};
