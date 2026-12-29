#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Ipega_Controller) {
    .name = "Ipega Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x05AC, 0x022C} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b8,rightshoulder:b9,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Ipega_PG9023) {
    .name = "Ipega PG9023",
    .protocol = HostProtocol::HID,
    .ids = { {0x1949, 0x0402} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b22,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Ipega_PG9087) {
    .name = "Ipega PG9087",
    .protocol = HostProtocol::HID,
    .ids = { {0x1949, 0x0403} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,+righty:+a5,-righty:-a4",
    .windowsAxes = true,
};
