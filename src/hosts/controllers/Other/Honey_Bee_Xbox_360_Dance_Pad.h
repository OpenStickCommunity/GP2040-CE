#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Honey_Bee_Xbox_360_Dance_Pad) {
    .name = "Honey Bee Xbox 360 Dance Pad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x12AB, 0x0004} },
};
