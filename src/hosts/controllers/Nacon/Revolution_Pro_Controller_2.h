#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Revolution_Pro_Controller_2) {
    .name = "Revolution Pro Controller 2",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D02} },
};
