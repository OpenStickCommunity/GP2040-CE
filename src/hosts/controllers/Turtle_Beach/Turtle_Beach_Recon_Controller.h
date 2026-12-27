#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Turtle_Beach_Recon_Controller) {
    .name = "Turtle Beach Recon Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x10F5, 0x7009} },
};
