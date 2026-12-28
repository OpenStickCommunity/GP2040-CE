#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Elecom_DUX60_MMO) {
    .name = "Elecom DUX60 MMO",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x200A} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b8,rightshoulder:b11,lefttrigger:b12,righttrigger:b13,"
        "back:b17,start:b20,leftstick:b14,rightstick:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_Gamepad) {
    .name = "Elecom Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x05B8, 0x1004}, {0x05B8, 0x1006} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_JC_U3613M) { "Elecom JC-U3613M", HostProtocol::Xbox360, { {0x056E, 0x2004} } };

HOST_CONTROLLER(Elecom_JC_U909Z) {
    .name = "Elecom JC-U909Z",
    .protocol = HostProtocol::HID,
    .ids = { {0x0012, 0x00E5} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b7,rightshoulder:b2,lefttrigger:b6,righttrigger:b5,"
        "start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_JC_U911) {
    .name = "Elecom JC-U911",
    .protocol = HostProtocol::HID,
    .ids = { {0x0012, 0x5010} },
    .mapping =
        "a:b1,b:b2,x:b4,y:b5,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b3,start:b0,guide:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_P301U_PlayStation_Adapter) {
    .name = "Elecom P301U PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2005} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_PlayStation_Adapter) {
    .name = "Elecom PlayStation Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x0925, 0x1802} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b9,start:b8,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_U1012) {
    .name = "Elecom U1012",
    .protocol = HostProtocol::HID,
    .ids = { {0x1241, 0x5044} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_U3613M) {
    .name = "Elecom U3613M",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2003} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Elecom_U3912T) {
    .name = "Elecom U3912T",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x200E} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_U4013S) {
    .name = "Elecom U4013S",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x200F} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_U4113) {
    .name = "Elecom U4113",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2013} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_U4113S) {
    .name = "Elecom U4113S",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2010} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b10,start:b11,leftstick:b8,rightstick:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Elecom_W01U) {
    .name = "Elecom W01U",
    .protocol = HostProtocol::HID,
    .ids = { {0x056E, 0x2007} },
    .mapping =
        "a:b2,b:b3,x:b0,y:b1,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Elecom_Xbox_360_Controller) { "Elecom Xbox 360 Controller", HostProtocol::Xbox360, { {0x056E, 0x2012} } };
