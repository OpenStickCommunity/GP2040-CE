#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Thrustmaster_eSwap_PRO_Controller_Xbox) {
    .name = "Thrustmaster eSwap PRO Controller Xbox",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x044F, 0xD012} },
};
