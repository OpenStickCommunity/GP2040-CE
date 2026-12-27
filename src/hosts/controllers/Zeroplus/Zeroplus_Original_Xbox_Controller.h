#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zeroplus_Original_Xbox_Controller) {
    .name = "Zeroplus Original Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x0C12, 0x880A}, {0x0C12, 0x8810} },
};
