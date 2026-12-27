#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Wolverine_V2_Pro_Wireless) {
    .name = "Razer Wolverine V2 Pro (Wireless)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x1532, 0x100C} },
};
