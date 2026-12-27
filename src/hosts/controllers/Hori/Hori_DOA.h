#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_DOA) {
    .name = "Hori DOA",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x000A} },
};
