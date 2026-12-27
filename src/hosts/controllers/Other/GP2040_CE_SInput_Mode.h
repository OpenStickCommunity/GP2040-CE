#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(GP2040_CE_SInput_Mode) {
    .name = "GP2040-CE SInput Mode",
    .protocol = HostProtocol::SInput,
    .ids = { {0x2E8A, 0x10C6} },
};
