#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_Apex) {
    .name = "Flydigi Apex",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x2410} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Flydigi_Direwolf_4) { "Flydigi Direwolf 4", HostProtocol::Xbox360, { {0x37D7, 0x2414} } };

HOST_CONTROLLER(Flydigi_Sega_Saturn) {
    .name = "Flydigi Sega Saturn",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x010A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,"
        "back:b5,start:b8,guide:b2,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Flydigi_USB_Controller) {
    .name = "Flydigi USB Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0xC681} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Flydigi_Vader_2_04B4_2411) {
    .name = "Flydigi Vader 2 (04B4:2411)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x2411} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,misc1:b14,paddle1:b2,paddle2:b5,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Flydigi_Vader_2_04B4_2412) {
    .name = "Flydigi Vader 2 (04B4:2412)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04B4, 0x2412} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,misc1:b2,paddle1:b16,paddle2:b17,paddle3:b14,paddle4:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Flydigi_Vader_2_1915_0040) {
    .name = "Flydigi Vader 2 (1915:0040)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1915, 0x0040} },
    .mapping =
        "a:b14,b:b15,x:b0,y:b1,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b12,rightstick:b13,guide:b21,paddle1:b2,paddle2:b5,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Flydigi_Vader_5S_Pro) {
    .name = "Flydigi Vader 5S Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x37D7, 0x2816} },
    .mapping =
        "a:b11,b:b10,x:b9,y:b8,leftshoulder:b7,rightshoulder:b6,lefttrigger:b5,righttrigger:b4,"
        "back:b3,start:b2,leftstick:b1,rightstick:b0,misc1:b15,misc2:b21,misc3:b20,paddle1:b19,paddle2:b18,paddle3:b16,paddle4:b17,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Flydigi_Vader_5_Pro) { "Flydigi Vader 5 Pro", HostProtocol::Xbox360, { {0xFADE, 0xC001} } };
