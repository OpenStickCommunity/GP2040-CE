#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Afterglow_Xbox_Controller_Xbox_360) {
    .name = "Afterglow Xbox Controller (Xbox 360)",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x0E6F, 0x0113},
        {0x0E6F, 0x0213},
        {0x0E6F, 0x0413},
        {0x0E6F, 0x1314},
        {0x12AB, 0x0301},
        {0x1BAD, 0xF900},
    },
};
