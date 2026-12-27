#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(CRKD_Guitar) {
    .name = "CRKD Guitar",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0351, 0x1000},
        {0x0351, 0x2000},
        {0x3651, 0x1000},
        {0x3651, 0x6000},
    },
};
