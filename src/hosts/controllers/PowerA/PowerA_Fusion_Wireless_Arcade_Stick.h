#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Fusion_Wireless_Arcade_Stick) {
    .name = "PowerA Fusion Wireless Arcade Stick",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA715} },
};
