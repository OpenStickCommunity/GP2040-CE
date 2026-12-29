#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Eliminator_AfterShock) {
    .name = "Eliminator AfterShock",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4006} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b9,start:b8,"
        "dpup:-a3,dpdown:+a3,dpleft:-a5,dpright:+a5,"
        "leftx:a0,lefty:a1,rightx:a4,righty:a2",
};

HOST_CONTROLLER(Gravis_Destroyer_Tilt) {
    .name = "Gravis Destroyer Tilt",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4008} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0,"
        "+leftx:h0.2,-leftx:h0.8,+lefty:h0.4,-lefty:h0.1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Gravis_Eliminator_Pro) {
    .name = "Gravis Eliminator Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4005} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Gravis_GamePad_Pro) {
    .name = "Gravis GamePad Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x0428, 0x4001} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Gravis_Xterminator_Force) {
    .name = "Gravis Xterminator Force",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4007} },
    .mapping =
        "a:a2,b:b2,x:b4,y:b5,leftshoulder:b6,rightshoulder:b7,"
        "back:b8,start:b9,leftstick:b0,guide:b3,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Xterminator_Digital_Gamepad) {
    .name = "Xterminator Digital Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x047D, 0x4003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:-a4,rightshoulder:b5,lefttrigger:+a4,righttrigger:b2,"
        "back:b10,start:b8,rightstick:b9,paddle1:b7,paddle2:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a5",
    .windowsAxes = true,
};
