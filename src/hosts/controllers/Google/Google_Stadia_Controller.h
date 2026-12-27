#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Google_Stadia_Controller) {
    .name = "Google Stadia Controller",
    .protocol = HostProtocol::Stadia,
    .ids = { {0x18D1, 0x9400} },
};
