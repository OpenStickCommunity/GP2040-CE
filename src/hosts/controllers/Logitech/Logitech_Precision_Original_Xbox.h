#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Precision_Original_Xbox) {
    .name = "Logitech Precision (Original Xbox)",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x046D, 0xCA84} },
};
