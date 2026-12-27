#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Wii_U_Pro_Adapter) {
    .name = "Mayflash Wii U Pro Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1800} },
    .mapping =
        "a:b4,b:b8,x:b0,y:b12,leftshoulder:b16,rightshoulder:b20,lefttrigger:b24,righttrigger:b28,"
        "back:b32,start:b36,leftstick:b40,rightstick:b44,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a8,righty:a12",
};
