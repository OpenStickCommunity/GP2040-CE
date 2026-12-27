#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_360_Wireless_Receiver) {
    .name = "Microsoft Xbox 360 Wireless Receiver",
    .protocol = HostProtocol::Xbox360Wireless,
    .ids = { {0x045E, 0x0291}, {0x045E, 0x02A9}, {0x045E, 0x0719} },
};
