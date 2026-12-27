#ifndef _GamepadUSBHostListener_H
#define _GamepadUSBHostListener_H

#include "usblistener.h"
#include "gamepad.h"
#include "host/usbh.h"

#include "gphost.h"
#include "hosts/HostRegistry.h"

const uint32_t GAMEPAD_HOST_POLL_INTERVAL_MS = 3;

class GamepadUSBHostListener : public USBListener {
    public:// USB Listener Features
        virtual void setup();
        virtual void mount(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len);
        virtual void xmount(uint8_t dev_addr, uint8_t instance, uint8_t controllerType, uint8_t subtype);
        virtual void unmount(uint8_t dev_addr);
        virtual void device_removed(uint8_t dev_addr) { unmount(dev_addr); }
        virtual void report_received(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len);
        virtual void report_sent(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len) {}
        virtual void set_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len);
        virtual void get_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len);
        void update();
    private:
        // Several devices can sit on a hub, for example a controller and a
        // console authentication dongle that looks like one
        static constexpr uint8_t MAX_HOSTS = 4;

        struct Slot {
            GPHost * host = nullptr;
            uint8_t dev_addr = 0;
            bool listed = false;
        };

        GPHost * createHIDHost(HostMatch match, uint8_t const* desc_report, uint16_t desc_len);
        Slot * findSlot(uint8_t dev_addr, uint8_t instance);
        Slot * findFreeSlot();
        void attach(Slot & slot, GPHost * host, bool listed, uint8_t dev_addr, uint8_t instance, uint16_t vid, uint16_t pid, uint8_t const* desc_report, uint16_t desc_len);

        Slot _slots[MAX_HOSTS];
        GPHost * _active;
        uint32_t _last_update;
};

#endif
