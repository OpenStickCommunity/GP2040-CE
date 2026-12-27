#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_GAMEware_Wired_Controller_Xbox_One) {
    .name = "PDP GAMEware Wired Controller Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02B5} },
};
