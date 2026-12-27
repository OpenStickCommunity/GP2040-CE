#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Wildcat) {
    .name = "Razer Wildcat",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x1532, 0x0A03} },
};
