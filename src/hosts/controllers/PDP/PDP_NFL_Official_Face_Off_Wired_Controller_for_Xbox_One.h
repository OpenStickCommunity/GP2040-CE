#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_NFL_Official_Face_Off_Wired_Controller_for_Xbox_One) {
    .name = "PDP NFL Official Face-Off Wired Controller for Xbox One",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x0160} },
};
