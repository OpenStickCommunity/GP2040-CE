#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(SteelSeries_Nimbus_Stratus_XL) {
    .name = "SteelSeries Nimbus/Stratus XL",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1038, 0xB360} },
};
