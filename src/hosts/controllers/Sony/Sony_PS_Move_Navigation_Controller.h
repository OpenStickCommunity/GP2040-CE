#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_PS_Move_Navigation_Controller) {
    .name = "Sony PS Move Navigation Controller",
    .protocol = HostProtocol::PS3,
    .ids = { {0x054C, 0x042F} },
};
