#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Bigben_Xbox_360) {
    .name = "Bigben (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F30, 0x0202} },
};
