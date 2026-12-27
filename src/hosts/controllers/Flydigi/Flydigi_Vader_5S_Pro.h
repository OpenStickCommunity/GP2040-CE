#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_Vader_5S_Pro) {
    .name = "Flydigi Vader 5S Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x37D7, 0x2816} },
    .mapping =
        "a:b11,b:b10,x:b9,y:b8,leftshoulder:b7,rightshoulder:b6,lefttrigger:b5,righttrigger:b4,"
        "back:b3,start:b2,leftstick:b1,rightstick:b0,misc1:b15,misc2:b21,misc3:b20,paddle1:b19,paddle2:b18,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
