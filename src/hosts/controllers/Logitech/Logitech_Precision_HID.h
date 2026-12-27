#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Precision_HID) {
    .name = "Logitech Precision (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC21A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
