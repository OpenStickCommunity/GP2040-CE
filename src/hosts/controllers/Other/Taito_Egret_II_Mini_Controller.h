#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Taito_Egret_II_Mini_Controller) {
    .name = "Taito Egret II Mini Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x0AE4, 0x0702} },
    .mapping =
        "a:b4,b:b2,x:b8,y:b3,rightshoulder:b0,righttrigger:b1,"
        "back:b6,start:b7,guide:b9,"
        "leftx:a0,lefty:a1",
};
