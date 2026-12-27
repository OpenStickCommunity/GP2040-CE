#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_Xbox_Controller_Xbox_One) {
    .name = "Afterglow Xbox Controller (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0139} },
};
