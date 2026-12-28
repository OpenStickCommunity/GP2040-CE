#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(Handheld_Legend_Firebird) { "Handheld Legend Firebird", HostProtocol::SInput, { {0x2E8A, 0x10E0} } };
HOST_CONTROLLER(Handheld_Legend_GC_Ultimate) { "Handheld Legend GC Ultimate", HostProtocol::SInput, { {0x2E8A, 0x10DF} } };
HOST_CONTROLLER(Handheld_Legend_ProGCC) { "Handheld Legend ProGCC", HostProtocol::SInput, { {0x2E8A, 0x10DD} } };
