#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Raiju) {
    .name = "Razer Raiju",
    .protocol = HostProtocol::PS4,
    .ids = { {0x1532, 0x1000} },
};
