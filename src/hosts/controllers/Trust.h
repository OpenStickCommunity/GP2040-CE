#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Trust_850F) {
    .name = "Trust 850F",
    .protocol = HostProtocol::HID,
    .ids = { {0x06D6, 0x002A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Trust_Gamepad_05B8_1002) {
    .name = "Trust Gamepad (05B8:1002)",
    .protocol = HostProtocol::HID,
    .ids = { {0x05B8, 0x1002} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Trust_Gamepad_145F_01C5) {
    .name = "Trust Gamepad (145F:01C5)",
    .protocol = HostProtocol::HID,
    .ids = { {0x145F, 0x01C5} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Trust_PS3_Controller) {
    .name = "Trust PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x145F, 0x0231} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Trust_Predator_GM1200) {
    .name = "Trust Predator GM1200",
    .protocol = HostProtocol::HID,
    .ids = { {0x145F, 0x012A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Trust_Sight_Fighter) {
    .name = "Trust Sight Fighter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0458, 0x100A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b5,start:b2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
