#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Revolution_Pro_Controller) {
    .name = "Revolution Pro Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D01} },
};
