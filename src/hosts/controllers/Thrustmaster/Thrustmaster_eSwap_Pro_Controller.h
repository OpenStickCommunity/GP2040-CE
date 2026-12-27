#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_eSwap_Pro_Controller) {
    .name = "Thrustmaster eSwap Pro Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x044F, 0xD00E} },
};
