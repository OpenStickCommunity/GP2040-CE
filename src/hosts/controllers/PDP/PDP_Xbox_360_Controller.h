#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Xbox_360_Controller) {
    .name = "PDP Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0E6F, 0x0159},
        {0x0E6F, 0x0315},
        {0x0E6F, 0x0501},
        {0x0E6F, 0x1414},
    },
};
