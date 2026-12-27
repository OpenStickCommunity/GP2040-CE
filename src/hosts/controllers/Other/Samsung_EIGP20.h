#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Samsung_EIGP20) {
    .name = "Samsung EIGP20",
    .protocol = HostProtocol::HID,
    .ids = { {0x04E8, 0xA000} },
    .mapping =
        "a:b1,b:b3,x:b7,y:b9,leftshoulder:b11,rightshoulder:b12,"
        "back:b15,start:b16,guide:b20,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a3,rightx:a4,righty:a5",
};
