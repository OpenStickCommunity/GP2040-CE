#include "addons/gamepad_usb_host_listener.h"
#include "storagemanager.h"
#include "class/hid/hid.h"
#include "class/hid/hid_host.h"
#include "drivers/shared/xinput_host.h"
#include "drivers/ps5/auth/MayflashS5Dongle.h"
#include "drivers/ps5/auth/P5GeneralDongle.h"

#include "hosts/DrivingForceHost.h"
#include "hosts/DualsensePS5Host.h"
#include "hosts/DualShock3Host.h"
#include "hosts/DualshockPS4Host.h"
#include "hosts/GameCubeAdapterHost.h"
#include "hosts/GenericHIDHost.h"
#include "hosts/GoogleStadiaHost.h"
#include "hosts/HIDReportLayout.h"
#include "hosts/SInputHost.h"
#include "hosts/SteamControllerHost.h"
#include "hosts/SwitchProHost.h"
#include "hosts/Ultrastik360Host.h"
#include "hosts/Xbox360Host.h"
#include "hosts/XboxOneHost.h"
#include "hosts/XboxOriginalHost.h"

// A stick has to move this far from the center to select its controller
static constexpr int32_t STICK_SELECT_DISTANCE = 0x2000;
static constexpr uint8_t TRIGGER_SELECT_DISTANCE = 0x40;

// Dongles that hold no controls of their own. Without this they would be
// treated as an unknown gamepad.
static bool isAuthDongle(uint16_t vid, uint16_t pid) {
    return MayflashS5Dongle::matches(vid, pid) || P5GeneralDongle::matches(vid, pid);
}

static bool isBeingUsed(const GamepadState & state) {
    auto moved = [](uint16_t axis) {
        const int32_t distance = static_cast<int32_t>(axis) - GAMEPAD_JOYSTICK_MID;
        return distance > STICK_SELECT_DISTANCE || distance < -STICK_SELECT_DISTANCE;
    };
    return state.buttons != 0 || state.dpad != 0 ||
        state.lt > TRIGGER_SELECT_DISTANCE || state.rt > TRIGGER_SELECT_DISTANCE ||
        moved(state.lx) || moved(state.ly) || moved(state.rx) || moved(state.ry);
}

void GamepadUSBHostListener::setup() {
    _active = nullptr;
    _last_update = getMillis() - GAMEPAD_HOST_POLL_INTERVAL_MS - 1;
}

void GamepadUSBHostListener::update() {
    // The first controller that is used stays selected until it is unplugged
    for (uint8_t i = 0; i < MAX_HOSTS && _active == nullptr; i++) {
        if ( _slots[i].host != nullptr && isBeingUsed(_slots[i].host->state()) ) _active = _slots[i].host;
    }

    // Controller host updates (rumble, LEDs, etc. outside of gamepad input reports).
    // Unknown devices are left alone until somebody plays on them.
    if (getMillis() - _last_update > GAMEPAD_HOST_POLL_INTERVAL_MS) {
        for (Slot & slot : _slots) {
            if ( slot.host != nullptr && (slot.listed || slot.host == _active) ) slot.host->update();
        }
        _last_update = getMillis();
    }

    // Controller host driver changes gamepad
    if ( _active != nullptr ) {
        _active->gamepad(Storage::getInstance().GetGamepad());
    }
}

GPHost * GamepadUSBHostListener::createHIDHost(HostMatch match, uint8_t const* desc_report, uint16_t desc_len) {
    const HIDDescriptorInfo info = HIDReportLayout::inspect(desc_report, desc_len);
    // TinyUSB passes no descriptor if it was too long to read
    const bool hasDescriptor = desc_report != nullptr && desc_len > 0;

    // Many controllers have extra interfaces for a keyboard, mouse or audio
    switch ( match.protocol ) {
        case HostProtocol::GameCubeAdapter:
            break;
        case HostProtocol::SteamController:
        case HostProtocol::SteamController2:
            if ( hasDescriptor && !info.isVendorDefined ) return nullptr;
            break;
        case HostProtocol::None:
        case HostProtocol::HID:
            if ( !info.isGamepad ) return nullptr;
            break;
        default:
            if ( hasDescriptor && !info.isGamepad ) return nullptr;
            break;
    }

    switch ( match.protocol ) {
        case HostProtocol::PS4:
        case HostProtocol::PS5:
            // Some controllers keep the same ID in their PS3 or PC mode
            if ( hasDescriptor && !info.gamepadHasReport1 ) return new GenericHIDHost(match);
            if ( match.protocol == HostProtocol::PS5 ) return new DualsensePS5Host();
            return new DualshockPS4Host();
        case HostProtocol::PS3:             return new DualShock3Host();
        case HostProtocol::SwitchPro:       return new SwitchProHost();
        case HostProtocol::GameCubeAdapter: return new GameCubeAdapterHost();
        case HostProtocol::Stadia:          return new GoogleStadiaHost();
        case HostProtocol::SInput:          return new SInputHost();
        case HostProtocol::SteamController: return new SteamControllerHost();
        case HostProtocol::SteamController2: return new SteamController2Host();
        case HostProtocol::DrivingForce:    return new DrivingForceHost();
        case HostProtocol::Ultrastik360:    return new Ultrastik360Host();
        default:                            return new GenericHIDHost(match);
    }
}

