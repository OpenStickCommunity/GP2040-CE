#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_MOGA_XP_Ultra_Controller_Xbox_Series_X_style) {
    .name = "PowerA MOGA XP-Ultra Controller (Xbox Series X style)",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x890B} },
};
