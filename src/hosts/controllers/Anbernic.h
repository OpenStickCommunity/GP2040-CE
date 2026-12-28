#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Anbernic_Handheld) {
    .name = "Anbernic Handheld",
    .protocol = HostProtocol::HID,
    .ids = { {0x1008, 0x01E5} },
    .mapping =
        "a:b0,b:b1,x:b4,y:b3,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a4",
};

HOST_CONTROLLER(Anbernic_RG_P01_0502_1309) {
    .name = "Anbernic RG P01 (0502:1309)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0502, 0x1309}, {0x3537, 0x1007} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Anbernic_RG_P01_3537_1046) {
    .name = "Anbernic RG P01 (3537:1046)",
    .protocol = HostProtocol::HID,
    .ids = { {0x3537, 0x1046} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,misc1:b15,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
