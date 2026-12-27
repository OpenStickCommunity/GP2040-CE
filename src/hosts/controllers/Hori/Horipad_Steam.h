#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Horipad_Steam_0F0D_0196) {
    .name = "Horipad Steam (0F0D:0196)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0196} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc2:b2,paddle1:b5,paddle2:b15,paddle3:b18,paddle4:b19,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Horipad_Steam_0F0D_01AB) {
    .name = "Horipad Steam (0F0D:01AB)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x01AB} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc2:b2,paddle1:b19,paddle2:b18,paddle3:b15,paddle4:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
