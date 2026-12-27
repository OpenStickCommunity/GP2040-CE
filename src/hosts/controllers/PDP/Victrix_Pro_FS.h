#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Victrix_Pro_FS_PS4) {
    .name = "Victrix Pro FS (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0E6F, 0x020A} },
};

HOST_CONTROLLER(Victrix_Pro_FS_PS5) {
    .name = "Victrix Pro FS (PS5)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x0E6F, 0x0209} },
};
