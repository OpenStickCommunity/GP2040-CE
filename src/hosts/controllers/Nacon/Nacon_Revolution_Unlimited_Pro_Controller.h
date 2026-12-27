#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Revolution_Unlimited_Pro_Controller) {
    .name = "Nacon Revolution Unlimited Pro Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D08} },
};
