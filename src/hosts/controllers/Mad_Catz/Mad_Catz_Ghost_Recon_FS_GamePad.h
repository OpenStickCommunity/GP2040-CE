#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mad_Catz_Ghost_Recon_FS_GamePad) {
    .name = "Mad Catz Ghost Recon FS GamePad",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1BAD, 0xF021} },
};
