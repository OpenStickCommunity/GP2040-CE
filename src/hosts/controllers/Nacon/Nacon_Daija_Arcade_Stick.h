#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nacon_Daija_Arcade_Stick_PS4) {
    .name = "Nacon Daija Arcade Stick (PS4)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x146B, 0x0D09} },
};

HOST_CONTROLLER(Nacon_Daija_Arcade_Stick_Xbox_360) {
    .name = "Nacon Daija Arcade Stick (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x146B, 0x0604} },
};
