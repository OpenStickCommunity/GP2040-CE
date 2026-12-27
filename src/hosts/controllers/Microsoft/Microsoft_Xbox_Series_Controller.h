#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_Series_Controller) {
    .name = "Microsoft Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x045E, 0x0B12} },
};
