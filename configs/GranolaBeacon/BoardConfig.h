#ifndef PICO_BOARD_CONFIG_H_
#define PICO_BOARD_CONFIG_H_

#include "enums.pb.h"
#include "class/hid/hid.h"

#define BOARD_CONFIG_LABEL "Granola Beacon"

// Enable Hall multiplexer addon
#define HETRIGGER_ENABLED 1
#define HETRIGGER_S0_PIN 4
#define HETRIGGER_S1_PIN 3
#define HETRIGGER_S2_PIN 2
#define HETRIGGER_ADC0 26
#define HETRIGGER_ADC1 27
#define HETRIGGER_ADC2 28

// Each Multiplexer has 8-channels
#define HETRIGGER_MUX_CHANNELS 8

// Multiplexer 1 mappings (Channels 1-8)
#define HETRIGGER_HE0_ACTION GpioAction::BUTTON_PRESS_S1
#define HETRIGGER_HE1_ACTION GpioAction::BUTTON_PRESS_L3
#define HETRIGGER_HE2_ACTION GpioAction::BUTTON_PRESS_LEFT
#define HETRIGGER_HE3_ACTION GpioAction::BUTTON_PRESS_S2
#define HETRIGGER_HE4_ACTION GpioAction::BUTTON_PRESS_DOWN
#define HETRIGGER_HE5_ACTION GpioAction::BUTTON_PRESS_A1
#define HETRIGGER_HE6_ACTION GpioAction::BUTTON_PRESS_RIGHT
#define HETRIGGER_HE7_ACTION GpioAction::BUTTON_PRESS_A2

// Multiplexer 2 mappings (Channels 1-8)
#define HETRIGGER_HE8_ACTION GpioAction::BUTTON_PRESS_B3
#define HETRIGGER_HE9_ACTION GpioAction::BUTTON_PRESS_B1
#define HETRIGGER_HE10_ACTION GpioAction::BUTTON_PRESS_UP
#define HETRIGGER_HE11_ACTION GpioAction::BUTTON_PRESS_R3
#define HETRIGGER_HE12_ACTION GpioAction::BUTTON_PRESS_L2
#define HETRIGGER_HE13_ACTION GpioAction::BUTTON_PRESS_B4
#define HETRIGGER_HE14_ACTION GpioAction::BUTTON_PRESS_B2
#define HETRIGGER_HE15_ACTION GpioAction::BUTTON_PRESS_R2

// Multiplexer 3 mappings
#define HETRIGGER_HE17_ACTION GpioAction::BUTTON_PRESS_R1
#define HETRIGGER_HE18_ACTION GpioAction::BUTTON_PRESS_L1

// Additional accessibility inputs
#define GPIO_PIN_22 GpioAction::BUTTON_PRESS_R1
#define GPIO_PIN_23 GpioAction::BUTTON_PRESS_L1
#define GPIO_PIN_24 GpioAction::BUTTON_PRESS_R2
#define GPIO_PIN_25 GpioAction::BUTTON_PRESS_L2

// Idle reading and threshold for Trigger Active (12-bit ADC values)
#define HETRIGGER_DEFAULT_IDLE 1600
#define HETRIGGER_DEFAULT_ACTIVE 1750

// S1, S2, A1 actuate deeper to avoid accidental presses
#define HETRIGGER_HE0_ACTIVE 2250
#define HETRIGGER_HE3_ACTIVE 2250
#define HETRIGGER_HE5_ACTIVE 2250

// Continuous Rapid Trigger on all buttons
#define HETRIGGER_DEFAULT_RAPID 1
#define HETRIGGER_DEFAULT_RT_CONTINUOUS 1
#define HETRIGGER_DEFAULT_RT_PRESS_SENSITIVITY 50
#define HETRIGGER_DEFAULT_RT_RELEASE_SENSITIVITY 50

// Keyboard Mapping Configuration
//                                            // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
#define KEY_DPAD_UP     HID_KEY_ARROW_UP      // UP     | UP     | UP      | UP       | UP     | UP     |
#define KEY_DPAD_DOWN   HID_KEY_ARROW_DOWN    // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
#define KEY_DPAD_RIGHT  HID_KEY_ARROW_RIGHT   // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
#define KEY_DPAD_LEFT   HID_KEY_ARROW_LEFT    // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
#define KEY_BUTTON_B1   HID_KEY_SHIFT_LEFT    // B1     | A      | B       | Cross    | 2      | K1     |
#define KEY_BUTTON_B2   HID_KEY_Z             // B2     | B      | A       | Circle   | 3      | K2     |
#define KEY_BUTTON_R2   HID_KEY_X             // R2     | RT     | ZR      | R2       | 8      | K3     |
#define KEY_BUTTON_L2   HID_KEY_V             // L2     | LT     | ZL      | L2       | 7      | K4     |
#define KEY_BUTTON_B3   HID_KEY_CONTROL_LEFT  // B3     | X      | Y       | Square   | 1      | P1     |
#define KEY_BUTTON_B4   HID_KEY_ALT_LEFT      // B4     | Y      | X       | Triangle | 4      | P2     |
#define KEY_BUTTON_R1   HID_KEY_SPACE         // R1     | RB     | R       | R1       | 6      | P3     |
#define KEY_BUTTON_L1   HID_KEY_C             // L1     | LB     | L       | L1       | 5      | P4     |
#define KEY_BUTTON_S1   HID_KEY_5             // S1     | Back   | Minus   | Select   | 9      | Coin   |
#define KEY_BUTTON_S2   HID_KEY_1             // S2     | Start  | Plus    | Start    | 10     | Start  |
#define KEY_BUTTON_L3   HID_KEY_EQUAL         // L3     | LS     | LS      | L3       | 11     | LS     |
#define KEY_BUTTON_R3   HID_KEY_MINUS         // R3     | RS     | RS      | R3       | 12     | RS     |
#define KEY_BUTTON_A1   HID_KEY_9             // A1     | Guide  | Home    | PS       | 13     | ~      |
#define KEY_BUTTON_A2   HID_KEY_F2            // A2     | ~      | Capture | ~        | 14     | ~      |
#define KEY_BUTTON_FN   -1                    // Hotkey Function   

#define USB_PERIPHERAL_ENABLED 1
#define USB_PERIPHERAL_PIN_DPLUS 0

#define DEFAULT_DPAD_MODE DPAD_MODE_LEFT_ANALOG

#define DEFAULT_INPUT_MODE_R1 INPUT_MODE_XBONE
#define DEFAULT_INPUT_MODE_B4 INPUT_MODE_PS5
#define DEFAULT_PS5AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_USB

#endif