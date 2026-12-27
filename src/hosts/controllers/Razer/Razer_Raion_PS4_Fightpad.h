#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Raion_PS4_Fightpad) {
    .name = "Razer Raion PS4 Fightpad",
    .protocol = HostProtocol::PS4,
    .ids = { {0x1532, 0x1100} },
};
