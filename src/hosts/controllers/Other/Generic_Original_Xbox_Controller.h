#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_Original_Xbox_Controller) {
    .name = "Generic Original Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = { {0x062A, 0x0020} },
};
