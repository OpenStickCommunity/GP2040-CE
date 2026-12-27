#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_PAD_A) {
    .name = "Hori PAD A",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5508} },
};
