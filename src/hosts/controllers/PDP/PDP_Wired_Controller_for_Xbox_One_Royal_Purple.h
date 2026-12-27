#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PDP_Wired_Controller_for_Xbox_One_Royal_Purple) {
    .name = "PDP Wired Controller for Xbox One - Royal Purple",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x0E6F, 0x02BD} },
};
