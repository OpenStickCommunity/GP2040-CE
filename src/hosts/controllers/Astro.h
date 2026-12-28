#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Astro_C40_TR_PS4_Controller) { "Astro C40 TR PS4 Controller", HostProtocol::PS4, { {0x9886, 0x0025} } };

HOST_CONTROLLER(Astro_City_Mini_0CA3_0027) {
    .name = "Astro City Mini (0CA3:0027)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0027} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,rightshoulder:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "dpup:-a4,dpdown:+a4,dpleft:-a3,dpright:+a3",
};

HOST_CONTROLLER(Astro_City_Mini_0CA3_0028) {
    .name = "Astro City Mini (0CA3:0028)",
    .protocol = HostProtocol::HID,
    .ids = { {0x0CA3, 0x0028} },
    .mapping =
        "a:b2,b:b1,x:b3,y:b0,rightshoulder:b4,righttrigger:b5,"
        "back:b8,start:b9,"
        "leftx:a3,lefty:a4",
};
