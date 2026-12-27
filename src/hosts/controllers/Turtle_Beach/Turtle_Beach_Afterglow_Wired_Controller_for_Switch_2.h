#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Turtle_Beach_Afterglow_Wired_Controller_for_Switch_2) {
    .name = "Turtle Beach Afterglow Wired Controller for Switch 2",
    .protocol = HostProtocol::HID,
    .ids = { {0x0E6F, 0x0198} },
};
