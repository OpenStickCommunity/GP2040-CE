#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Logitech_XInput_Controller) {
    .name = "Logitech XInput Controller",
    .protocol = HostProtocol::Xbox360,
    .ids = {
        {0x046D, 0x0291},
        {0x046D, 0x0301},
        {0x046D, 0x0401},
        {0x046D, 0xC261},
        {0x046D, 0xCAA3},
    },
};
