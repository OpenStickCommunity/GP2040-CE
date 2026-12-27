#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Flydigi_Vader_5_Pro) {
    .name = "Flydigi Vader 5 Pro",
    .protocol = HostProtocol::Xbox360,
    .ids = { {0xFADE, 0xC001} },
};
