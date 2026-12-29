#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hyperkin_Admiral_N64_Controller) {
    .name = "Hyperkin Admiral N64 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x200B} },
    .mapping =
        "a:b1,b:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b14,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,+rightx:b11,-rightx:b8,+righty:b13,-righty:b12",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hyperkin_Competitor) { "Hyperkin Competitor", HostProtocol::Xbox360, { {0x2E24, 0x1128} } };
HOST_CONTROLLER(Hyperkin_DuchesS) { "Hyperkin DuchesS", HostProtocol::XboxOne, { {0x2E24, 0x0423} } };
HOST_CONTROLLER(Hyperkin_Duke) { "Hyperkin Duke", HostProtocol::XboxOne, { {0x2E24, 0x0652}, {0x2E24, 0x1618} } };

HOST_CONTROLLER(Hyperkin_N64_Adapter_0079_954E) {
    .name = "Hyperkin N64 Adapter (0079:954E)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0079, 0x954E} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b7,rightshoulder:b5,lefttrigger:a3,"
        "start:b9,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a5,righty:a2",
};

HOST_CONTROLLER(Hyperkin_N64_Adapter_2E24_0BFF) {
    .name = "Hyperkin N64 Adapter (2E24:0BFF)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x0BFF} },
    .mapping =
        "a:b1,b:b2,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,"
        "start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hyperkin_RetroN_Sq) {
    .name = "Hyperkin RetroN Sq",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x486A} },
    .mapping =
        "a:b3,b:b7,x:b2,y:b6,leftshoulder:b0,rightshoulder:b1,"
        "back:b5,start:b4,"
        "dpup:-a4,dpdown:+a4,dpleft:-a0,dpright:+a0",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hyperkin_Scout) {
    .name = "Hyperkin Scout",
    .protocol = HostProtocol::HID,
    .ids = { {0x2F24, 0x200A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hyperkin_Scout_Premium_SNES_Controller) {
    .name = "Hyperkin Scout Premium SNES Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x200A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Hyperkin_Trooper_2) {
    .name = "Hyperkin Trooper 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E24, 0x386A} },
    .mapping =
        "a:b0,b:b1,leftshoulder:b2,rightshoulder:b3,"
        "back:b4,start:b5,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Hyperkin_X91) { "Hyperkin X91", HostProtocol::XboxOne, { {0x2E24, 0x1688} } };
HOST_CONTROLLER(Hyperkin_Xenon) { "Hyperkin Xenon", HostProtocol::XboxOne, { {0x2E24, 0x072E} } };
