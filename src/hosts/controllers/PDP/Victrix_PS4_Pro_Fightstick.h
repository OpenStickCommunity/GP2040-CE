#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Victrix_PS4_Pro_Fightstick) {
    .name = "Victrix PS4 Pro Fightstick",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0E6F, 0x0203}, {0x0E6F, 0x0207} },
};
