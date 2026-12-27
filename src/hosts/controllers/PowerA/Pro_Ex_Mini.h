#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Pro_Ex_Mini) {
    .name = "Pro Ex Mini",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x531A} },
};
