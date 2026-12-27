#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_JC_U3613M) {
    .name = "Elecom JC-U3613M",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x056E, 0x2004} },
};
