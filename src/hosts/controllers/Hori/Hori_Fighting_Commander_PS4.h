#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Commander_PS4) {
    .name = "Hori Fighting Commander PS4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x0084} },
};
