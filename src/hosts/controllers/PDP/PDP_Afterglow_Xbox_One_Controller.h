#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_Xbox_One_Controller) {
    .name = "PDP Afterglow Xbox One Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02B8} },
};
