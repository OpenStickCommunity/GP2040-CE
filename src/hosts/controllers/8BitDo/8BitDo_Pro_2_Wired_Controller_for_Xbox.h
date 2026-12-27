#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Pro_2_Wired_Controller_for_Xbox) {
    .name = "8BitDo Pro 2 Wired Controller for Xbox",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2DC8, 0x201E} },
};
