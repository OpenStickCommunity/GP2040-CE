#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Atari_CX_Controller) {
    .name = "Atari CX Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6A, 0x4011} },
    .mapping =
        "a:b0,"
        "leftx:a0,lefty:a1",
};
