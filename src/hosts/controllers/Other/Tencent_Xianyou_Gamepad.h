#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Tencent_Xianyou_Gamepad) {
    .name = "Tencent Xianyou Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x11C6, 0x0010} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
