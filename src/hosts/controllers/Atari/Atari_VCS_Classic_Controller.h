#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Atari_VCS_Classic_Controller) {
    .name = "Atari VCS Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x3250, 0x1001} },
    .mapping =
        "a:b0,b:b1,"
        "back:b4,start:b2,guide:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};
