#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Backbone_One_358A_0102) {
    .name = "Backbone One (358A:0102)",
    .protocol = HostProtocol::HID,
    .ids = { {0x358A, 0x0102}, {0x358A, 0x0204} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b12,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Backbone_One_358A_0201) {
    .name = "Backbone One (358A:0201)",
    .protocol = HostProtocol::HID,
    .ids = { {0x358A, 0x0201}, {0x358A, 0x0202}, {0x358A, 0x0203} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b16,start:b15,leftstick:b8,rightstick:b9,guide:b17,"
        "dpup:b10,dpdown:b11,dpleft:b13,dpright:b12,"
        "leftx:a0,lefty:a1~,rightx:a2,righty:a3~",
};

HOST_CONTROLLER(Backbone_One_PlayStation_Edition_Gen_2) { "Backbone One PlayStation Edition Gen 2", HostProtocol::PS5, { {0x358A, 0x0304} } };
HOST_CONTROLLER(Backbone_One_PlayStation_Edition_for_iOS) { "Backbone One PlayStation Edition for iOS", HostProtocol::PS5, { {0x358A, 0x0104} } };
