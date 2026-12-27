#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_3010) {
    .name = "8BitDo Pro 2 (2DC8:3010)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x3010}, {0x2DC8, 0x6006} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_6003) {
    .name = "8BitDo Pro 2 (2DC8:6003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6003} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,paddle1:b2,paddle2:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Pro_2_2DC8_6103) {
    .name = "8BitDo Pro 2 (2DC8:6103)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2DC8, 0x6103} },
    .mapping =
        "a:b1,b:b0,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(8BitDo_Pro_2_Xbox_360) {
    .name = "8BitDo Pro 2 (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2DC8, 0x2000} },
};
