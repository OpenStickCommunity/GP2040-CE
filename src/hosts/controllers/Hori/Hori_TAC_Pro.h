#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_TAC_Pro) {
    .name = "Hori TAC Pro",
    .protocol = HostProtocol::PS4,
    .ids = { {0x0F0D, 0x009C} },
};
