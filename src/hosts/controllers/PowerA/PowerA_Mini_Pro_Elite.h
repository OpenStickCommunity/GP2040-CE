#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Mini_Pro_Elite) {
    .name = "PowerA Mini Pro Elite",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x15E4, 0x3F00} },
};
