#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Super_Joy_Box_5_Pro) {
    .name = "Super Joy Box 5 Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x6666, 0x8804} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
