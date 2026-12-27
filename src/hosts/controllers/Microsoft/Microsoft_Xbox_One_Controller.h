#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_One_Controller) {
    .name = "Microsoft Xbox One Controller",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x045E, 0x02D1}, {0x045E, 0x02DD}, {0x045E, 0x02EA} },
};
