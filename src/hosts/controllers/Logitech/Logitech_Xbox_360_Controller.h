#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Xbox_360_Controller) {
    .name = "Logitech Xbox 360 Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x046D, 0x1000} },
};
