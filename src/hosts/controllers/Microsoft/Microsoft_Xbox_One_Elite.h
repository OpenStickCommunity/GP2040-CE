#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_One_Elite) {
    .name = "Microsoft Xbox One Elite",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x045E, 0x02E3} },
};
