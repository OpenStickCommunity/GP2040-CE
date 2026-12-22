/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef PICO_BOARD_CONFIG_H_
#define PICO_BOARD_CONFIG_H_

#include "enums.pb.h"
#include "class/hid/hid.h"

#define BOARD_CONFIG_LABEL "FightCard v2"

// Main pin mapping Configuration
// Same pinout as the RP2040 Mini Breakout Board, plus a Function button on GPIO 21.
//                                                  // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
#define GPIO_PIN_15 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
#define GPIO_PIN_14 GpioAction::BUTTON_PRESS_DOWN   // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
#define GPIO_PIN_13 GpioAction::BUTTON_PRESS_RIGHT  // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
#define GPIO_PIN_12 GpioAction::BUTTON_PRESS_LEFT   // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
#define GPIO_PIN_03 GpioAction::BUTTON_PRESS_B1     // B1     | A      | B       | Cross    | 2      | K1     |
#define GPIO_PIN_02 GpioAction::BUTTON_PRESS_B2     // B2     | B      | A       | Circle   | 3      | K2     |
#define GPIO_PIN_00 GpioAction::BUTTON_PRESS_R2     // R2     | RT     | ZR      | R2       | 8      | K3     |
#define GPIO_PIN_01 GpioAction::BUTTON_PRESS_L2     // L2     | LT     | ZL      | L2       | 7      | K4     |
#define GPIO_PIN_08 GpioAction::BUTTON_PRESS_B3     // B3     | X      | Y       | Square   | 1      | P1     |
#define GPIO_PIN_06 GpioAction::BUTTON_PRESS_B4     // B4     | Y      | X       | Triangle | 4      | P2     |
#define GPIO_PIN_05 GpioAction::BUTTON_PRESS_R1     // R1     | RB     | R       | R1       | 6      | P3     |
#define GPIO_PIN_04 GpioAction::BUTTON_PRESS_L1     // L1     | LB     | L       | L1       | 5      | P4     |
#define GPIO_PIN_11 GpioAction::BUTTON_PRESS_S1     // S1     | Back   | Minus   | Select   | 9      | Coin   |
#define GPIO_PIN_09 GpioAction::BUTTON_PRESS_S2     // S2     | Start  | Plus    | Start    | 10     | Start  |
#define GPIO_PIN_28 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
#define GPIO_PIN_29 GpioAction::BUTTON_PRESS_R3     // R3     | RS     | RS      | R3       | 12     | RS     |
#define GPIO_PIN_10 GpioAction::BUTTON_PRESS_A1     // A1     | Guide  | Home    | PS       | 13     | ~      |
#define GPIO_PIN_27 GpioAction::BUTTON_PRESS_A2     // A2     | ~      | Capture | ~        | 14     | ~      |
#define GPIO_PIN_21 GpioAction::BUTTON_PRESS_FN     // Hotkey Function                                        |

// Setting GPIO pins to assigned by add-on
//
#define GPIO_PIN_16 GpioAction::ASSIGNED_TO_ADDON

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
#define KEY_BUTTON_FN   -1                    // Hotkey Function                                        |


#define DEFAULT_INPUT_MODE INPUT_MODE_PS4

// Boot input modes (hold while plugging in)
#define DEFAULT_INPUT_MODE_B1 INPUT_MODE_GENERIC    // K1: HID/PC
#define DEFAULT_INPUT_MODE_B2 INPUT_MODE_NEOGEO     // K2: NeoGeo Mini
#define DEFAULT_INPUT_MODE_B3 INPUT_MODE_PS4        // P1: PS4
#define DEFAULT_INPUT_MODE_B4 INPUT_MODE_SWITCH_PRO // P2: Switch Pro
#define DEFAULT_INPUT_MODE_L1 INPUT_MODE_EGRET      // P4: EGRET II Mini
#define DEFAULT_INPUT_MODE_L2 INPUT_MODE_KEYBOARD   // K4: Keyboard
#define DEFAULT_INPUT_MODE_R1 INPUT_MODE_XINPUT     // P3: XInput
#define DEFAULT_INPUT_MODE_R2 INPUT_MODE_PSCLASSIC  // K3: PS Classic

// Hotkeys: all of them use the Function button (AUX mask 32768)
#define HOTKEY_01_AUX_MASK 32768
#define HOTKEY_01_BUTTONS_MASK 4096   // Fn + A1
#define HOTKEY_01_DPAD_MASK 0
#define HOTKEY_01_ACTION 4            // Home

#define HOTKEY_02_AUX_MASK 32768
#define HOTKEY_02_BUTTONS_MASK 8192   // Fn + A2
#define HOTKEY_02_DPAD_MASK 0
#define HOTKEY_02_ACTION 5            // Capture

#define HOTKEY_03_AUX_MASK 32768
#define HOTKEY_03_BUTTONS_MASK 52     // Fn + P1 + P3 + P4
#define HOTKEY_03_DPAD_MASK 0
#define HOTKEY_03_ACTION 22           // Reboot

// The firmware sets hotkeys 4 to 7 by default, so clear them
#define HOTKEY_04_AUX_MASK 0
#define HOTKEY_04_BUTTONS_MASK 0
#define HOTKEY_04_DPAD_MASK 0
#define HOTKEY_04_ACTION 0

#define HOTKEY_05_AUX_MASK 0
#define HOTKEY_05_BUTTONS_MASK 0
#define HOTKEY_05_DPAD_MASK 0
#define HOTKEY_05_ACTION 0

#define HOTKEY_06_AUX_MASK 0
#define HOTKEY_06_BUTTONS_MASK 0
#define HOTKEY_06_DPAD_MASK 0
#define HOTKEY_06_ACTION 0

#define HOTKEY_07_AUX_MASK 0
#define HOTKEY_07_BUTTONS_MASK 0
#define HOTKEY_07_DPAD_MASK 0
#define HOTKEY_07_ACTION 0

#define BOARD_LEDS_PIN 16
#define LED_BRIGHTNESS_MAXIMUM 100

#define LIGHT_DATA_NAME_DEFAULT "FightCard v2"
#define LIGHT_DATA_SIZE_DEFAULT 12
#define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   1,   0,   2,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Left  */ \
       1,   1,   2,   2,   14, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Down  */ \
       2,   1,   4,   3,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Right */ \
       3,   1,   5,   6,   15, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
       4,   1,   6,   2,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1    */ \
       5,   1,   8,   1,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2    */ \
       6,   1,  10,   1,    5, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3    */ \
       7,   1,  12,   1,    4, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4    */ \
       8,   1,   6,   4,    3, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1    */ \
       9,   1,   8,   3,    2, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2    */ \
      10,   1,  10,   3,    0, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3    */ \
      11,   1,  12,   3,    1, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO  /* K4    */

// LED Profile 0
#define LEDS_PROFILE0_ENABLED 1
#define LEDS_PROFILE0_BASE_ANIMATION_INDEX AnimationNonPressedEffects::AnimationNonPressedEffects_EFFECT_RAINBOW_ROTATE
#define LEDS_PROFILE0_PRESSED_ANIMATION_INDEX AnimationPressedEffects::AnimationPressedEffects_PRESSEDEFFECT_STATIC_COLOR
#define LEDS_PROFILE0_STATIC_COLOR_PRESSED ColorIndexWhite

#endif
