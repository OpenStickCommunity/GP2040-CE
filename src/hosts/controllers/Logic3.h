#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logic3_Afterglow_Xbox_Series_Controller) { "Logic3 Afterglow Xbox Series Controller", HostProtocol::XboxOne, { {0x0E6F, 0x02DA} } };
HOST_CONTROLLER(Logic3_Gamepad) { "Logic3 Gamepad", HostProtocol::Xbox360, { {0x0E6F, 0xF501} } };

HOST_CONTROLLER(Logic3_HID) {
    .name = "Logic3 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x0013} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Logic3_Xbox_360) { "Logic3 (Xbox 360)", HostProtocol::Xbox360, { {0x0E6F, 0x0301}, {0x0E6F, 0x0401} } };
