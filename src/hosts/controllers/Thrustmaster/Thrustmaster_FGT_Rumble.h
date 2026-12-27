#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_FGT_Rumble) {
    .name = "Thrustmaster FGT Rumble",
    .protocol = HostProtocol::HID,
    .ids = { {0x044F, 0xB655} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a1~,righttrigger:a2~,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,paddle1:b7,paddle2:b6,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0",
};
