#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Xbox_Controller) {
    .name = "Logitech Xbox Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x046D, 0x1007} },
};
