#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Afterglow_Wave_Wired_Wireless_Controller_for_Switch) {
    .name = "PDP Afterglow Wave Wired/Wireless Controller for Switch",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x018B} },
};
