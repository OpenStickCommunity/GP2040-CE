#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(LeadJoy_Xeno_Plus) {
    .name = "LeadJoy Xeno Plus",
    .protocol = HostProtocol::HID,
    .ids = { {0x4131, 0x3519} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:+a2,righttrigger:+a5,"
        "back:b6,start:b7,leftstick:b9,rightstick:b10,guide:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a4",
};
