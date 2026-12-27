#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Raiju_UE) {
    .name = "Razer Raiju UE",
    .protocol = HostProtocol::PS4,
    .ids = { {0x1532, 0x1004}, {0x1532, 0x1009} },
};
