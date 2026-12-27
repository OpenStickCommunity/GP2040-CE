#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Joystick_Plus) {
    .name = "Qanba Joystick Plus",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F30, 0x1012} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b5,rightshoulder:b4,lefttrigger:b7,righttrigger:b6,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};
