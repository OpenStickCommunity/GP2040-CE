#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Nintendo_Switch_Nano_Wired_Controller) {
    .name = "PowerA Nintendo Switch Nano Wired Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA718} },
};
