#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Revolution_5_Pro_PS4) {
    .name = "Nacon Revolution 5 Pro (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x3285, 0x0D16}, {0x3285, 0x0D17} },
};

HOST_CONTROLLER(Nacon_Revolution_5_Pro_PS5) {
    .name = "Nacon Revolution 5 Pro (PS5)",
    .protocol = HostProtocol::PS5,
    .ids = { {0x3285, 0x0D18}, {0x3285, 0x0D19} },
};
