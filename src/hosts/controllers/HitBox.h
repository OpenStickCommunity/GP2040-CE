#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Cthulhu_14D8_CD07) {
    .name = "Cthulhu (14D8:CD07)",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0xCD07} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Cthulhu_14D8_CFCE) {
    .name = "Cthulhu (14D8:CFCE)",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0xCFCE} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
};

HOST_CONTROLLER(Cthulhu_14D8_FACE) {
    .name = "Cthulhu (14D8:FACE)",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0xFACE} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(HitBox_Edition_Cthulhu) {
    .name = "HitBox Edition Cthulhu",
    .protocol = HostProtocol::HID,
    .ids = { {0x14D8, 0x6208} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b12,guide:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};
