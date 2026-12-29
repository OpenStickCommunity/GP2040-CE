#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_Chillstream_HID) {
    .name = "Logitech Chillstream (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xCAD1} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_Chillstream_Xbox_360) { "Logitech Chillstream (Xbox 360)", HostProtocol::Xbox360, { {0x046D, 0xC242} } };

HOST_CONTROLLER(Logitech_Cordless_Precision) {
    .name = "Logitech Cordless Precision",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xCAD2} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_Driving_Force_Compatibility_Mode) { "Logitech Driving Force Compatibility Mode", HostProtocol::DrivingForce, { {0x046D, 0xC294} } };
HOST_CONTROLLER(Logitech_Driving_Force_GT) { "Logitech Driving Force GT", HostProtocol::HID, { {0x046D, 0xC29A} } };

HOST_CONTROLLER(Logitech_Dual_Action) {
    .name = "Logitech Dual Action",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC216} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_F310) { "Logitech F310", HostProtocol::Xbox360, { {0x046D, 0xC21D} } };
HOST_CONTROLLER(Logitech_F510) { "Logitech F510", HostProtocol::Xbox360, { {0x046D, 0xC21E} } };

HOST_CONTROLLER(Logitech_F710_HID) {
    .name = "Logitech F710 (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC219} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_F710_Xbox_360) { "Logitech F710 (Xbox 360)", HostProtocol::Xbox360, { {0x046D, 0xC21F} } };
HOST_CONTROLLER(Logitech_G29) { "Logitech G29", HostProtocol::PS4, { {0x046D, 0xC260} } };

HOST_CONTROLLER(Logitech_Precision_HID) {
    .name = "Logitech Precision (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC21A} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Logitech_Precision_Original_Xbox) { "Logitech Precision (Original Xbox)", HostProtocol::XboxOriginal, { {0x046D, 0xCA84} } };

HOST_CONTROLLER(Logitech_RumblePad_2) {
    .name = "Logitech RumblePad 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC218} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Logitech_WingMan) {
    .name = "Logitech WingMan",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC209} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b10,start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Logitech_WingMan_Action_Pad) {
    .name = "Logitech WingMan Action Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC20B} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5~,righttrigger:a2~,"
        "back:b2,start:b8,leftstick:b8,rightstick:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Logitech_WingMan_Cordless) {
    .name = "Logitech WingMan Cordless",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC211} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b9,righttrigger:b10,"
        "back:b2,start:b8,guide:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Logitech_WingMan_RumblePad) {
    .name = "Logitech WingMan RumblePad",
    .protocol = HostProtocol::HID,
    .ids = { {0x046D, 0xC20A} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
};

HOST_CONTROLLER(Logitech_XInput_Controller) {
    .name = "Logitech XInput Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x046D, 0x0291},
        {0x046D, 0x0301},
        {0x046D, 0x0401},
        {0x046D, 0xC261},
        {0x046D, 0xCAA3},
    },
};

HOST_CONTROLLER(Logitech_Xbox_360_Controller) { "Logitech Xbox 360 Controller", HostProtocol::Xbox360, { {0x046D, 0x1000} } };
HOST_CONTROLLER(Logitech_Xbox_Controller) { "Logitech Xbox Controller", HostProtocol::XboxOne, { {0x046D, 0x1007} } };
HOST_CONTROLLER(Thunderpad) { "Thunderpad", HostProtocol::XboxOriginal, { {0x046D, 0xCA88} } };
