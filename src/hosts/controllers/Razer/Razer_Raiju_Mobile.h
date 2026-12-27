#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Razer_Raiju_Mobile_1532_0705) {
    .name = "Razer Raiju Mobile (1532:0705)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0705} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,guide:b21,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(Razer_Raiju_Mobile_1532_0707) {
    .name = "Razer Raiju Mobile (1532:0707)",
    .protocol = HostProtocol::HID,
    .ids = { {0x1532, 0x0707} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9,"
        "back:b10,start:b11,leftstick:b13,rightstick:b14,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a3,righty:a4",
    .windowsAxes = true,
};
