#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Amazon_Luna_Controller_0171_0419) {
    .name = "Amazon Luna Controller (0171:0419)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0171, 0x0419} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b11,start:b6,leftstick:b7,rightstick:b8,guide:b10,misc1:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Amazon_Luna_Controller_1949_0419) {
    .name = "Amazon Luna Controller (1949:0419)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1949, 0x0419} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b10,rightstick:b11,guide:b8,misc1:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Amazon_Luna_Controller_Xbox_360) {
    .name = "Amazon Luna Controller (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x1949, 0x041A} },
};
