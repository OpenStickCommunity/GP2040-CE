#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Raphnet_Vectrex_Adapter) {
    .name = "Raphnet Vectrex Adapter",
    .protocol = HostProtocol::HID,
    .ids = { {0x289B, 0x001E} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
        "leftx:a1,lefty:a2",
    .windowsAxes = true,
};
