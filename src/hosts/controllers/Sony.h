#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(CronusMax_Adapter) { "CronusMax Adapter", HostProtocol::PS4, { {0x054C, 0x05C5} } };
HOST_CONTROLLER(PS5_Access_Controller) { "PS5 Access Controller", HostProtocol::PS5, { {0x054C, 0x0E5F} } };
HOST_CONTROLLER(Sony_DualSense) { "Sony DualSense", HostProtocol::PS5, { {0x054C, 0x0CE6} } };
HOST_CONTROLLER(Sony_DualSense_Edge) { "Sony DualSense Edge", HostProtocol::PS5, { {0x054C, 0x0DF2} } };

HOST_CONTROLLER(Sony_DualShock_2) {
    .name = "Sony DualShock 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E8F, 0x1009} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sony_DualShock_3_HID) {
    .name = "Sony DualShock 3 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x7331, 0x0001} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sony_DualShock_3_PS3) { "Sony DualShock 3 (PS3)", HostProtocol::PS3, { {0x054C, 0x0268} } };
HOST_CONTROLLER(Sony_DualShock_4) { "Sony DualShock 4", HostProtocol::PS4, { {0x054C, 0x05C4}, {0x054C, 0x09CC} } };
HOST_CONTROLLER(Sony_DualShock_4_USB_Wireless_Adapter) { "Sony DualShock 4 USB Wireless Adapter", HostProtocol::PS4, { {0x054C, 0x0BA0} } };

HOST_CONTROLLER(Sony_PS3_Controller) {
    .name = "Sony PS3 Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x8888, 0x0308} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b11,leftstick:b9,rightstick:b10,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sony_PS_Move_Navigation_Controller) { "Sony PS Move Navigation Controller", HostProtocol::PS3, { {0x054C, 0x042F} } };

HOST_CONTROLLER(Sony_PlayStation_Adapter_04D9_0F16) {
    .name = "Sony PlayStation Adapter (04D9:0F16)",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D9, 0x0F16} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a2",
};

HOST_CONTROLLER(Sony_PlayStation_Adapter_14FE_232A) {
    .name = "Sony PlayStation Adapter (14FE:232A)",
    .protocol = HostProtocol::HID,
    .ids = { {0x14FE, 0x232A} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b6,lefttrigger:b5,righttrigger:b7,"
        "leftstick:b10,rightstick:b11,"
        "dpup:b12,dpdown:b14,dpleft:b15,dpright:b13,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a5",
    .windowsAxes = true,
};

HOST_CONTROLLER(Sony_PlayStation_Classic_Controller) {
    .name = "Sony PlayStation Classic Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x054C, 0x0CDA} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Sony_PlayStation_Portable) {
    .name = "Sony PlayStation Portable",
    .protocol = HostProtocol::HID,
    .ids = { {0x00FF, 0x01CB} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b6,start:b7,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Sony_PlayStation_Vita) {
    .name = "Sony PlayStation Vita",
    .protocol = HostProtocol::HID,
    .ids = { {0x054C, 0x1337} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,"
        "back:b8,start:b9,"
        "dpup:b12,dpdown:b13,dpleft:b15,dpright:b14,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};
