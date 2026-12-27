#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(EasySMX_ESM_9101) {
    .name = "EasySMX ESM-9101",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x2F24, 0x0091} },
};
