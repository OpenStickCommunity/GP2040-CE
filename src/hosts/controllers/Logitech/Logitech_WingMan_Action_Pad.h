#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_WingMan_Action_Pad) {
    .name = "Logitech WingMan Action Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC20B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5~,righttrigger:a2~,"
        "back:b2,start:b8,leftstick:b8,rightstick:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
