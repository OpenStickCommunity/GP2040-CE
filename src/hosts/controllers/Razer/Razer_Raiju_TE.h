#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Raiju_TE) {
    .name = "Razer Raiju TE",
    .protocol = HostProtocol::PS4,
    .ids = { {0x1532, 0x1007}, {0x1532, 0x100A} },
};
