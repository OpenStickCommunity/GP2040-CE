#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_Series_Controller) {
    .name = "PowerA Xbox Series Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = {
        {0x20D6, 0x2005},
        {0x20D6, 0x200B},
        {0x20D6, 0x200F},
        {0x20D6, 0x2065},
    },
};
