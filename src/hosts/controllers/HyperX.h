#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(HP_HyperX_Clutch_Gladiate) { "HP HyperX Clutch Gladiate", HostProtocol::XboxOne, { {0x03F0, 0x0495} } };

HOST_CONTROLLER(HyperX_Clutch_03F0_038D) {
    .name = "HyperX Clutch (03F0:038D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x03F0, 0x038D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(HyperX_Clutch_03F0_048D) {
    .name = "HyperX Clutch (03F0:048D)",
    .protocol = HostProtocol::HID,
    .ids = { {0x03F0, 0x048D} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:-a2,rightstick:+a5,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
