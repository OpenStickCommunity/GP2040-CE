#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Google_ADT_1_Gamepad) {
    .name = "Google ADT-1 Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x18D1, 0x2C40} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a4,righttrigger:a3,"
        "leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Google_Stadia_Controller) { "Google Stadia Controller", HostProtocol::Stadia, { {0x18D1, 0x9400} } };
