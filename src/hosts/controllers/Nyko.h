#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nyko_Airflo_EX) {
    .name = "Nyko Airflo EX",
    .protocol = HostProtocol::HID,
    .ids = { {0x124B, 0x4D01} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b11,rightstick:b12,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Nyko_Airflo_PS3_Controller) {
    .name = "Nyko Airflo PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0x571D} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Nyko_Airflo_Xbox_Controller) { "Nyko Airflo Xbox Controller", HostProtocol::XboxOriginal, { {0x0C12, 0x8802} } };

HOST_CONTROLLER(Nyko_Playpad) {
    .name = "Nyko Playpad",
    .protocol = HostProtocol::HID,
    .ids = { {0x1D79, 0x0009} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
