#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Taito_Egret_II_Mini_Control_Panel) {
    .name = "Taito Egret II Mini Control Panel",
    .protocol = HostProtocol::HID,
    .ids = { {0x0AE4, 0x0703} },
    .mapping =
        "a:b4,b:b2,x:b8,y:b3,rightshoulder:b0,righttrigger:b1,"
        "back:b6,start:b7,guide:b9,"
        "leftx:a0,lefty:a1",
};
