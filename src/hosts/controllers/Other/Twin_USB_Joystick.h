#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Twin_USB_Joystick) {
    .name = "Twin USB Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x0810, 0x0001} },
    .mapping =
        "a:b4,b:b2,x:b6,y:b0,leftshoulder:b12,rightshoulder:b14,lefttrigger:b8,righttrigger:b10,"
        "back:b16,start:b18,leftstick:b20,rightstick:b22,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a2,rightx:a6,righty:a4",
};
