#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Rock_Band_Keyboard_Mustang) {
    .name = "Rock Band Keyboard (Mustang)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0x1330} },
};
