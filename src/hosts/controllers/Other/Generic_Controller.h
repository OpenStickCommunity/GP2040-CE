#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Controller) {
    .name = "Generic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x1345, 0x6005} },
};
