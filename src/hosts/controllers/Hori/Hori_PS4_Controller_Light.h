#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_PS4_Controller_Light) {
    .name = "Hori PS4 Controller Light",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x0123} },
};
