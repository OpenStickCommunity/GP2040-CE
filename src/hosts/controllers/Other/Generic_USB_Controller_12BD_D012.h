#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Generic_USB_Controller_12BD_D012) {
    .name = "Generic USB Controller (12BD:D012)",
    .protocol = HostProtocol::HID,
    .ids = { {0x12BD, 0xD012} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
