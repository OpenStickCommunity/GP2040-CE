#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Hori_Taiko_Controller_For_Switch) {
    .name = "Hori Taiko Controller For Switch",
    .protocol = HostProtocol::HID,
    .ids = { {0x0F0D, 0x00F0} },
};
