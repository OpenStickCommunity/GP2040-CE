#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Mini_Wired_Gamepad) {
    .name = "Hori Mini Wired Gamepad",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x00EE} },
};
