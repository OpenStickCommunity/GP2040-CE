#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(8BitDo_Zero) {
    .name = "8BitDo Zero",
    .protocol = HostProtocol::HID,
    .ids = { {0x05A0, 0x3232} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b10,start:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
