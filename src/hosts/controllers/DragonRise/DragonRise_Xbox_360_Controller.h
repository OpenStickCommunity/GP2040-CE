#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(DragonRise_Xbox_360_Controller) {
    .name = "DragonRise Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0079, 0x1832},
        {0x0079, 0x1874},
        {0x0079, 0x187C},
        {0x0079, 0x187F},
        {0x0079, 0x1883},
        {0x0079, 0x188E},
        {0x0079, 0x189C},
        {0x0079, 0x18D3},
    },
};
