#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Wolverine_PS5_Controller) {
    .name = "Razer Wolverine PS5 Controller",
    .protocol = HostProtocol::PS5,
    .ids = { {0x1532, 0x100B} },
};
