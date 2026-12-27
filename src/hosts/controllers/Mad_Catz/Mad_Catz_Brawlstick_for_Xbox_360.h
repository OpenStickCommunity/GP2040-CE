#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Brawlstick_for_Xbox_360) {
    .name = "Mad Catz Brawlstick for Xbox 360",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF019} },
};
