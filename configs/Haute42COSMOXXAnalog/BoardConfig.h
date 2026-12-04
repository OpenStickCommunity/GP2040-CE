/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

 #ifndef PICO_BOARD_CONFIG_H_
 #define PICO_BOARD_CONFIG_H_
 
 #include "enums.pb.h"
 #include "class/hid/hid.h"
 
 #define BOARD_CONFIG_LABEL "Haute42|COSMOX X Series Analog"
 
 // Main pin mapping Configuration
 //                                                  // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
 #define GPIO_PIN_02 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
 #define GPIO_PIN_03 GpioAction::BUTTON_PRESS_DOWN   // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
 #define GPIO_PIN_04 GpioAction::BUTTON_PRESS_RIGHT  // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
 #define GPIO_PIN_05 GpioAction::BUTTON_PRESS_LEFT   // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
 #define GPIO_PIN_06 GpioAction::BUTTON_PRESS_B1     // B1     | A      | B       | Cross    | 2      | K1     |
 #define GPIO_PIN_07 GpioAction::BUTTON_PRESS_B2     // B2     | B      | A       | Circle   | 3      | K2     |
 #define GPIO_PIN_08 GpioAction::BUTTON_PRESS_R2     // R2     | RT     | ZR      | R2       | 8      | K3     |
 #define GPIO_PIN_09 GpioAction::BUTTON_PRESS_L2     // L2     | LT     | ZL      | L2       | 7      | K4     |
 #define GPIO_PIN_10 GpioAction::BUTTON_PRESS_B3     // B3     | X      | Y       | Square   | 1      | P1     |
 #define GPIO_PIN_11 GpioAction::BUTTON_PRESS_B4     // B4     | Y      | X       | Triangle | 4      | P2     |
 #define GPIO_PIN_12 GpioAction::BUTTON_PRESS_R1     // R1     | RB     | R       | R1       | 6      | P3     |
 #define GPIO_PIN_13 GpioAction::BUTTON_PRESS_L1     // L1     | LB     | L       | L1       | 5      | P4     |
 #define GPIO_PIN_16 GpioAction::BUTTON_PRESS_S1     // S1     | Back   | Minus   | Select   | 9      | Coin   |
 #define GPIO_PIN_17 GpioAction::BUTTON_PRESS_S2     // S2     | Start  | Plus    | Start    | 10     | Start  |
 #define GPIO_PIN_18 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
 #define GPIO_PIN_19 GpioAction::BUTTON_PRESS_R3     // R3     | RS     | RS      | R3       | 12     | RS     |
 #define GPIO_PIN_20 GpioAction::BUTTON_PRESS_A1     // A1     | Guide  | Home    | PS       | 13     | ~      |
 #define GPIO_PIN_21 GpioAction::BUTTON_PRESS_A2     // A2     | ~      | Capture | ~        | 14     | ~      |
 #define GPIO_PIN_15 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
 
 // Setting GPIO pins to assigned by add-on
 //
 #define GPIO_PIN_00 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_01 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_23 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_24 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_26 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_27 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_28 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_29 GpioAction::ASSIGNED_TO_ADDON
 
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
 
 #define USB_PERIPHERAL_ENABLED 1
 
 #define USB_PERIPHERAL_PIN_DPLUS 23
 #define USB_PERIPHERAL_PIN_ORDER 0
 
 #define DEFAULT_INPUT_MODE_R1 INPUT_MODE_XBONE
 #define DEFAULT_INPUT_MODE_B4 INPUT_MODE_PS5
 #define DEFAULT_PS5AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_USB
 
 #define TURBO_ENABLED 1
 #define GPIO_PIN_14 GpioAction::BUTTON_PRESS_TURBO
 
 #define BOARD_LEDS_PIN 22
 #define LED_BRIGHTNESS_MAXIMUM 100
 #define LED_FORMAT LED_FORMAT_GRB
 #define LEDS_PER_PIXEL 1
 
 #define ANALOG_INPUT_ENABLED        1
 #define ANALOG_ADC_1_VRX            26
 #define ANALOG_ADC_1_VRY            27
 #define ANALOG_ADC_1_MODE           DPAD_MODE_LEFT_ANALOG
 #define ANALOG_ADC_1_INVERT         INVERT_XY
 #define DEFAULT_INNER_DEADZONE      10
 #define DEFAULT_OUTER_DEADZONE      75
 #define AUTO_CALIBRATE_ENABLED      1
 #define ANALOG_ADC_2_VRX            28
 #define ANALOG_ADC_2_VRY            29
 #define ANALOG_ADC_2_MODE           DPAD_MODE_RIGHT_ANALOG
 #define ANALOG_ADC_2_INVERT         INVERT_XY
 #define DEFAULT_INNER_DEADZONE2     10
 #define DEFAULT_OUTER_DEADZONE2     75
 #define AUTO_CALIBRATE2_ENABLED     1
 
 #define LIGHT_DATA_NAME_DEFAULT "Haute42|COSMOX X Series Analog"
 #define LIGHT_DATA_SIZE_DEFAULT 12
 #define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   1,   0,   4,    0, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
       1,   1,   5,   9,    1, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
       2,   1,  10,   4,    2, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
       3,   1,   5,   0,    3, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
       4,   1,   2,   4,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1   */ \
       5,   1,   4,   3,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2   */ \
       6,   1,   6,   3,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3   */ \
       7,   1,   8,   3,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4   */ \
       8,   1,   2,   6,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1   */ \
       9,   1,   4,   5,    7, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2   */ \
      10,   1,   6,   5,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3   */ \
      11,   1,   8,   5,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO  /* K4   */
 
 #define HAS_I2C_DISPLAY 1
 #define I2C0_ENABLED 1
 #define I2C0_PIN_SDA 0
 #define I2C0_PIN_SCL 1
 #define SPLASH_MODE SPLASH_MODE_STATIC
 #define SPLASH_DURATION 3000
 #define SPLASH_TEXT_ENABLED 1
 #define SPLASH_TEXT_LINE_COUNT 2
 #define SPLASH_TEXT_LINE1 "Haute42|COSMOX"
 #define SPLASH_TEXT_LINE2 "X Analog"
 
 #define BUTTON_LAYOUT BUTTON_LAYOUT_BOARD_DEFINED_A
 #define BUTTON_LAYOUT_RIGHT BUTTON_LAYOUT_BOARD_DEFINED_B
 
