#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Atari_CX_Controller) {
    .name = "Atari CX Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6A, 0x4011} },
    .mapping =
        "a:b0,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Atari_VCS_Classic_Controller) {
    .name = "Atari VCS Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x3250, 0x1001} },
    .mapping =
        "a:b0,b:b1,"
        "back:b4,start:b2,guide:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Atari_VCS_Modern_Controller) {
    .name = "Atari VCS Modern Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x3250, 0x1002} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b8,leftstick:b6,rightstick:b7,guide:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
