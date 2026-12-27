#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Taiko_Controller_DX_PS5) {
    .name = "Hori Taiko Controller DX (PS5)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x0F0D, 0x01B0} },
};

HOST_CONTROLLER(Hori_Taiko_Controller_DX_Xbox_360) {
    .name = "Hori Taiko Controller DX (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x01B1} },
};
