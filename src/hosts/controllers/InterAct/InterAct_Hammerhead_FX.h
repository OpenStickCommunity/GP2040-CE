#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_Hammerhead_FX_05FD_262A) {
    .name = "InterAct Hammerhead FX (05FD:262A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x262A} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b2,rightstick:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(InterAct_Hammerhead_FX_05FD_262F) {
    .name = "InterAct Hammerhead FX (05FD:262F)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x262F} },
    .mapping =
        "a:b4,b:b5,x:b1,y:b2,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
