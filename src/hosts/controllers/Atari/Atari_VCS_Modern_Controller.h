#pragma once
#include "hosts/HostController.h"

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
