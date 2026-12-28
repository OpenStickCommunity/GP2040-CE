#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Microsoft_Dual_Strike) {
    .name = "Microsoft Dual Strike",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0028} },
    .mapping =
        "a:b3,b:b2,x:b1,y:b0,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,"
        "back:b4,start:b5,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "rightx:a0,righty:a1~",
};

HOST_CONTROLLER(Microsoft_Original_Xbox_Controller) {
    .name = "Microsoft Original Xbox Controller",
    .protocol = HostProtocol::XboxOriginal,
    .ids = {
        {0x045E, 0x0202},
        {0x045E, 0x0285},
        {0x045E, 0x0287},
        {0x045E, 0x0288},
        {0x045E, 0x0289},
    },
};

HOST_CONTROLLER(Microsoft_SideWinder_045E_0003) {
    .name = "Microsoft SideWinder (045E:0003)",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0003} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b9,start:b8,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Microsoft_SideWinder_045E_0007) {
    .name = "Microsoft SideWinder (045E:0007)",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0007} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b5,lefttrigger:b7,righttrigger:b2,"
        "back:b8,start:b9,"
        "leftx:a0,lefty:a1",
};

HOST_CONTROLLER(Microsoft_SideWinder_Freestyle_Pro) {
    .name = "Microsoft SideWinder Freestyle Pro",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x000E} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b2,lefttrigger:b7,righttrigger:b5,"
        "back:b9,start:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(Microsoft_SideWinder_Plug_and_Play) {
    .name = "Microsoft SideWinder Plug and Play",
    .protocol = HostProtocol::HID,
    .ids = { {0x045E, 0x0027} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,lefttrigger:b4,righttrigger:b5,"
        "dpup:-a1,dpdown:+a1,dpleft:-a0,dpright:+a0",
};

HOST_CONTROLLER(Microsoft_Xbox_360_Big_Button_IR) { "Microsoft Xbox 360 Big Button IR", HostProtocol::Xbox360, { {0x045E, 0x02A0} } };
HOST_CONTROLLER(Microsoft_Xbox_360_Controller) { "Microsoft Xbox 360 Controller", HostProtocol::Xbox360, { {0x045E, 0x028E}, {0x045E, 0x028F} } };
HOST_CONTROLLER(Microsoft_Xbox_360_Wireless_Receiver) { "Microsoft Xbox 360 Wireless Receiver", HostProtocol::Xbox360Wireless, { {0x045E, 0x0291}, {0x045E, 0x02A9}, {0x045E, 0x0719} } };
HOST_CONTROLLER(Microsoft_Xbox_Adaptive_Controller) { "Microsoft Xbox Adaptive Controller", HostProtocol::XboxOne, { {0x045E, 0x0B0A} } };
HOST_CONTROLLER(Microsoft_Xbox_One_Controller) { "Microsoft Xbox One Controller", HostProtocol::XboxOne, { {0x045E, 0x02D1}, {0x045E, 0x02DD}, {0x045E, 0x02EA} } };
HOST_CONTROLLER(Microsoft_Xbox_One_Elite) { "Microsoft Xbox One Elite", HostProtocol::XboxOne, { {0x045E, 0x02E3} } };
HOST_CONTROLLER(Microsoft_Xbox_One_Elite_2) { "Microsoft Xbox One Elite 2", HostProtocol::XboxOne, { {0x045E, 0x0B00} } };
HOST_CONTROLLER(Microsoft_Xbox_Series_Controller) { "Microsoft Xbox Series Controller", HostProtocol::XboxOne, { {0x045E, 0x0B12} } };
HOST_CONTROLLER(Xbox_360_Wireless_Racing_Wheel) { "Xbox 360 Wireless Racing Wheel", HostProtocol::Xbox360, { {0x045E, 0x02A2} } };
