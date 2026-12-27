#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Grip_TAC4) {
    .name = "Hori Grip TAC4",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x00A0} },
};
