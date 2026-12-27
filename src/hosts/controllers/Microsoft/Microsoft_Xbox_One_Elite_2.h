#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_One_Elite_2) {
    .name = "Microsoft Xbox One Elite 2",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x045E, 0x0B00} },
};
