#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_One_Mini_Controller) {
    .name = "PowerA Xbox One Mini Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x24C6, 0x541A} },
};
