#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_MicroCon_GamePad_Pro) {
    .name = "Mad Catz MicroCon GamePad Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF036} },
};
