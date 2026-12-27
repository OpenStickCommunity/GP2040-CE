#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3011) {
    .name = "8BitDo Ultimate (2DC8:3011)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3011} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b26,paddle1:b24,paddle2:b25,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3012) {
    .name = "8BitDo Ultimate (2DC8:3012)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3012} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_3013) {
    .name = "8BitDo Ultimate (2DC8:3013)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3013} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b26,paddle1:b23,paddle2:b19,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_2DC8_6007) {
    .name = "8BitDo Ultimate (2DC8:6007)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6007} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Ultimate_Xbox_360) {
    .name = "8BitDo Ultimate (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2DC8, 0x3106} },
};
