#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Competitor) {
    .name = "Hyperkin Competitor",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2E24, 0x1128} },
};
