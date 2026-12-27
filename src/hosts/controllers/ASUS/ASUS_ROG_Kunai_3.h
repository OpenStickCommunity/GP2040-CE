#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ASUS_ROG_Kunai_3_0B05_7905) {
    .name = "ASUS ROG Kunai 3 (0B05:7905)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x7905} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b12,start:b13,leftstick:b15,rightstick:b16,guide:b14,misc1:b42,paddle1:b9,paddle2:b11,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

HOST_CONTROLLER(ASUS_ROG_Kunai_3_0B05_7906) {
    .name = "ASUS ROG Kunai 3 (0B05:7906)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x7906} },
    .mapping =
        "a:b0,b:b1,x:b3,y:b4,leftshoulder:b6,rightshoulder:b7,lefttrigger:a5,righttrigger:a4,"
        "back:b12,start:b13,leftstick:b15,rightstick:b16,guide:b14,misc1:b23,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};
