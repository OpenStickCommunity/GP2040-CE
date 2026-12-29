#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Zuiki_Controller) { "Zuiki Controller", HostProtocol::HID, { {0x33DD, 0x0002} } };
HOST_CONTROLLER(Zuiki_Evotop_Switch_Wireless) { "Zuiki Evotop Switch Wireless", HostProtocol::HID, { {0x33DD, 0x0018} } };
HOST_CONTROLLER(Zuiki_MasCon_for_Nintendo_Switch_Black) { "Zuiki MasCon for Nintendo Switch Black", HostProtocol::HID, { {0x33DD, 0x0001} } };
HOST_CONTROLLER(Zuiki_MasCon_for_Nintendo_Switch_Red) { "Zuiki MasCon for Nintendo Switch Red", HostProtocol::HID, { {0x33DD, 0x0003} } };
