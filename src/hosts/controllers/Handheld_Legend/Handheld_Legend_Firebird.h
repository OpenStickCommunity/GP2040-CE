#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Handheld_Legend_Firebird) {
    .name = "Handheld Legend Firebird",
    .protocol = HostProtocol::SInput,
    .ids = { {0x2E8A, 0x10E0} },
};
