#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Valve_Steam_Controller_2015) { "Valve Steam Controller 2015", HostProtocol::SteamController, { {0x28DE, 0x1102}, {0x28DE, 0x1142} } };
HOST_CONTROLLER(Valve_Steam_Controller_2026) { "Valve Steam Controller 2026", HostProtocol::SteamController2, { {0x28DE, 0x1302}, {0x28DE, 0x1304}, {0x28DE, 0x1305} } };
