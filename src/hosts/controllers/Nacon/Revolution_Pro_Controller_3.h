#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Revolution_Pro_Controller_3) {
    .name = "Revolution Pro Controller 3",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D13} },
};
