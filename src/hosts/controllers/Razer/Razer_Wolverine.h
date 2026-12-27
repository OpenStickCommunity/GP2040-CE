#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Wolverine) {
    .name = "Razer Wolverine",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x1532, 0x0A14} },
};
