#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(icedragon_io_STAC_Dance_Pad) {
    .name = "icedragon.io STAC Dance Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0xEA4A}, {0x04D8, 0xEA4B} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "back:b4",
};
