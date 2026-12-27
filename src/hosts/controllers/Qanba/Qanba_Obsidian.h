#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Qanba_Obsidian_2C22_2300) {
    .name = "Qanba Obsidian (2C22:2300)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2300} },
};

HOST_CONTROLLER(Qanba_Obsidian_2C22_2302) {
    .name = "Qanba Obsidian (2C22:2302)",
    .protocol = HostProtocol::PS4,
    .ids = { {0x2C22, 0x2302} },
};

HOST_CONTROLLER(Qanba_Obsidian_Xbox_360) {
    .name = "Qanba Obsidian (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0x2C22, 0x2303} },
};
