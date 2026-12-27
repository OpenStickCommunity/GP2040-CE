#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_Wired_Controller_for_Xbox) {
    .name = "8BitDo Ultimate Wired Controller for Xbox",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2DC8, 0x2002} },
};
