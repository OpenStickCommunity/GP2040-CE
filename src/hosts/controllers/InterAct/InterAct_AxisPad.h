#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_AxisPad_05EF_0003) {
    .name = "InterAct AxisPad (05EF:0003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05EF, 0x0003} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(InterAct_AxisPad_05FD_3002) {
    .name = "InterAct AxisPad (05FD:3002)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x3002} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
