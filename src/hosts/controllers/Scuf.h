#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Scuf_Envision) {
    .name = "Scuf Envision",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E95, 0x434B}, {0x2E95, 0x434D}, {0x2E95, 0x434E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,guide:b10,misc1:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Scuf_Envision_Pro_V2) {
    .name = "Scuf Envision Pro V2",
    .protocol = HostProtocol::HID,
    .ids = { {0x1B1C, 0x3A05}, {0x1B1C, 0x3A08} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b6,start:b7,leftstick:b8,rightstick:b9,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
};

HOST_CONTROLLER(Scuf_PS4_Controller) {
    .name = "Scuf PS4 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E95, 0x7725} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a3,righttrigger:a4,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,touchpad:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
