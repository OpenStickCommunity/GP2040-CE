#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Game_Pad_4) {
    .name = "Game:Pad 4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0C12, 0x0E15} },
};
