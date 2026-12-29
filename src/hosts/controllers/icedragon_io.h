#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(icedragon_io_STAC2_Dance_Pad_2E8A_10D9) {
    .name = "icedragon.io STAC2 Dance Pad (2E8A:10D9)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E8A, 0x10D9} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "back:b4",
};

HOST_CONTROLLER(icedragon_io_STAC2_Dance_Pad_2E8A_10E9) {
    .name = "icedragon.io STAC2 Dance Pad (2E8A:10E9)",
    .protocol = HostProtocol::HID,
    .ids = { {0x2E8A, 0x10E9} },
    .mapping =
        "a:b8,b:b9,x:b10,y:b11,"
        "back:b12",
};

HOST_CONTROLLER(icedragon_io_STAC_Dance_Pad) {
    .name = "icedragon.io STAC Dance Pad",
    .protocol = HostProtocol::HID,
    .ids = { {0x04D8, 0xEA4A}, {0x04D8, 0xEA4B} },
    .mapping =
        "a:b0,b:b1,x:b2,y:b3,"
        "back:b4",
};
