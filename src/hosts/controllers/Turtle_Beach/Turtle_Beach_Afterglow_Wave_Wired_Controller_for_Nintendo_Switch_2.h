#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Turtle_Beach_Afterglow_Wave_Wired_Controller_for_Nintendo_Switch_2) {
    .name = "Turtle Beach Afterglow Wave Wired Controller for Nintendo Switch 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0197} },
};
