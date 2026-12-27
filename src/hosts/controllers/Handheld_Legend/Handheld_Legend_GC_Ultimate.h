#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Handheld_Legend_GC_Ultimate) {
    .name = "Handheld Legend GC Ultimate",
    .protocol = HostProtocol::SInput,
    .ids = { {0x2E8A, 0x10DF} },
};