#define DEFAULT_BOARD_LAYOUT_A_NAME "Haute42|COSMOX X Series Analog"
#define DEFAULT_BOARD_LAYOUT_A {\
     {GP_ELEMENT_PIN_BUTTON, {41, 18, 4, 4, 1, 1, 2,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {27, 27, 4, 4, 1, 1, 5,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {37, 27, 4, 4, 1, 1, 3,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {45, 32, 4, 4, 1, 1, 4,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {40, 50, 5, 5, 1, 0, GP_LEVER_MODE_LEFT_ANALOG}}\
}
 
#define DEFAULT_BOARD_LAYOUT_B_NAME "Haute42|COSMOX X Series Analog"
#define DEFAULT_BOARD_LAYOUT_B {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {64, 50, 5, 5, 1, 0, GP_LEVER_MODE_RIGHT_ANALOG}}\
}
 
#define DEFAULT_BOARD_LAYOUT_A_ALT0_NAME "Haute42|COSMOX X Series Analog + WASD"
#define DEFAULT_BOARD_LAYOUT_A_ALT0 {\
     {GP_ELEMENT_PIN_BUTTON, {24, 24, 31, 31, 1, 1, 5,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 28, 39, 35, 1, 1, 3,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {36, 20, 43, 27, 1, 1, 2,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {40, 32, 47, 39, 1, 1, 4,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2,  2,  1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2,  2,  1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2,  2,  1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2,  2,  1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2,  2,  1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {40, 50, 5,  5,  1, 0, GP_LEVER_MODE_LEFT_ANALOG}}\
}
 
#define DEFAULT_BOARD_LAYOUT_B_ALT0_NAME "Haute42|COSMOX X Series Analog + WASD"
#define DEFAULT_BOARD_LAYOUT_B_ALT0 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {64, 50, 5, 5, 1, 0, GP_LEVER_MODE_RIGHT_ANALOG}}\
}
 
#define DEFAULT_BOARD_LAYOUT_A_ALT1_NAME "Haute42|COSMOX X Series Analog + Joystick"
#define DEFAULT_BOARD_LAYOUT_A_ALT1 {\
     {GP_ELEMENT_LEVER,      {36, 30, 7, 7, 1, 0, 0}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {40, 50, 5, 5, 1, 0, GP_LEVER_MODE_LEFT_ANALOG}}\
}
 
#define DEFAULT_BOARD_LAYOUT_B_ALT1_NAME "Haute42|COSMOX X Series Analog + Joystick"
#define DEFAULT_BOARD_LAYOUT_B_ALT1 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {64, 50, 5, 5, 1, 0, GP_LEVER_MODE_RIGHT_ANALOG}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT2_NAME "Haute42|COSMOX X Series Standard"
#define DEFAULT_BOARD_LAYOUT_A_ALT2 {\
     {GP_ELEMENT_PIN_BUTTON, {41, 18, 4, 4, 1, 1, 2,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {27, 27, 4, 4, 1, 1, 5,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {37, 27, 4, 4, 1, 1, 3,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {45, 32, 4, 4, 1, 1, 4,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {42, 48, 4, 4, 1, 1, 26, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {54, 49, 5, 5, 1, 1, 27, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT2_NAME "Haute42|COSMOX X Series Standard"
#define DEFAULT_BOARD_LAYOUT_B_ALT2 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 48, 4, 4, 1, 1, 19, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT3_NAME "Haute42|COSMOX X Series Standard + WASD"
#define DEFAULT_BOARD_LAYOUT_A_ALT3 {\
     {GP_ELEMENT_PIN_BUTTON, {24, 24, 31, 31, 1, 1, 5,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 28, 39, 35, 1, 1, 3,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {36, 20, 43, 27, 1, 1, 2,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {40, 32, 47, 39, 1, 1, 4,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2,  2,  1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2,  2,  1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2,  2,  1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2,  2,  1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2,  2,  1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {42, 48, 4,  4,  1, 1, 26, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {54, 49, 5,  5,  1, 1, 27, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT3_NAME "Haute42|COSMOX X Series Standard + WASD"
#define DEFAULT_BOARD_LAYOUT_B_ALT3 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 48, 4, 4, 1, 1, 19, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT4_NAME "Haute42|COSMOX X Series Standard + Joystick"
#define DEFAULT_BOARD_LAYOUT_A_ALT4 {\
     {GP_ELEMENT_LEVER,      {36, 30, 7, 7, 1, 0, 0}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {42, 48, 4, 4, 1, 1, 26, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {54, 49, 5, 5, 1, 1, 27, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT4_NAME "Haute42|COSMOX X Series Standard + Joystick"
#define DEFAULT_BOARD_LAYOUT_B_ALT4 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 48, 4, 4, 1, 1, 19, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT5_NAME "Haute42|COSMOX X Series Standard - Bottom"
#define DEFAULT_BOARD_LAYOUT_A_ALT5 {\
     {GP_ELEMENT_PIN_BUTTON, {41, 18, 4, 4, 1, 1, 2,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {27, 27, 4, 4, 1, 1, 5,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {37, 27, 4, 4, 1, 1, 3,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {45, 32, 4, 4, 1, 1, 4,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT5_NAME "Haute42|COSMOX X Series Standard - Bottom"
#define DEFAULT_BOARD_LAYOUT_B_ALT5 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT6_NAME "Haute42|COSMOX X Series Standard + WASD - Bottom"
#define DEFAULT_BOARD_LAYOUT_A_ALT6 {\
     {GP_ELEMENT_PIN_BUTTON, {24, 24, 31, 31, 1, 1, 5,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 28, 39, 35, 1, 1, 3,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {36, 20, 43, 27, 1, 1, 2,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {40, 32, 47, 39, 1, 1, 4,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2,  2,  1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2,  2,  1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2,  2,  1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2,  2,  1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2,  2,  1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT6_NAME "Haute42|COSMOX X Series Standard + WASD - Bottom"
#define DEFAULT_BOARD_LAYOUT_B_ALT6 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT7_NAME "Haute42|COSMOX X Series Standard + Joystick - Bottom"
#define DEFAULT_BOARD_LAYOUT_A_ALT7 {\
     {GP_ELEMENT_LEVER,      {36, 30, 7, 7, 1, 0, 0}},\
     {GP_ELEMENT_PIN_BUTTON, {25, 15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 15, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT7_NAME "Haute42|COSMOX X Series Standard + Joystick - Bottom"
#define DEFAULT_BOARD_LAYOUT_B_ALT7 {\
     {GP_ELEMENT_PIN_BUTTON, {69, 17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {76, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {86, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}}\
}
 
 // Keyboard Host enabled by default
 #define KEYBOARD_HOST_ENABLED 1
 
 #define BOARD_LED_ENABLED 1
 #define BOARD_LED_TYPE ON_BOARD_LED_MODE_MODE_INDICATOR
 
#define DEFAULT_SPLASH \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x7e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xff, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xff, 0x83, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7e, 0x7f, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x7f, 0xff, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x7f, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

#endif
