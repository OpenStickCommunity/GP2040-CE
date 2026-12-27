#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Wolverine_V2_Xbox_Controller) {
    .name = "Razer Wolverine V2 Xbox Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1532, 0x0A29} },
};
