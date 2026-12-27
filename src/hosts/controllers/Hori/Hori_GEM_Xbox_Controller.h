#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_GEM_Xbox_Controller) {
    .name = "Hori GEM Xbox Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x550D} },
};
