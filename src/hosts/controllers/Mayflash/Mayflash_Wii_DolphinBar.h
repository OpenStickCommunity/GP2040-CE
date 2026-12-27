#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Mayflash_Wii_DolphinBar) {
    .name = "Mayflash Wii DolphinBar",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x1803} },
    .mapping =
        "a:b8,b:b12,x:b0,y:b4,leftshoulder:b16,rightshoulder:b20,lefttrigger:b24,righttrigger:b28,"
        "back:b32,start:b36,guide:b44,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a4,rightx:a8,righty:a12",
};
