#ifndef REACTIVELEDS_H_
#define REACTIVELEDS_H_

#include "gpaddon.h"

#ifndef REACTIVE_LED_ENABLED
#define REACTIVE_LED_ENABLED 0
#endif

#ifndef REACTIVE_LED_COUNT
#define REACTIVE_LED_COUNT 10
#endif

#ifndef REACTIVE_LED_DELAY
#define REACTIVE_LED_DELAY 1
#endif

#ifndef REACTIVE_LED_MAX_BRIGHTNESS
#define REACTIVE_LED_MAX_BRIGHTNESS 255
#endif

#ifndef REACTIVE_LED_FADE_INC
#define REACTIVE_LED_FADE_INC 1
#endif

// Reactive LED pins, actions and modes
#ifndef REACTIVE_LED_0_PIN
#define REACTIVE_LED_0_PIN -1
#endif

#ifndef REACTIVE_LED_0_ACTION
#define REACTIVE_LED_0_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_0_MODE_DOWN
#define REACTIVE_LED_0_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_0_MODE_UP
#define REACTIVE_LED_0_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_1_PIN
#define REACTIVE_LED_1_PIN -1
#endif

#ifndef REACTIVE_LED_1_ACTION
#define REACTIVE_LED_1_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_1_MODE_DOWN
#define REACTIVE_LED_1_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_1_MODE_UP
#define REACTIVE_LED_1_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_2_PIN
#define REACTIVE_LED_2_PIN -1
#endif

#ifndef REACTIVE_LED_2_ACTION
#define REACTIVE_LED_2_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_2_MODE_DOWN
#define REACTIVE_LED_2_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_2_MODE_UP
#define REACTIVE_LED_2_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_3_PIN
#define REACTIVE_LED_3_PIN -1
#endif

#ifndef REACTIVE_LED_3_ACTION
#define REACTIVE_LED_3_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_3_MODE_DOWN
#define REACTIVE_LED_3_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_3_MODE_UP
#define REACTIVE_LED_3_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_4_PIN
#define REACTIVE_LED_4_PIN -1
#endif

#ifndef REACTIVE_LED_4_ACTION
#define REACTIVE_LED_4_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_4_MODE_DOWN
#define REACTIVE_LED_4_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_4_MODE_UP
#define REACTIVE_LED_4_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_5_PIN
#define REACTIVE_LED_5_PIN -1
#endif

#ifndef REACTIVE_LED_5_ACTION
#define REACTIVE_LED_5_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_5_MODE_DOWN
#define REACTIVE_LED_5_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_5_MODE_UP
#define REACTIVE_LED_5_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_6_PIN
#define REACTIVE_LED_6_PIN -1
#endif

#ifndef REACTIVE_LED_6_ACTION
#define REACTIVE_LED_6_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_6_MODE_DOWN
#define REACTIVE_LED_6_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_6_MODE_UP
#define REACTIVE_LED_6_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_7_PIN
#define REACTIVE_LED_7_PIN -1
#endif

#ifndef REACTIVE_LED_7_ACTION
#define REACTIVE_LED_7_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_7_MODE_DOWN
#define REACTIVE_LED_7_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_7_MODE_UP
#define REACTIVE_LED_7_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_8_PIN
#define REACTIVE_LED_8_PIN -1
#endif

#ifndef REACTIVE_LED_8_ACTION
#define REACTIVE_LED_8_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_8_MODE_DOWN
#define REACTIVE_LED_8_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_8_MODE_UP
#define REACTIVE_LED_8_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

#ifndef REACTIVE_LED_9_PIN
#define REACTIVE_LED_9_PIN -1
#endif

#ifndef REACTIVE_LED_9_ACTION
#define REACTIVE_LED_9_ACTION GpioAction::NONE
#endif

#ifndef REACTIVE_LED_9_MODE_DOWN
#define REACTIVE_LED_9_MODE_DOWN REACTIVE_LED_STATIC_ON
#endif

#ifndef REACTIVE_LED_9_MODE_UP
#define REACTIVE_LED_9_MODE_UP REACTIVE_LED_STATIC_OFF
#endif

// Reactive LED Module
#define ReactiveLEDName "ReactiveLED"

// Reactive LED
class ReactiveLEDAddon : public GPAddon
{
    public:
        virtual bool available();
        virtual void setup();
        virtual void preprocess() {}
        virtual void process();
        virtual void postprocess(bool sent) {}
        virtual void reinit() {}
        virtual void shutdown();
        virtual std::string name() { return ReactiveLEDName; }
    private:
        struct ReactiveLEDPinState {
            uint16_t pinNumber = -1;
            ReactiveLEDMode modeDown = ReactiveLEDMode::REACTIVE_LED_STATIC_ON;
            ReactiveLEDMode modeUp = ReactiveLEDMode::REACTIVE_LED_STATIC_OFF;
            GpioAction action = GpioAction::NONE;
            uint8_t value = 0;
            bool currState = false;
            bool prevState = false;
            uint32_t lastUpdate;
            uint32_t currUpdate;
        };

        ReactiveLEDPinState ledPins[REACTIVE_LED_COUNT];
        // The LEDs a live Host Lighting frame staged on the last pass
        bool hostStaged[REACTIVE_LED_COUNT] = {};

        void setLEDByMode(ReactiveLEDPinState &ledState, bool pressed);
};

#endif