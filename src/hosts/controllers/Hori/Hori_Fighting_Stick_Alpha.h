#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_PS4) {
    .name = "Hori Fighting Stick Alpha (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x011C} },
};

HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_PS5) {
    .name = "Hori Fighting Stick Alpha (PS5)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x0F0D, 0x0184} },
};

HOST_CONTROLLER(Hori_Fighting_Stick_Alpha_Xbox_360) {
    .name = "Hori Fighting Stick Alpha (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x011E} },
};
