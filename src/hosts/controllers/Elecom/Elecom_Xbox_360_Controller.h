#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_Xbox_360_Controller) {
    .name = "Elecom Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x056E, 0x2012} },
};
