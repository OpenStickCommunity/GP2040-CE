#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Huntsman_V3_Pro) {
    .name = "Razer Huntsman V3 Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1532, 0x02A6} },
};
