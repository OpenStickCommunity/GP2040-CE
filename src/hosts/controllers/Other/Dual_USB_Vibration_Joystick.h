#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Dual_USB_Vibration_Joystick) {
    .name = "Dual USB Vibration Joystick",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xE002} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};
