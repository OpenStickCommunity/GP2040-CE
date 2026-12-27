#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(CronusMax_Adapter) {
    .name = "CronusMax Adapter",
    .protocol = HostProtocol::PS4,
    .ids = { {0x054C, 0x05C5} },
};
