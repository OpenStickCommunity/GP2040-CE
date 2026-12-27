#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Nintendo_Switch_Fusion_Pro_Controller) {
    .name = "PowerA Nintendo Switch Fusion Pro Controller",
    .protocol = HostProtocol::HID,
    .ids = { {0x20D6, 0xA716} },
};
