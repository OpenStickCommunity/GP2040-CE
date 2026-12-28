#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Revenger) {
    .name = "Revenger",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x6009} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b5,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Rockfire_Arcade) {
    .name = "Rockfire Arcade",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x6001} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b4,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Rockfire_CosmoVoyager) {
    .name = "Rockfire CosmoVoyager",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x5200} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,guide:b10,misc1:b11,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Rockfire_MaxFire_G08XU) {
    .name = "Rockfire MaxFire G08XU",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0xA000} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Rockfire_PSX) {
    .name = "Rockfire PSX",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2050} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Rockfire_Retro_Controller) {
    .name = "Rockfire Retro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x2060} },
    .mapping =
        "a:b1,b:b0,x:b3,y:b2,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Rockfire_Space_Ranger) {
    .name = "Rockfire Space Ranger",
    .protocol = HostProtocol::HID,
    .ids = { {0x0583, 0x3070} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b9,lefttrigger:b7,righttrigger:b8,"
        "back:b5,start:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};
