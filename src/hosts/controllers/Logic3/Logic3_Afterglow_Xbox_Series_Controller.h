#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logic3_Afterglow_Xbox_Series_Controller) {
    .name = "Logic3 Afterglow Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02DA} },
};
