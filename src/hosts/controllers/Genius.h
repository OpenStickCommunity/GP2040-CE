#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Genius) {
    .name = "Genius",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0xA009} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Genius_MaxFire_Grandias_12V) {
    .name = "Genius MaxFire Grandias 12V",
    .protocol = HostProtocol::HID,
    .ids = { {0x1A5C, 0x3033} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b6,rightshoulder:b4,lefttrigger:b7,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Genius_Maxfire_Blaze_3) {
    .name = "Genius Maxfire Blaze 3",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0xB031} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Genius_Maxfire_Grandias_12) {
    .name = "Genius Maxfire Grandias 12",
    .protocol = HostProtocol::HID,
    .ids = { {0x1345, 0x1000} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
