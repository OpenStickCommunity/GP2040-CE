#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Xbox_360_Controller) {
    .name = "Mad Catz Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0738, 0x4426},
        {0x0738, 0x4520},
        {0x0738, 0x4716},
        {0x0738, 0x4726},
        {0x1BAD, 0x028E},
        {0x1BAD, 0xF016},
    },
};
