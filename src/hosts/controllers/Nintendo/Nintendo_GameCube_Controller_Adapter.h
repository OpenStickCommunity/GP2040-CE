#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Nintendo_GameCube_Controller_Adapter) {
    .name = "Nintendo GameCube Controller Adapter",
    .protocol = HostProtocol::GameCubeAdapter,
    .ids = { {0x057E, 0x0337} },
};
