#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Xbox_360_Big_Button_IR) {
    .name = "Microsoft Xbox 360 Big Button IR",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x045E, 0x02A0} },
};
