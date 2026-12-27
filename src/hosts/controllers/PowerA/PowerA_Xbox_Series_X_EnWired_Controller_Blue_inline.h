#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Blue_inline) {
    .name = "PowerA Xbox Series X EnWired Controller Blue inline",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x200A} },
};