void GamepadUSBHostListener::mount(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len) {
    Slot * slot = findFreeSlot();
    if ( slot == nullptr || findSlot(dev_addr, instance) != nullptr ) return;

    uint16_t vid = 0, pid = 0;
    tuh_vid_pid_get(dev_addr, &vid, &pid);
    if ( isAuthDongle(vid, pid) ) return;

    const HostMatch match = HostRegistry::find(HostTransport::HID, vid, pid);
    GPHost * host = createHIDHost(match, desc_report, desc_len);
    if ( host == nullptr ) return;
    attach(*slot, host, match.protocol != HostProtocol::None, dev_addr, instance, vid, pid, desc_report, desc_len);
}

void GamepadUSBHostListener::xmount(uint8_t dev_addr, uint8_t instance, uint8_t controllerType, uint8_t subtype) {
    Slot * slot = findFreeSlot();
    if ( slot == nullptr || findSlot(dev_addr, instance) != nullptr ) return;

    // The interface already tells which protocol it is, so controllers that are
    // not listed work as well
    GPHost * host = nullptr;
    switch ( controllerType ) {
        case xinput_type_t::XBOX360:  host = new Xbox360Host(); break;
        case xinput_type_t::XBOX360W: host = new Xbox360WirelessHost(); break;
        case xinput_type_t::XBOXONE:  host = new XboxOneHost(); break;
        case xinput_type_t::XBOXOG:   host = new XboxOriginalHost(); break;
        default: return;
    }

    uint16_t vid = 0, pid = 0;
    tuh_vid_pid_get(dev_addr, &vid, &pid);
    const HostMatch match = HostRegistry::find(HostTransport::XInput, vid, pid);
    attach(*slot, host, match.protocol != HostProtocol::None, dev_addr, instance, vid, pid, nullptr, 0);
}

void GamepadUSBHostListener::attach(Slot & slot, GPHost * host, bool listed, uint8_t dev_addr, uint8_t instance, uint16_t vid, uint16_t pid, uint8_t const* desc_report, uint16_t desc_len) {
    slot.host = host;
    slot.dev_addr = dev_addr;
    slot.listed = listed;
    host->initialize(dev_addr, instance, vid, pid, desc_report, desc_len);
}

GamepadUSBHostListener::Slot * GamepadUSBHostListener::findSlot(uint8_t dev_addr, uint8_t instance) {
    for (Slot & slot : _slots) {
        if ( slot.host != nullptr && slot.host->claims(dev_addr, instance) ) return &slot;
    }
    return nullptr;
}

GamepadUSBHostListener::Slot * GamepadUSBHostListener::findFreeSlot() {
    for (Slot & slot : _slots) {
        if ( slot.host == nullptr ) return &slot;
    }
    return nullptr;
}

void GamepadUSBHostListener::unmount(uint8_t dev_addr) {
    for (Slot & slot : _slots) {
        if ( slot.host == nullptr || slot.dev_addr != dev_addr ) continue;
        if ( _active == slot.host ) _active = nullptr;
        slot.host->shutdown();
        delete slot.host;
        slot = Slot();
    }
}

void GamepadUSBHostListener::report_received(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len) {
    Slot * slot = findSlot(dev_addr, instance);
    if ( slot != nullptr ) slot->host->process_instance(instance, report, len);
}

void GamepadUSBHostListener::set_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len) {
    Slot * slot = findSlot(dev_addr, instance);
    if ( slot != nullptr ) slot->host->set_report_complete(dev_addr, instance, report_id, report_type, len);
}

void GamepadUSBHostListener::get_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len) {
    Slot * slot = findSlot(dev_addr, instance);
    if ( slot != nullptr ) slot->host->get_report_complete(dev_addr, instance, report_id, report_type, len);
}
