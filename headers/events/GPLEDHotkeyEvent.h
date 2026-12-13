#ifndef _GPLEDHOTKEYEVENT_H_
#define _GPLEDHOTKEYEVENT_H_

class GPLEDHotkeyEvent : public GPEvent {
    public:
        GPLEDHotkeyEvent() {}
        GPLEDHotkeyEvent(GamepadHotkey hotkeyAction) {
            action = hotkeyAction;
        }
        virtual ~GPLEDHotkeyEvent() {}

        GPEventType eventType() { return this->_eventType; }

        GamepadHotkey action = HOTKEY_LEDS_NONE;
    private:
        GPEventType _eventType = GP_EVENT_LED_HOTKEY;
};

#endif
