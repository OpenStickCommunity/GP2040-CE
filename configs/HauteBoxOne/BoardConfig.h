/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

 #ifndef HAUTEBOX_ONE_CONFIG_H_
 #define HAUTEBOX_ONE_CONFIG_H_
 
 #include "enums.pb.h"
 #include "class/hid/hid.h"
 
 #define BOARD_CONFIG_LABEL "HauteBox One"
 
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
 #define GPIO_PIN_22 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
 #define GPIO_PIN_26 GpioAction::BUTTON_PRESS_R3     // R3     | RS     | RS      | R3       | 12     | RS     |
 #define GPIO_PIN_27 GpioAction::BUTTON_PRESS_L1     // L1     | LB     | L       | L1       | 5      | P4     |
 
 // Setting GPIO pins to assigned by add-on
 //
 #define GPIO_PIN_23 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_24 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_25 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_34 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_35 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_36 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_37 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_38 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_39 GpioAction::ASSIGNED_TO_ADDON

 // Radio, battery and power
 #define GPIO_PIN_01 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_30 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_31 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_32 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_33 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_46 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_47 GpioAction::ASSIGNED_TO_ADDON

 #define HAUTE_WIRELESS_ENABLED 1
 #define HAUTE_PIN_RADIO_CLK 30
 #define HAUTE_PIN_RADIO_DATA 31
 #define HAUTE_PIN_RADIO_CS 32
 #define HAUTE_PIN_USB_POWER 1
 #define HAUTE_PIN_POWER_HOLD 33
 #define HAUTE_PIN_STATUS_LIGHT 46
 #define HAUTE_PIN_BATTERY 47
 #define HAUTE_PIN_HOME 20
 #define HAUTE_PIN_PAIR_TURBO 14
 #define HAUTE_PIN_PAIR_MINUS 16
 #define HAUTE_PIN_PAIR_CAPTURE 21
 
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

 #define KEYBOARD_HOST_ENABLED 1

 #define BOARD_LEDS_PIN 25
 #define LED_BRIGHTNESS_MAXIMUM 100
 #define LED_FORMAT LED_FORMAT_GRB

 // The screen is an ST7789 on SPI0, HAS_I2C_DISPLAY only turns the display add-on on by default
 #define HAS_I2C_DISPLAY 1
 #define HAS_ST7789_DISPLAY 1
 #define ST7789_SPI_BLOCK spi0
 #define ST7789_SPI_SPEED (62 * 1000 * 1000)
 #define ST7789_PIN_BL 34
 #define ST7789_BL_ACTIVE_LOW 1
 #define ST7789_PIN_RST 35
 #define ST7789_PIN_DC 36
 #define ST7789_PIN_CS 37
 #define ST7789_PIN_SCK 38
 #define ST7789_PIN_MOSI 39
 #define SPLASH_MODE SPLASH_MODE_STATIC
 #define SPLASH_DURATION 3000
 #define SPLASH_TEXT_ENABLED 1
 #define SPLASH_TEXT_LINE_COUNT 2
 #define SPLASH_TEXT_LINE1 "HauteBox"
 #define SPLASH_TEXT_LINE2 "One"
 
 #define BUTTON_LAYOUT BUTTON_LAYOUT_BOARD_DEFINED_A
 #define BUTTON_LAYOUT_RIGHT BUTTON_LAYOUT_BOARD_DEFINED_B
 
#define DEFAULT_BOARD_LAYOUT_A_NAME "HauteBox One"
#define DEFAULT_BOARD_LAYOUT_A {\
     {GP_ELEMENT_PIN_BUTTON, {42, 19, 4, 4, 1, 1, 22, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {28, 31, 4, 4, 1, 1, 5, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {40, 30, 4, 4, 1, 1, 3, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {52, 35, 4, 4, 1, 1, 4, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {17, 39, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {45, 55, 4, 4, 1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {56, 59, 4, 4, 1, 1, 2, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 11, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 11, 2, 2, 1, 1, 21, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {106, 11, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_NAME "HauteBox One"
#define DEFAULT_BOARD_LAYOUT_B {\
     {GP_ELEMENT_PIN_BUTTON, {78, 19, 4, 4, 1, 1, 27, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {78, 31, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {88, 26, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 27, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {110, 29, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {78, 42, 4, 4, 1, 1, 6, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {88, 37, 4, 4, 1, 1, 7, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 38, 4, 4, 1, 1, 8, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {110, 40, 4, 4, 1, 1, 9, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {71, 59, 4, 4, 1, 1, 26, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82, 55, 4, 4, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {114, 11, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {122, 11, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

 // LED order is not checked on the hardware yet
 #define LIGHT_DATA_NAME_DEFAULT "HauteBox One"
 #define LIGHT_DATA_SIZE_DEFAULT 18
 #define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   1,   2,   2,    5, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Left  */ \
       1,   1,   4,   2,    3, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Down  */ \
       2,   1,   6,   3,    4, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Right */ \
       3,   1,   7,   7,    2, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
       4,   1,  10,   2,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1    */ \
       5,   1,  12,   1,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2    */ \
       6,   1,  14,   1,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3    */ \
       7,   1,  16,   1,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4    */ \
       8,   1,  10,   4,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1    */ \
       9,   1,  12,   3,    7, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2    */ \
      10,   1,  14,   3,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3    */ \
      11,   1,  16,   3,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K4    */ \
      12,   1,   5,   6,   18, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* LS    */ \
      13,   1,  11,   6,   19, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* RS    */ \
      14,   1,   5,   0,   22, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* M1    */ \
      15,   1,   0,   2,   15, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* M2    */ \
      16,   1,   9,   7,   26, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* M3    */ \
      17,   1,  10,   0,   27, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO  /* M4    */

#endif
