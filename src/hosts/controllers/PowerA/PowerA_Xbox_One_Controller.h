#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_One_Controller) {
    .name = "PowerA Xbox One Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = {
        {0x20D6, 0x2002},
        {0x20D6, 0x2802},
        {0x24C6, 0x543A},
        {0x24C6, 0x581A},
    },
};
