#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Sony_DualShock_4_USB_Wireless_Adapter) {
    .name = "Sony DualShock 4 USB Wireless Adapter",
    .protocol = HostProtocol::PS4,
    .ids = { {0x054C, 0x0BA0} },
};
