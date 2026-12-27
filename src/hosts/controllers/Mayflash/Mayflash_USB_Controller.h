#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_USB_Controller) {
    .name = "Mayflash USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x006E} },
    .mapping =
        "a:b1,b:b4,x:b0,y:b3,leftshoulder:b8,rightshoulder:b9,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};
