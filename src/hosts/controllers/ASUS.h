#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(ASUS_Nexus_Player_Gamepad) {
    .name = "ASUS Nexus Player Gamepad",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x4500} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:a5,righttrigger:a4,"
        "back:b10,start:b9,leftstick:b7,rightstick:b8,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a0,lefty:a1,rightx:a2,righty:a3",
};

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

HOST_CONTROLLER(ROG_Chakram) {
    .name = "ROG Chakram",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x18E3}, {0x0B05, 0x18E5} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(ROG_Chakram_Core) {
    .name = "ROG Chakram Core",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x1958} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};

HOST_CONTROLLER(ROG_Chakram_X) {
    .name = "ROG Chakram X",
    .protocol = HostProtocol::HID,
    .ids = { {0x0B05, 0x1A18}, {0x0B05, 0x1A1A}, {0x0B05, 0x1A1C} },
    .mapping =
        "a:b1,b:b0,x:b2,y:b3,"
        "leftx:a0,lefty:a1",
    .windowsAxes = true,
};
