#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Black_Camo_Xbox_Series_Controller) {
    .name = "PDP Black Camo Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02D7} },
};
