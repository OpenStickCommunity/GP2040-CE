#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Handheld_Legend_ProGCC) {
    .name = "Handheld Legend ProGCC",
    .protocol = HostProtocol::SInput,
    .ids = { {0x2E8A, 0x10DD} },
};
