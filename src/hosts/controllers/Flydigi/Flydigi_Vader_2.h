#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_Vader_2_04B4_2411) {
    .name = "Flydigi Vader 2 (04B4:2411)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x2411} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,misc1:b14,paddle1:b2,paddle2:b5,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Flydigi_Vader_2_04B4_2412) {
    .name = "Flydigi Vader 2 (04B4:2412)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x2412} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,misc1:b2,paddle1:b16,paddle2:b17,paddle3:b14,paddle4:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Flydigi_Vader_2_1915_0040) {
    .name = "Flydigi Vader 2 (1915:0040)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1915, 0x0040} },
    .mapping =
        "a:b14,b:b15,x:b0,y:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,guide:b21,paddle1:b2,paddle2:b5,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
