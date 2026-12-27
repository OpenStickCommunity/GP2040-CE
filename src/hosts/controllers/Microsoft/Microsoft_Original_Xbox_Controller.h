#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Original_Xbox_Controller) {
    .name = "Microsoft Original Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = {
        {0x045E, 0x0202},
        {0x045E, 0x0285},
        {0x045E, 0x0287},
        {0x045E, 0x0288},
        {0x045E, 0x0289},
    },
};
