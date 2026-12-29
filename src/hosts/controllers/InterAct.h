#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(InterAct_ActionPad) {
    .name = "InterAct ActionPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x3051} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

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

HOST_CONTROLLER(InterAct_GoPad) {
    .name = "InterAct GoPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x3000} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(InterAct_Hammerhead) {
    .name = "InterAct Hammerhead",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x0239} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "start:b10,leftstick:b2,rightstick:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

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

HOST_CONTROLLER(InterAct_ProPad) {
    .name = "InterAct ProPad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05FD, 0x0253} },
    .mapping =
        "a:b3,b:b4,x:b0,y:b1,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
