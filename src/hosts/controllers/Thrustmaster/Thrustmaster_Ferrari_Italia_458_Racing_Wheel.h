#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_Ferrari_Italia_458_Racing_Wheel) {
    .name = "Thrustmaster Ferrari Italia 458 Racing Wheel",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x24C6, 0x5B00} },
};
