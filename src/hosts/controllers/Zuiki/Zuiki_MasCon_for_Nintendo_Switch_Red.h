#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zuiki_MasCon_for_Nintendo_Switch_Red) {
    .name = "Zuiki MasCon for Nintendo Switch Red",
    .protocol = HostProtocol::HID,
    .ids = { {0x33DD, 0x0003} },
};
