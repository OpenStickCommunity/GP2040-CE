#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Fighting_Commander_Octa_PS4) {
    .name = "Hori Fighting Commander Octa (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x0162} },
};

HOST_CONTROLLER(Hori_Fighting_Commander_Octa_PS5) {
    .name = "Hori Fighting Commander Octa (PS5)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x0F0D, 0x0163} },
};

HOST_CONTROLLER(Hori_Fighting_Commander_Octa_Xbox_360) {
    .name = "Hori Fighting Commander Octa (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x0164} },
};

HOST_CONTROLLER(Hori_Fighting_Commander_Octa_Xbox_One) {
    .name = "Hori Fighting Commander Octa (Xbox One)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0F0D, 0x0150} },
};
