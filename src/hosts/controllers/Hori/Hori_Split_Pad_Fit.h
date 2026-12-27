#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Split_Pad_Fit_HID) {
    .name = "Hori Split Pad Fit (HID)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x0200} },
    .mapping =
        "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,"
        "back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,misc1:b13,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Hori_Split_Pad_Fit_Xbox_360) {
    .name = "Hori Split Pad Fit (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x0F0D, 0x0185} },
};
