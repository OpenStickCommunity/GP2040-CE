#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_GP_XID) {
    .name = "Thrustmaster GP XID",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x044F, 0xB326} },
};
