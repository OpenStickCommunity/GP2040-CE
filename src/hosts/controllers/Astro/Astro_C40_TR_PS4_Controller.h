#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Astro_C40_TR_PS4_Controller) {
    .name = "Astro C40 TR PS4 Controller",
    .protocol = HostProtocol::PS4,
    .ids = { {0x9886, 0x0025} },
};
