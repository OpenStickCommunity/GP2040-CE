#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Kitsune) {
    .name = "Razer Kitsune",
    .protocol = HostProtocol::PS5,
    .ids = { {0x1532, 0x1012} },
};
