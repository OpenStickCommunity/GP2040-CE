#include "config_utils.h"

#include "config.pb.h"
#include "enums.pb.h"
#include "webapi_json.h"
#include "layoutmanager.h"
#include "pb_encode.h"
#include "pb_decode.h"
#include "pb_common.h"
#include "types.h"

#include "BoardConfig.h"
#include "GamepadConfig.h"
#include "hostlighting.h"
#include "lightingreport.h"
#include "version.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <type_traits>
#include "advanced_socd.h"
#include "addons/absolute_analog.h"
#include "addons/analog.h"
#include "addons/board_led.h"
#include "addons/bootsel_button.h"
#include "addons/buzzerspeaker.h"
#include "addons/dualdirectional.h"
#include "addons/tilt.h"
#include "addons/focus_mode.h"
#include "addons/i2canalog1115.h"
#include "addons/i2canalog1219.h"
#include "addons/display.h"
#include "addons/keyboard_host.h"
#include "addons/neopicoleds.h"
#include "addons/pleds.h"
#include "addons/reactiveleds.h"
#include "addons/reverse.h"
#include "addons/slider_profile.h"
#include "addons/spi_analog_ads1256.h"
#include "addons/turbo.h"
#include "addons/wiiext.h"
#include "addons/snes_input.h"
#include "addons/input_macro.h"
#include "addons/rotaryencoder.h"
#include "addons/i2c_gpio_pcf8575.h"
#include "addons/drv8833_rumble.h"
#include "addons/gamepad_usb_host.h"
#include "addons/he_trigger.h"
#include "addons/tg16_input.h"

#include "CRC32.h"
#include "FlashPROM.h"
#include "base64.h"

#include <ArduinoJson.h>

#include <cassert>
#include <cstring>
#include <memory>

#include "pico/platform.h"
#include "pico/rand.h"

// -----------------------------------------------------
// Default values
// -----------------------------------------------------

#define PREPROCESSOR_JOIN2(x, y) x ## y
#define PREPROCESSOR_JOIN(x, y) PREPROCESSOR_JOIN2(x, y)

#define INIT_UNSET_PROPERTY(parent, property, value) \
    if (!parent.PREPROCESSOR_JOIN(has_, property)) \
    { \
        parent.property = value; \
        parent.PREPROCESSOR_JOIN(has_, property) = true; \
    } \

#define INIT_UNSET_PROPERTY_STR(parent, property, str) \
    if (!parent.PREPROCESSOR_JOIN(has_, property)) \
    { \
        strncpy(parent.property, str, sizeof(parent.property)); \
        parent.property[sizeof(parent.property) - 1] = '\0'; \
        parent.PREPROCESSOR_JOIN(has_, property) = true; \
    } \

#define INIT_UNSET_PROPERTY_BYTES(parent, property, byteArray) \
    if (!parent.PREPROCESSOR_JOIN(has_, property)) \
    { \
        parent.property.size = sizeof(byteArray); \
        memcpy(parent.property.bytes, byteArray, std::min(sizeof(byteArray), sizeof(parent.property.bytes))); \
        parent.PREPROCESSOR_JOIN(has_, property) = true; \
    } \

#ifndef DEFAULT_INPUT_MODE
    #define DEFAULT_INPUT_MODE INPUT_MODE_XINPUT
#endif
#ifndef DEFAULT_INPUT_MODE_B1
    #define DEFAULT_INPUT_MODE_B1 INPUT_MODE_SWITCH
#endif
#ifndef DEFAULT_INPUT_MODE_B2
    #define DEFAULT_INPUT_MODE_B2 INPUT_MODE_XINPUT
#endif
#ifndef DEFAULT_INPUT_MODE_B3
    #define DEFAULT_INPUT_MODE_B3 INPUT_MODE_PS3
#endif
#ifndef DEFAULT_INPUT_MODE_B4
    #define DEFAULT_INPUT_MODE_B4 INPUT_MODE_PS4
#endif
#ifndef DEFAULT_INPUT_MODE_L1
    #define DEFAULT_INPUT_MODE_L1 -1
#endif
#ifndef DEFAULT_INPUT_MODE_L2
    #define DEFAULT_INPUT_MODE_L2 -1
#endif
#ifndef DEFAULT_INPUT_MODE_R1
    #define DEFAULT_INPUT_MODE_R1 -1
#endif
#ifndef DEFAULT_INPUT_MODE_R2
    #define DEFAULT_INPUT_MODE_R2 INPUT_MODE_KEYBOARD
#endif
#ifndef DEFAULT_DPAD_MODE
    #define DEFAULT_DPAD_MODE DPAD_MODE_DIGITAL
#endif
#ifndef DEFAULT_SOCD_MODE
    #define DEFAULT_SOCD_MODE SOCD_MODE_NEUTRAL
#endif
#ifndef DEFAULT_FORCED_SETUP_MODE
    #define DEFAULT_FORCED_SETUP_MODE FORCED_SETUP_MODE_OFF
#endif
#ifndef DEFAULT_LOCK_HOTKEYS
    #define DEFAULT_LOCK_HOTKEYS false
#endif
#ifndef DEFAULT_PS4CONTROLLER_TYPE
    #define DEFAULT_PS4CONTROLLER_TYPE PS4_CONTROLLER
#endif

#ifndef DEFAULT_DEBOUNCE_DELAY
    #define DEFAULT_DEBOUNCE_DELAY 5
#endif

#ifndef DEFAULT_PS4_REPORTHACK
    #define DEFAULT_PS4_REPORTHACK false
#endif

#ifndef DEFAULT_PS4AUTHENTICATION_TYPE
    #define DEFAULT_PS4AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_NONE
#endif

#ifndef DEFAULT_PS5AUTHENTICATION_TYPE
    #define DEFAULT_PS5AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_NONE
#endif

#ifndef DEFAULT_XINPUTAUTHENTICATION_TYPE
    #define DEFAULT_XINPUTAUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_NONE
#endif

#ifndef DEFAULT_PS4_ID_MODE
    #define DEFAULT_PS4_ID_MODE PS4_ID_CONSOLE
#endif
#ifndef DEFAULT_GENERIC_DPAD_MODE
    #define DEFAULT_GENERIC_DPAD_MODE GENERIC_DPAD_HAT_AND_BUTTONS
#endif

#ifndef DEFAULT_SWITCH_PRO_CONTROLLER_TYPE
    #define DEFAULT_SWITCH_PRO_CONTROLLER_TYPE SWITCH_PRO_CONTROLLER_TYPE_PRO
#endif
#ifndef DEFAULT_SWITCH_PRO_COLOR_PRESET
    #define DEFAULT_SWITCH_PRO_COLOR_PRESET SWITCH_PRO_COLOR_STOCK
#endif
#ifndef DEFAULT_SWITCH_PRO_BODY_COLOR
    #define DEFAULT_SWITCH_PRO_BODY_COLOR 0x333333
#endif
#ifndef DEFAULT_SWITCH_PRO_BUTTONS_COLOR
    #define DEFAULT_SWITCH_PRO_BUTTONS_COLOR 0xFFFFFF
#endif
#ifndef DEFAULT_SWITCH_PRO_LEFT_GRIP_COLOR
    #define DEFAULT_SWITCH_PRO_LEFT_GRIP_COLOR 0xEC008C
#endif
#ifndef DEFAULT_SWITCH_PRO_RIGHT_GRIP_COLOR
    #define DEFAULT_SWITCH_PRO_RIGHT_GRIP_COLOR 0x00FF00
#endif
#ifndef DEFAULT_SWITCH_PRO_JOYCON_COLOR_PRESET
    #define DEFAULT_SWITCH_PRO_JOYCON_COLOR_PRESET SWITCH_PRO_JOYCON_COLOR_GREY
#endif
#ifndef DEFAULT_SWITCH_PRO_JOYCON_LEFT_BODY_COLOR
    #define DEFAULT_SWITCH_PRO_JOYCON_LEFT_BODY_COLOR 0x0AB9E6
#endif
#ifndef DEFAULT_SWITCH_PRO_JOYCON_LEFT_BUTTONS_COLOR
    #define DEFAULT_SWITCH_PRO_JOYCON_LEFT_BUTTONS_COLOR 0x0F0F0F
#endif
#ifndef DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BODY_COLOR
    #define DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BODY_COLOR 0xFF3C28
#endif
#ifndef DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BUTTONS_COLOR
    #define DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BUTTONS_COLOR 0x0F0F0F
#endif
#ifndef DEFAULT_SWITCH2_PRO_IDENTITY
    #define DEFAULT_SWITCH2_PRO_IDENTITY SWITCH2_PRO_IDENTITY_PRO
#endif
#ifndef DEFAULT_SWITCH2_PRO_COLOR_PRESET
    #define DEFAULT_SWITCH2_PRO_COLOR_PRESET SWITCH2_PRO_COLOR_STOCK
#endif
#ifndef DEFAULT_SWITCH2_PRO_BODY_COLOR
    #define DEFAULT_SWITCH2_PRO_BODY_COLOR 0x232323
#endif
#ifndef DEFAULT_SWITCH2_PRO_BUTTONS_COLOR
    #define DEFAULT_SWITCH2_PRO_BUTTONS_COLOR 0xA0A0A0
#endif
#ifndef DEFAULT_SWITCH2_PRO_HIGHLIGHT_COLOR
    #define DEFAULT_SWITCH2_PRO_HIGHLIGHT_COLOR 0xE6E6E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_GRIP_COLOR
    #define DEFAULT_SWITCH2_PRO_GRIP_COLOR 0x323232
#endif
#ifndef DEFAULT_SWITCH2_PRO_LEFT_SHOULDER_COLOR
    #define DEFAULT_SWITCH2_PRO_LEFT_SHOULDER_COLOR 0xE6E6E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_RIGHT_SHOULDER_COLOR
    #define DEFAULT_SWITCH2_PRO_RIGHT_SHOULDER_COLOR 0xE6E6E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_STICK_COLOR
    #define DEFAULT_SWITCH2_PRO_STICK_COLOR 0x232323
#endif
#ifndef DEFAULT_SWITCH2_PRO_LEFT_RING_COLOR
    #define DEFAULT_SWITCH2_PRO_LEFT_RING_COLOR 0xE6E6E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_RIGHT_RING_COLOR
    #define DEFAULT_SWITCH2_PRO_RIGHT_RING_COLOR 0xE6E6E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_COLOR_PRESET
    #define DEFAULT_SWITCH2_PRO_JOYCON2_COLOR_PRESET SWITCH2_PRO_JOYCON2_COLOR_STOCK
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BODY_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BODY_COLOR 0x323232
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BUTTONS_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BUTTONS_COLOR 0xAAAAAA
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_ACCENT_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_ACCENT_COLOR 0x9BE1E6
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_STICK_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_STICK_COLOR 0x323232
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BODY_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BODY_COLOR 0x323232
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BUTTONS_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BUTTONS_COLOR 0xAAAAAA
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_ACCENT_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_ACCENT_COLOR 0xFF8C5F
#endif
#ifndef DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_STICK_COLOR
    #define DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_STICK_COLOR 0x323232
#endif

#ifndef DEFAULT_USB_DESC_OVERRIDE
   #define DEFAULT_USB_DESC_OVERRIDE false
#endif

#ifndef DEFAULT_USB_DESC_PRODUCT
   #define DEFAULT_USB_DESC_PRODUCT "GP2040-CE (Custom)"
#endif

#ifndef DEFAULT_USB_DESC_MANUFACTURER
   #define DEFAULT_USB_DESC_MANUFACTURER "Open Stick Community"
#endif

#ifndef DEFAULT_USB_DESC_VERSION
   #define DEFAULT_USB_DESC_VERSION "1.0"
#endif

#ifndef DEFAULT_USB_ID_OVERRIDE
   #define DEFAULT_USB_ID_OVERRIDE false
#endif

#ifndef DEFAULT_USB_VENDOR_ID
   #define DEFAULT_USB_VENDOR_ID 0x10C4
#endif

#ifndef DEFAULT_USB_PRODUCT_ID
   #define DEFAULT_USB_PRODUCT_ID 0x82C0
#endif

#ifndef MINI_MENU_GAMEPAD_INPUT
   #define MINI_MENU_GAMEPAD_INPUT 0
#endif

#ifndef DEFAULT_KEYBOARD_INTERFACE_ENABLED
   #define DEFAULT_KEYBOARD_INTERFACE_ENABLED 0
#endif

#ifndef DEFAULT_KEYBOARD_INTERFACE_XINPUT_MODE
   #define DEFAULT_KEYBOARD_INTERFACE_XINPUT_MODE KEYBOARD_INTERFACE_XINPUT_MODE_AUTO
#endif

// Buttons the keyboard interface sends as keys, E1-E12 by default
#ifndef DEFAULT_KEYBOARD_BUTTON_MASK
   #define DEFAULT_KEYBOARD_BUTTON_MASK (GAMEPAD_MASK_E1 | GAMEPAD_MASK_E2 | GAMEPAD_MASK_E3 | GAMEPAD_MASK_E4 | \
       GAMEPAD_MASK_E5 | GAMEPAD_MASK_E6 | GAMEPAD_MASK_E7 | GAMEPAD_MASK_E8 | GAMEPAD_MASK_E9 | GAMEPAD_MASK_E10 | \
       GAMEPAD_MASK_E11 | GAMEPAD_MASK_E12)
#endif

#ifndef GPIO_INVERTED_PIN_MASK
    #define GPIO_INVERTED_PIN_MASK 0
#endif

#ifndef GPIO_PIN_00
    #define GPIO_PIN_00 GpioAction::NONE
#endif
#ifndef GPIO_PIN_01
    #define GPIO_PIN_01 GpioAction::NONE
#endif
#ifndef GPIO_PIN_02
    #define GPIO_PIN_02 GpioAction::NONE
#endif
#ifndef GPIO_PIN_03
    #define GPIO_PIN_03 GpioAction::NONE
#endif
#ifndef GPIO_PIN_04
    #define GPIO_PIN_04 GpioAction::NONE
#endif
#ifndef GPIO_PIN_05
    #define GPIO_PIN_05 GpioAction::NONE
#endif
#ifndef GPIO_PIN_06
    #define GPIO_PIN_06 GpioAction::NONE
#endif
#ifndef GPIO_PIN_07
    #define GPIO_PIN_07 GpioAction::NONE
#endif
#ifndef GPIO_PIN_08
    #define GPIO_PIN_08 GpioAction::NONE
#endif
#ifndef GPIO_PIN_09
    #define GPIO_PIN_09 GpioAction::NONE
#endif
#ifndef GPIO_PIN_10
    #define GPIO_PIN_10 GpioAction::NONE
#endif
#ifndef GPIO_PIN_11
    #define GPIO_PIN_11 GpioAction::NONE
#endif
#ifndef GPIO_PIN_12
    #define GPIO_PIN_12 GpioAction::NONE
#endif
#ifndef GPIO_PIN_13
    #define GPIO_PIN_13 GpioAction::NONE
#endif
#ifndef GPIO_PIN_14
    #define GPIO_PIN_14 GpioAction::NONE
#endif
#ifndef GPIO_PIN_15
    #define GPIO_PIN_15 GpioAction::NONE
#endif
#ifndef GPIO_PIN_16
    #define GPIO_PIN_16 GpioAction::NONE
#endif
#ifndef GPIO_PIN_17
    #define GPIO_PIN_17 GpioAction::NONE
#endif
#ifndef GPIO_PIN_18
    #define GPIO_PIN_18 GpioAction::NONE
#endif
#ifndef GPIO_PIN_19
    #define GPIO_PIN_19 GpioAction::NONE
#endif
#ifndef GPIO_PIN_20
    #define GPIO_PIN_20 GpioAction::NONE
#endif
#ifndef GPIO_PIN_21
    #define GPIO_PIN_21 GpioAction::NONE
#endif
#ifndef GPIO_PIN_22
    #define GPIO_PIN_22 GpioAction::NONE
#endif
#ifndef GPIO_PIN_23
    #define GPIO_PIN_23 GpioAction::NONE
#endif
#ifndef GPIO_PIN_24
    #define GPIO_PIN_24 GpioAction::NONE
#endif
#ifndef GPIO_PIN_25
    #define GPIO_PIN_25 GpioAction::NONE
#endif
#ifndef GPIO_PIN_26
    #define GPIO_PIN_26 GpioAction::NONE
#endif
#ifndef GPIO_PIN_27
    #define GPIO_PIN_27 GpioAction::NONE
#endif
#ifndef GPIO_PIN_28
    #define GPIO_PIN_28 GpioAction::NONE
#endif
#ifndef GPIO_PIN_29
    #define GPIO_PIN_29 GpioAction::NONE
#endif
#ifndef GPIO_PIN_30
    #define GPIO_PIN_30 GpioAction::NONE
#endif
#ifndef GPIO_PIN_31
    #define GPIO_PIN_31 GpioAction::NONE
#endif
#ifndef GPIO_PIN_32
    #define GPIO_PIN_32 GpioAction::NONE
#endif
#ifndef GPIO_PIN_33
    #define GPIO_PIN_33 GpioAction::NONE
#endif
#ifndef GPIO_PIN_34
    #define GPIO_PIN_34 GpioAction::NONE
#endif
#ifndef GPIO_PIN_35
    #define GPIO_PIN_35 GpioAction::NONE
#endif
#ifndef GPIO_PIN_36
    #define GPIO_PIN_36 GpioAction::NONE
#endif
#ifndef GPIO_PIN_37
    #define GPIO_PIN_37 GpioAction::NONE
#endif
#ifndef GPIO_PIN_38
    #define GPIO_PIN_38 GpioAction::NONE
#endif
#ifndef GPIO_PIN_39
    #define GPIO_PIN_39 GpioAction::NONE
#endif
#ifndef GPIO_PIN_40
    #define GPIO_PIN_40 GpioAction::NONE
#endif
#ifndef GPIO_PIN_41
    #define GPIO_PIN_41 GpioAction::NONE
#endif
#ifndef GPIO_PIN_42
    #define GPIO_PIN_42 GpioAction::NONE
#endif
#ifndef GPIO_PIN_43
    #define GPIO_PIN_43 GpioAction::NONE
#endif
#ifndef GPIO_PIN_44
    #define GPIO_PIN_44 GpioAction::NONE
#endif
#ifndef GPIO_PIN_45
    #define GPIO_PIN_45 GpioAction::NONE
#endif
#ifndef GPIO_PIN_46
    #define GPIO_PIN_46 GpioAction::NONE
#endif
#ifndef GPIO_PIN_47
    #define GPIO_PIN_47 GpioAction::NONE
#endif

#define MAX_PROFILES (uint8_t)6

// -----------------------------------------------------
// Migration leftovers
// -----------------------------------------------------

#ifndef EXTRA_BUTTON_PIN
    #define EXTRA_BUTTON_PIN -1
#endif
#ifndef EXTRA_BUTTON_MASK
    #define EXTRA_BUTTON_MASK 0
#endif

void ConfigUtils::initUnsetPropertiesWithDefaults(Config& config)
{
    const uint8_t emptyByteArray[0] = {};

    INIT_UNSET_PROPERTY_STR(config, boardVersion, GP2040VERSION);
    INIT_UNSET_PROPERTY_STR(config, boardConfig, GP2040_BOARDCONFIG);

    if (!config.has_switchIdentitySeed) {
        for (size_t i = 0; i < sizeof(config.switchIdentitySeed.bytes); i++)
            config.switchIdentitySeed.bytes[i] = get_rand_32() & 0xFF;
        config.switchIdentitySeed.size = sizeof(config.switchIdentitySeed.bytes);
        config.has_switchIdentitySeed = true;
    }

    // gamepadOptions
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputMode, DEFAULT_INPUT_MODE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, dpadMode, DEFAULT_DPAD_MODE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, socdMode, DEFAULT_SOCD_MODE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, advancedSOCDEnabled, !!ADVANCED_SOCD_ENABLED);
    const bool socdSlotEnabled[ADVANCED_SOCD_SLOT_COUNT] = {
        !!ADVANCED_SOCD_1_ENABLED, !!ADVANCED_SOCD_2_ENABLED, !!ADVANCED_SOCD_3_ENABLED, !!ADVANCED_SOCD_4_ENABLED };
    const SOCDAxisMode socdSlotUpDown[ADVANCED_SOCD_SLOT_COUNT] = {
        ADVANCED_SOCD_1_UP_DOWN, ADVANCED_SOCD_2_UP_DOWN, ADVANCED_SOCD_3_UP_DOWN, ADVANCED_SOCD_4_UP_DOWN };
    const SOCDAxisMode socdSlotLeftRight[ADVANCED_SOCD_SLOT_COUNT] = {
        ADVANCED_SOCD_1_LEFT_RIGHT, ADVANCED_SOCD_2_LEFT_RIGHT, ADVANCED_SOCD_3_LEFT_RIGHT, ADVANCED_SOCD_4_LEFT_RIGHT };
    const char* socdSlotName[ADVANCED_SOCD_SLOT_COUNT] = {
        ADVANCED_SOCD_1_NAME, ADVANCED_SOCD_2_NAME, ADVANCED_SOCD_3_NAME, ADVANCED_SOCD_4_NAME };
    for (uint8_t socdSlotIndex = 0; socdSlotIndex < ADVANCED_SOCD_SLOT_COUNT; socdSlotIndex++) {
        AdvancedSOCDSlot& socdSlot = config.gamepadOptions.advancedSOCDSlots[socdSlotIndex];
        INIT_UNSET_PROPERTY(socdSlot, enabled, socdSlotEnabled[socdSlotIndex]);
        INIT_UNSET_PROPERTY(socdSlot, upDownMode, socdSlotUpDown[socdSlotIndex]);
        INIT_UNSET_PROPERTY(socdSlot, leftRightMode, socdSlotLeftRight[socdSlotIndex]);
        INIT_UNSET_PROPERTY_STR(socdSlot, name, socdSlotName[socdSlotIndex]);
    }
    config.gamepadOptions.advancedSOCDSlots_count = ADVANCED_SOCD_SLOT_COUNT;
    INIT_UNSET_PROPERTY(config.gamepadOptions, invertXAxis, false);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchTpShareForDs4, false);
    INIT_UNSET_PROPERTY(config.gamepadOptions, lockHotkeys, DEFAULT_LOCK_HOTKEYS);
    INIT_UNSET_PROPERTY(config.gamepadOptions, fourWayMode, false);
    INIT_UNSET_PROPERTY(config.gamepadOptions, profileNumber, 1);
    INIT_UNSET_PROPERTY(config.gamepadOptions, ps4ControllerType, DEFAULT_PS4CONTROLLER_TYPE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, debounceDelay, DEFAULT_DEBOUNCE_DELAY);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeB1, DEFAULT_INPUT_MODE_B1);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeB2, DEFAULT_INPUT_MODE_B2);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeB3, DEFAULT_INPUT_MODE_B3);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeB4, DEFAULT_INPUT_MODE_B4);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeL1, DEFAULT_INPUT_MODE_L1);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeL2, DEFAULT_INPUT_MODE_L2);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeR1, DEFAULT_INPUT_MODE_R1);
    INIT_UNSET_PROPERTY(config.gamepadOptions, inputModeR2, DEFAULT_INPUT_MODE_R2);

    // The old P5General mode (INPUT_MODE_P5GENERAL = 16), now part of PS5
    if (config.gamepadOptions.inputMode == 16)
        config.gamepadOptions.inputMode = INPUT_MODE_PS5;
    int32_t* bootModes[8] = { &config.gamepadOptions.inputModeB1, &config.gamepadOptions.inputModeB2,
        &config.gamepadOptions.inputModeB3, &config.gamepadOptions.inputModeB4,
        &config.gamepadOptions.inputModeL1, &config.gamepadOptions.inputModeL2,
        &config.gamepadOptions.inputModeR1, &config.gamepadOptions.inputModeR2 };
    for (uint8_t i = 0; i < 8; i++) {
        if (*bootModes[i] == 16)
            *bootModes[i] = INPUT_MODE_PS5;
    }
    for (uint8_t i = 0; i < config.bootModeOptions.inputModeMappings_count; i++) {
        if (config.bootModeOptions.inputModeMappings[i].inputMode == 16)
            config.bootModeOptions.inputModeMappings[i].inputMode = INPUT_MODE_PS5;
    }

    INIT_UNSET_PROPERTY(config.gamepadOptions, ps4AuthType, DEFAULT_PS4AUTHENTICATION_TYPE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, ps5AuthType, DEFAULT_PS5AUTHENTICATION_TYPE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, xinputAuthType, DEFAULT_XINPUTAUTHENTICATION_TYPE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, ps4ControllerIDMode, DEFAULT_PS4_ID_MODE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProControllerType, DEFAULT_SWITCH_PRO_CONTROLLER_TYPE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProColorPreset, DEFAULT_SWITCH_PRO_COLOR_PRESET);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProBodyColor, DEFAULT_SWITCH_PRO_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProButtonsColor, DEFAULT_SWITCH_PRO_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProLeftGripColor, DEFAULT_SWITCH_PRO_LEFT_GRIP_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProRightGripColor, DEFAULT_SWITCH_PRO_RIGHT_GRIP_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProJoyConColorPreset, DEFAULT_SWITCH_PRO_JOYCON_COLOR_PRESET);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProJoyConLeftBodyColor, DEFAULT_SWITCH_PRO_JOYCON_LEFT_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProJoyConLeftButtonsColor, DEFAULT_SWITCH_PRO_JOYCON_LEFT_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProJoyConRightBodyColor, DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switchProJoyConRightButtonsColor, DEFAULT_SWITCH_PRO_JOYCON_RIGHT_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProIdentity, DEFAULT_SWITCH2_PRO_IDENTITY);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProColorPreset, DEFAULT_SWITCH2_PRO_COLOR_PRESET);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProBodyColor, DEFAULT_SWITCH2_PRO_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProButtonsColor, DEFAULT_SWITCH2_PRO_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProHighlightColor, DEFAULT_SWITCH2_PRO_HIGHLIGHT_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProGripColor, DEFAULT_SWITCH2_PRO_GRIP_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProLeftShoulderColor, DEFAULT_SWITCH2_PRO_LEFT_SHOULDER_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProRightShoulderColor, DEFAULT_SWITCH2_PRO_RIGHT_SHOULDER_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProStickColor, DEFAULT_SWITCH2_PRO_STICK_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProLeftRingColor, DEFAULT_SWITCH2_PRO_LEFT_RING_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProRightRingColor, DEFAULT_SWITCH2_PRO_RIGHT_RING_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2ColorPreset, DEFAULT_SWITCH2_PRO_JOYCON2_COLOR_PRESET);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2LeftBodyColor, DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2LeftButtonsColor, DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2LeftAccentColor, DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_ACCENT_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2LeftStickColor, DEFAULT_SWITCH2_PRO_JOYCON2_LEFT_STICK_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2RightBodyColor, DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BODY_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2RightButtonsColor, DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_BUTTONS_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2RightAccentColor, DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_ACCENT_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, switch2ProJoyCon2RightStickColor, DEFAULT_SWITCH2_PRO_JOYCON2_RIGHT_STICK_COLOR);
    INIT_UNSET_PROPERTY(config.gamepadOptions, genericDpadMode, DEFAULT_GENERIC_DPAD_MODE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, usbDescOverride, DEFAULT_USB_DESC_OVERRIDE);
    INIT_UNSET_PROPERTY_STR(config.gamepadOptions, usbDescProduct, DEFAULT_USB_DESC_PRODUCT);
    INIT_UNSET_PROPERTY_STR(config.gamepadOptions, usbDescManufacturer, DEFAULT_USB_DESC_MANUFACTURER);
    INIT_UNSET_PROPERTY_STR(config.gamepadOptions, usbDescVersion, DEFAULT_USB_DESC_VERSION);
    INIT_UNSET_PROPERTY(config.gamepadOptions, usbOverrideID, DEFAULT_USB_ID_OVERRIDE);
    INIT_UNSET_PROPERTY(config.gamepadOptions, usbVendorID, DEFAULT_USB_VENDOR_ID);
    INIT_UNSET_PROPERTY(config.gamepadOptions, usbProductID, DEFAULT_USB_PRODUCT_ID);
    INIT_UNSET_PROPERTY(config.gamepadOptions, miniMenuGamepadInput, MINI_MENU_GAMEPAD_INPUT);
    INIT_UNSET_PROPERTY(config.gamepadOptions, keyboardInterfaceEnabled, !!DEFAULT_KEYBOARD_INTERFACE_ENABLED);
    INIT_UNSET_PROPERTY(config.gamepadOptions, keyboardInterfaceXInputMode, DEFAULT_KEYBOARD_INTERFACE_XINPUT_MODE);

    // hotkeyOptions
    HotkeyOptions& hotkeyOptions = config.hotkeyOptions;
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey01, auxMask, HOTKEY_01_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey01, buttonsMask, HOTKEY_01_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey01, dpadMask, HOTKEY_01_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey01, action, GamepadHotkey(HOTKEY_01_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey02, auxMask, HOTKEY_02_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey02, buttonsMask, HOTKEY_02_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey02, dpadMask, HOTKEY_02_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey02, action, GamepadHotkey(HOTKEY_02_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey03, auxMask, HOTKEY_03_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey03, buttonsMask, HOTKEY_03_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey03, dpadMask, HOTKEY_03_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey03, action, GamepadHotkey(HOTKEY_03_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey04, auxMask, HOTKEY_04_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey04, buttonsMask, HOTKEY_04_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey04, dpadMask, HOTKEY_04_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey04, action, GamepadHotkey(HOTKEY_04_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey05, auxMask, HOTKEY_05_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey05, buttonsMask, HOTKEY_05_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey05, dpadMask, HOTKEY_05_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey05, action, GamepadHotkey(HOTKEY_05_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey06, auxMask, HOTKEY_06_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey06, buttonsMask, HOTKEY_06_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey06, dpadMask, HOTKEY_06_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey06, action, GamepadHotkey(HOTKEY_06_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey07, auxMask, HOTKEY_07_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey07, buttonsMask, HOTKEY_07_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey07, dpadMask, HOTKEY_07_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey07, action, GamepadHotkey(HOTKEY_07_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey08, auxMask, HOTKEY_08_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey08, buttonsMask, HOTKEY_08_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey08, dpadMask, HOTKEY_08_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey08, action, GamepadHotkey(HOTKEY_08_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey09, auxMask, HOTKEY_09_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey09, buttonsMask, HOTKEY_09_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey09, dpadMask, HOTKEY_09_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey09, action, GamepadHotkey(HOTKEY_09_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey10, auxMask, HOTKEY_10_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey10, buttonsMask, HOTKEY_10_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey10, dpadMask, HOTKEY_10_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey10, action, GamepadHotkey(HOTKEY_10_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey11, auxMask, HOTKEY_11_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey11, buttonsMask, HOTKEY_11_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey11, dpadMask, HOTKEY_11_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey11, action, GamepadHotkey(HOTKEY_11_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey12, auxMask, HOTKEY_12_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey12, buttonsMask, HOTKEY_12_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey12, dpadMask, HOTKEY_12_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey12, action, GamepadHotkey(HOTKEY_12_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey13, auxMask, HOTKEY_13_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey13, buttonsMask, HOTKEY_13_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey13, dpadMask, HOTKEY_13_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey13, action, GamepadHotkey(HOTKEY_13_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey14, auxMask, HOTKEY_14_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey14, buttonsMask, HOTKEY_14_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey14, dpadMask, HOTKEY_14_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey14, action, GamepadHotkey(HOTKEY_14_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey15, auxMask, HOTKEY_15_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey15, buttonsMask, HOTKEY_15_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey15, dpadMask, HOTKEY_15_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey15, action, GamepadHotkey(HOTKEY_15_ACTION));
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey16, auxMask, HOTKEY_16_AUX_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey16, buttonsMask, HOTKEY_16_BUTTONS_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey16, dpadMask, HOTKEY_16_DPAD_MASK);
    INIT_UNSET_PROPERTY(hotkeyOptions.hotkey16, action, GamepadHotkey(HOTKEY_16_ACTION));

    // forcedSetupMode
    INIT_UNSET_PROPERTY(config.forcedSetupOptions, mode, DEFAULT_FORCED_SETUP_MODE);

    // keyboardMapping
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyDpadUp, KEY_DPAD_UP);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyDpadDown, KEY_DPAD_DOWN);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyDpadRight, KEY_DPAD_RIGHT);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyDpadLeft, KEY_DPAD_LEFT);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonB1, KEY_BUTTON_B1);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonB2, KEY_BUTTON_B2);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonR2, KEY_BUTTON_R2);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonL2, KEY_BUTTON_L2);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonB3, KEY_BUTTON_B3);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonB4, KEY_BUTTON_B4);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonR1, KEY_BUTTON_R1);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonL1, KEY_BUTTON_L1);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonS1, KEY_BUTTON_S1);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonS2, KEY_BUTTON_S2);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonL3, KEY_BUTTON_L3);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonR3, KEY_BUTTON_R3);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonA1, KEY_BUTTON_A1);
    INIT_UNSET_PROPERTY(config.keyboardMapping, keyButtonA2, KEY_BUTTON_A2);

    const auto initPinInversion = [](GpioMappings& mappings) {
        if (mappings.has_pinInversionEnabled)
            return;
        const uint64_t invertedPinMask = GPIO_INVERTED_PIN_MASK;
        mappings.pinInversionEnabled = invertedPinMask != 0;
        mappings.has_pinInversionEnabled = true;
        ConfigUtils::clearInvertedPins(mappings);
        for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
            if (invertedPinMask & (uint64_t{1} << pin))
                ConfigUtils::setPinInverted(mappings, pin, true);
        }
    };
    initPinInversion(config.gpioMappings);
    INIT_UNSET_PROPERTY(config.gpioMappings, socdModeOverride, false);
    INIT_UNSET_PROPERTY(config.gpioMappings, socdMode, DEFAULT_SOCD_MODE);
    INIT_UNSET_PROPERTY(config.gpioMappings, keyboardButtonMask, DEFAULT_KEYBOARD_BUTTON_MASK);

    for (GpioMappings& profile : config.profileOptions.gpioMappingsSets) {
        if (!profile.has_keyboardMapping) {
            profile.keyboardMapping = config.keyboardMapping;
            profile.has_keyboardMapping = true;
        }
        if (!profile.has_keyboardButtonMask) {
            profile.keyboardButtonMask = config.gpioMappings.keyboardButtonMask;
            profile.has_keyboardButtonMask = true;
        }
        initPinInversion(profile);
        INIT_UNSET_PROPERTY(profile, socdModeOverride, false);
        INIT_UNSET_PROPERTY(profile, socdMode, DEFAULT_SOCD_MODE);
    }

    // displayOptions
    INIT_UNSET_PROPERTY(config.displayOptions, enabled, !!HAS_I2C_DISPLAY);
    INIT_UNSET_PROPERTY(config.displayOptions, deprecatedI2cBlock, (DISPLAY_I2C_BLOCK == i2c0) ? 0 : 1);
    INIT_UNSET_PROPERTY(config.displayOptions, deprecatedI2cSDAPin, -1);
    INIT_UNSET_PROPERTY(config.displayOptions, deprecatedI2cSCLPin, -1);
    INIT_UNSET_PROPERTY(config.displayOptions, deprecatedI2cAddress, DISPLAY_I2C_ADDR);
    INIT_UNSET_PROPERTY(config.displayOptions, deprecatedI2cSpeed, I2C_SPEED);
    INIT_UNSET_PROPERTY(config.displayOptions, buttonLayout, BUTTON_LAYOUT);
    INIT_UNSET_PROPERTY(config.displayOptions, buttonLayoutRight, BUTTON_LAYOUT_RIGHT);

    // If the stored layout is a board-defined ALT not compiled into the flashed board configuration, reset to board default
    if (config.displayOptions.buttonLayout >= BUTTON_LAYOUT_BOARD_DEFINED_ALT0_A &&
        config.displayOptions.buttonLayout <= BUTTON_LAYOUT_BOARD_DEFINED_ALT7_A &&
        LayoutManager::getInstance().getLeftLayout((ButtonLayout)config.displayOptions.buttonLayout).empty()) {
        config.displayOptions.buttonLayout = BUTTON_LAYOUT;
        }

    if (config.displayOptions.buttonLayoutRight >= BUTTON_LAYOUT_BOARD_DEFINED_ALT0_B &&
        config.displayOptions.buttonLayoutRight <= BUTTON_LAYOUT_BOARD_DEFINED_ALT7_B &&
        LayoutManager::getInstance().getRightLayout((ButtonLayout)config.displayOptions.buttonLayoutRight).empty()) {
        config.displayOptions.buttonLayoutRight = BUTTON_LAYOUT_RIGHT;
        }

    // The old Custom layouts (BUTTON_LAYOUT_CUSTOMA = 12, BUTTON_LAYOUT_CUSTOMB = 16)
    if (config.displayOptions.buttonLayout == 12)
        config.displayOptions.buttonLayout = BUTTON_LAYOUT;
    if (config.displayOptions.buttonLayoutRight == 16)
        config.displayOptions.buttonLayoutRight = BUTTON_LAYOUT_RIGHT;

    INIT_UNSET_PROPERTY(config.displayOptions, turnOffWhenSuspended, DISPLAY_TURN_OFF_WHEN_SUSPENDED);
    INIT_UNSET_PROPERTY(config.displayOptions, inputMode, DISPLAY_INPUT_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, turboMode, DISPLAY_TURBO_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, dpadMode, DISPLAY_DPAD_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, socdMode, DISPLAY_SOCD_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, macroMode, DISPLAY_MACRO_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, profileMode, DISPLAY_PROFILE_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, inputHistoryEnabled, !!INPUT_HISTORY_ENABLED);
    INIT_UNSET_PROPERTY(config.displayOptions, inputHistoryLength, INPUT_HISTORY_LENGTH);
    INIT_UNSET_PROPERTY(config.displayOptions, inputHistoryCol, INPUT_HISTORY_COL);
    INIT_UNSET_PROPERTY(config.displayOptions, inputHistoryRow, INPUT_HISTORY_ROW);

    INIT_UNSET_PROPERTY(config.displayOptions, splashMode, SPLASH_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, splashChoice, SPLASH_CHOICE);
    INIT_UNSET_PROPERTY(config.displayOptions, splashDuration, SPLASH_DURATION);
	const unsigned char defaultSplash[] = { DEFAULT_SPLASH };
    INIT_UNSET_PROPERTY_BYTES(config.displayOptions, splashImage, defaultSplash);
    INIT_UNSET_PROPERTY(config.displayOptions, splashTextEnabled, !!SPLASH_TEXT_ENABLED);
    INIT_UNSET_PROPERTY(config.displayOptions, splashTextDuration, SPLASH_TEXT_DURATION);
    INIT_UNSET_PROPERTY(config.displayOptions, splashTextFirst, !!SPLASH_TEXT_FIRST);
    INIT_UNSET_PROPERTY(config.displayOptions, splashTextLineCount, SPLASH_TEXT_LINE_COUNT);
    INIT_UNSET_PROPERTY_STR(config.displayOptions, splashTextLine1, SPLASH_TEXT_LINE1);
    INIT_UNSET_PROPERTY_STR(config.displayOptions, splashTextLine2, SPLASH_TEXT_LINE2);
    INIT_UNSET_PROPERTY_STR(config.displayOptions, splashTextLine3, SPLASH_TEXT_LINE3);

    if (!config.displayOptions.has_customLayoutA || config.displayOptions.customLayoutA.size == 0) {
        LayoutManager::getInstance().encodeCustomDefined(config.displayOptions.customLayoutA.bytes, config.displayOptions.customLayoutA.size,
            sizeof(config.displayOptions.customLayoutA.bytes), LayoutManager::getInstance().getLeftLayout(BUTTON_LAYOUT));
        config.displayOptions.has_customLayoutA = true;
    }
    if (!config.displayOptions.has_customLayoutB || config.displayOptions.customLayoutB.size == 0) {
        LayoutManager::getInstance().encodeCustomDefined(config.displayOptions.customLayoutB.bytes, config.displayOptions.customLayoutB.size,
            sizeof(config.displayOptions.customLayoutB.bytes), LayoutManager::getInstance().getRightLayout(BUTTON_LAYOUT_RIGHT));
        config.displayOptions.has_customLayoutB = true;
    }
    INIT_UNSET_PROPERTY(config.displayOptions, size, DISPLAY_SIZE);
    INIT_UNSET_PROPERTY(config.displayOptions, flip, DISPLAY_FLIP);
    INIT_UNSET_PROPERTY(config.displayOptions, invert, !!DISPLAY_INVERT);
    INIT_UNSET_PROPERTY(config.displayOptions, displaySaverTimeout, DISPLAY_SAVER_TIMEOUT);
    INIT_UNSET_PROPERTY(config.displayOptions, displaySaverMode, DISPLAY_SAVER_MODE);
    INIT_UNSET_PROPERTY(config.displayOptions, buttonLayoutOrientation, DISPLAY_LAYOUT_ORIENTATION);
    INIT_UNSET_PROPERTY(config.displayOptions, contrast, DISPLAY_CONTRAST);

    // peripheralOptions
    PeripheralOptions& peripheralOptions = config.peripheralOptions;
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C0, enabled, (!!I2C0_ENABLED));
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C0, sda, (!!I2C0_ENABLED) ? I2C0_PIN_SDA : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C0, scl, (!!I2C0_ENABLED) ? I2C0_PIN_SCL : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C0, speed, I2C0_SPEED);
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C1, enabled, (!!I2C1_ENABLED));
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C1, sda, (!!I2C1_ENABLED) ? I2C1_PIN_SDA : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C1, scl, (!!I2C1_ENABLED) ? I2C1_PIN_SCL : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockI2C1, speed, I2C1_SPEED);

    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI0, enabled, (!!SPI0_ENABLED));
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI0, rx, (!!SPI0_ENABLED) ?  SPI0_PIN_RX : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI0, cs, (!!SPI0_ENABLED) ?  SPI0_PIN_CS : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI0, sck, (!!SPI0_ENABLED) ? SPI0_PIN_SCK : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI0, tx, (!!SPI0_ENABLED) ?  SPI0_PIN_TX : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI1, enabled, (!!SPI1_ENABLED));
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI1, rx, (!!SPI1_ENABLED) ?  SPI1_PIN_RX : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI1, cs, (!!SPI1_ENABLED) ?  SPI1_PIN_CS : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI1, sck, (!!SPI1_ENABLED) ? SPI1_PIN_SCK : -1);
    INIT_UNSET_PROPERTY(peripheralOptions.blockSPI1, tx, (!!SPI1_ENABLED) ?  SPI1_PIN_TX : -1);

    INIT_UNSET_PROPERTY(peripheralOptions.blockUSB0, enabled, USB_PERIPHERAL_ENABLED);
    INIT_UNSET_PROPERTY(peripheralOptions.blockUSB0, dp, USB_PERIPHERAL_PIN_DPLUS);
    INIT_UNSET_PROPERTY(peripheralOptions.blockUSB0, order, USB_PERIPHERAL_PIN_ORDER);
    INIT_UNSET_PROPERTY(peripheralOptions.blockUSB0, enable5v, USB_PERIPHERAL_PIN_5V);
    INIT_UNSET_PROPERTY(peripheralOptions.blockUSB0, disablePulldowns, USB_HOST_DISABLE_PULLDOWNS);

    // ledOptions
    INIT_UNSET_PROPERTY(config.ledOptions, dataPin, BOARD_LEDS_PIN);
    INIT_UNSET_PROPERTY(config.ledOptions, ledFormat, static_cast<LEDFormat_Proto>(LED_FORMAT));
    INIT_UNSET_PROPERTY(config.ledOptions, ledLayout, BUTTON_LAYOUT);
    INIT_UNSET_PROPERTY(config.ledOptions, ledsPerButton, LEDS_PER_PIXEL);
    INIT_UNSET_PROPERTY(config.ledOptions, brightnessMaximum, LED_BRIGHTNESS_MAXIMUM);
    INIT_UNSET_PROPERTY(config.ledOptions, turnOffWhenSuspended, LEDS_TURN_OFF_WHEN_SUSPENDED);

    INIT_UNSET_PROPERTY(config.ledOptions, indexUp, LEDS_DPAD_UP);
    INIT_UNSET_PROPERTY(config.ledOptions, indexDown, LEDS_DPAD_DOWN);
    INIT_UNSET_PROPERTY(config.ledOptions, indexLeft, LEDS_DPAD_LEFT);
    INIT_UNSET_PROPERTY(config.ledOptions, indexRight, LEDS_DPAD_RIGHT);
    INIT_UNSET_PROPERTY(config.ledOptions, indexB1, LEDS_BUTTON_B1);
    INIT_UNSET_PROPERTY(config.ledOptions, indexB2, LEDS_BUTTON_B2);
    INIT_UNSET_PROPERTY(config.ledOptions, indexB3, LEDS_BUTTON_B3);
    INIT_UNSET_PROPERTY(config.ledOptions, indexB4, LEDS_BUTTON_B4);
    INIT_UNSET_PROPERTY(config.ledOptions, indexL1, LEDS_BUTTON_L1);
    INIT_UNSET_PROPERTY(config.ledOptions, indexR1, LEDS_BUTTON_R1);
    INIT_UNSET_PROPERTY(config.ledOptions, indexL2, LEDS_BUTTON_L2);
    INIT_UNSET_PROPERTY(config.ledOptions, indexR2, LEDS_BUTTON_R2);
    INIT_UNSET_PROPERTY(config.ledOptions, indexS1, LEDS_BUTTON_S1);
    INIT_UNSET_PROPERTY(config.ledOptions, indexS2, LEDS_BUTTON_S2);
    INIT_UNSET_PROPERTY(config.ledOptions, indexL3, LEDS_BUTTON_L3);
    INIT_UNSET_PROPERTY(config.ledOptions, indexR3, LEDS_BUTTON_R3);
    INIT_UNSET_PROPERTY(config.ledOptions, indexA1, LEDS_BUTTON_A1);
    INIT_UNSET_PROPERTY(config.ledOptions, indexA2, LEDS_BUTTON_A2);

    INIT_UNSET_PROPERTY(config.ledOptions, pledType, PLED_TYPE);
    INIT_UNSET_PROPERTY(config.ledOptions, pledPin1, PLED1_PIN);
    INIT_UNSET_PROPERTY(config.ledOptions, pledPin2, PLED2_PIN);
    INIT_UNSET_PROPERTY(config.ledOptions, pledPin3, PLED3_PIN);
    INIT_UNSET_PROPERTY(config.ledOptions, pledPin4, PLED4_PIN);
    // lightEntries
    INIT_UNSET_PROPERTY(config.ledOptions, lightClusterDataInitialised, false);

    // animationOptions
    AnimationStation& AnimStation = AnimationStation::getInstance();
    int brightSteps = AnimStation.getBrightnessSteps(); //cache locally to avoid false positive compiler warning
    if(LEDS_BRIGHTNESS >= 0 && LEDS_BRIGHTNESS <= brightSteps) {
        INIT_UNSET_PROPERTY(config.animationOptions, brightness, LEDS_BRIGHTNESS);
    } else {
        INIT_UNSET_PROPERTY(config.animationOptions, brightness, AnimStation.getBrightnessSteps());
    }
    INIT_UNSET_PROPERTY(config.animationOptions, baseProfileIndex, 0);
    INIT_UNSET_PROPERTY(config.animationOptions, autoDisableTime, LEDS_AUTO_DISABLE_TIME);

    // Fresh Install, profiles are not set
    if ( config.animationOptions.profiles_count == 0 ) {
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], bEnabled, LEDS_PROFILE0_ENABLED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], basePressedCycleTime, LEDS_PROFILE0_PRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], baseCycleTime, LEDS_PROFILE0_NONPRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], baseCaseCycleTime, LEDS_PROFILE0_CASE_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], nonPressedSpecialColor, LEDS_PROFILE0_SPECIAL_COLOR_NONPRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], pressedSpecialColor, LEDS_PROFILE0_SPECIAL_COLOR_PRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], caseSpecialColor, LEDS_PROFILE0_SPECIAL_COLOR_CASE.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], bNonPressedSpecialColorIsRainbow, LEDS_PROFILE0_SPECIAL_COLOR_IS_RAINBOW_NONPRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], bPressedSpecialColorIsRainbow, LEDS_PROFILE0_SPECIAL_COLOR_IS_RAINBOW_PRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], bCaseSpecialColorIsRainbow, LEDS_PROFILE0_SPECIAL_COLOR_IS_RAINBOW_CASE);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], effectContextParam,  (LEDS_PROFILE0_CONTEXT_PARAM_NONPRESSED & 0xFF) | 
                                                                                    ((LEDS_PROFILE0_CONTEXT_PARAM_PRESSED & 0xFF)<<8) |
                                                                                    ((LEDS_PROFILE0_CONTEXT_PARAM_CASE & 0xFF)<<16));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], baseNonPressedEffect, LEDS_PROFILE0_BASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], basePressedEffect, LEDS_PROFILE0_PRESSED_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], baseCaseEffect, LEDS_PROFILE0_CASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[0], bUseCaseLightsInPressedAnimations, LEDS_PROFILE0_USE_CASE_IN_PRESSED);
        unsigned char localBuffer[NUM_BANK0_GPIOS];
        memset(localBuffer, LEDS_PROFILE0_STATIC_COLOR_UNPRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[0], notPressedStaticColors, localBuffer);
        memset(localBuffer, LEDS_PROFILE0_STATIC_COLOR_PRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[0], pressedStaticColors, localBuffer);
        unsigned char localCaseBuffer[MAX_NON_BUTTON_LIGHT_COLOR_INDEXES];
        memset(localCaseBuffer, LEDS_PROFILE0_STATIC_COLOR_CASE, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[0], nonButtonStaticColors, localCaseBuffer);

        // Set LED Profile 1
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], bEnabled, LEDS_PROFILE1_ENABLED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], basePressedCycleTime, LEDS_PROFILE1_PRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], baseCycleTime, LEDS_PROFILE1_NONPRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], baseCaseCycleTime, LEDS_PROFILE1_CASE_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], nonPressedSpecialColor, LEDS_PROFILE1_SPECIAL_COLOR_NONPRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], pressedSpecialColor, LEDS_PROFILE1_SPECIAL_COLOR_PRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], caseSpecialColor, LEDS_PROFILE1_SPECIAL_COLOR_CASE.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], bNonPressedSpecialColorIsRainbow, LEDS_PROFILE1_SPECIAL_COLOR_IS_RAINBOW_NONPRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], bPressedSpecialColorIsRainbow, LEDS_PROFILE1_SPECIAL_COLOR_IS_RAINBOW_PRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], bCaseSpecialColorIsRainbow, LEDS_PROFILE1_SPECIAL_COLOR_IS_RAINBOW_CASE);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], effectContextParam,  (LEDS_PROFILE1_CONTEXT_PARAM_NONPRESSED & 0xFF) | 
                                                                                    ((LEDS_PROFILE1_CONTEXT_PARAM_PRESSED & 0xFF)<<8) |
                                                                                    ((LEDS_PROFILE1_CONTEXT_PARAM_CASE & 0xFF)<<16));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], baseNonPressedEffect, LEDS_PROFILE1_BASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], basePressedEffect, LEDS_PROFILE1_PRESSED_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], baseCaseEffect, LEDS_PROFILE1_CASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[1], bUseCaseLightsInPressedAnimations, LEDS_PROFILE1_USE_CASE_IN_PRESSED);
        memset(localBuffer, LEDS_PROFILE1_STATIC_COLOR_UNPRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[1], notPressedStaticColors, localBuffer);
        memset(localBuffer, LEDS_PROFILE1_STATIC_COLOR_PRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[1], pressedStaticColors, localBuffer);
        memset(localCaseBuffer, LEDS_PROFILE1_STATIC_COLOR_CASE, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[1], nonButtonStaticColors, localCaseBuffer);

        // Set LED Profile 2
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], bEnabled, LEDS_PROFILE2_ENABLED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], basePressedCycleTime, LEDS_PROFILE2_PRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], baseCycleTime, LEDS_PROFILE2_NONPRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], baseCaseCycleTime, LEDS_PROFILE2_CASE_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], nonPressedSpecialColor, LEDS_PROFILE2_SPECIAL_COLOR_NONPRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], pressedSpecialColor, LEDS_PROFILE2_SPECIAL_COLOR_PRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], caseSpecialColor, LEDS_PROFILE2_SPECIAL_COLOR_CASE.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], bNonPressedSpecialColorIsRainbow, LEDS_PROFILE2_SPECIAL_COLOR_IS_RAINBOW_NONPRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], bPressedSpecialColorIsRainbow, LEDS_PROFILE2_SPECIAL_COLOR_IS_RAINBOW_PRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], bCaseSpecialColorIsRainbow, LEDS_PROFILE2_SPECIAL_COLOR_IS_RAINBOW_CASE);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], effectContextParam,  (LEDS_PROFILE2_CONTEXT_PARAM_NONPRESSED & 0xFF) | 
                                                                                    ((LEDS_PROFILE2_CONTEXT_PARAM_PRESSED & 0xFF)<<8) |
                                                                                    ((LEDS_PROFILE2_CONTEXT_PARAM_CASE & 0xFF)<<16));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], baseNonPressedEffect, LEDS_PROFILE2_BASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], basePressedEffect, LEDS_PROFILE2_PRESSED_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], baseCaseEffect, LEDS_PROFILE2_CASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[2], bUseCaseLightsInPressedAnimations, LEDS_PROFILE2_USE_CASE_IN_PRESSED);
        memset(localBuffer, LEDS_PROFILE2_STATIC_COLOR_UNPRESSED, NUM_BANK0_GPIOS);    
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[2], notPressedStaticColors, localBuffer);
        memset(localBuffer, LEDS_PROFILE2_STATIC_COLOR_PRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[2], pressedStaticColors, localBuffer);
        memset(localCaseBuffer, LEDS_PROFILE2_STATIC_COLOR_CASE, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[2], nonButtonStaticColors, localCaseBuffer);

        // Set LED Profile 3
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], bEnabled, LEDS_PROFILE3_ENABLED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], basePressedCycleTime, LEDS_PROFILE3_PRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], baseCycleTime, LEDS_PROFILE3_NONPRESSED_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], baseCaseCycleTime, LEDS_PROFILE3_CASE_CYCLE_TIME);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], nonPressedSpecialColor, LEDS_PROFILE3_SPECIAL_COLOR_NONPRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], pressedSpecialColor, LEDS_PROFILE3_SPECIAL_COLOR_PRESSED.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], caseSpecialColor, LEDS_PROFILE3_SPECIAL_COLOR_CASE.value(LED_FORMAT_RGB, 1.0f));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], bNonPressedSpecialColorIsRainbow, LEDS_PROFILE3_SPECIAL_COLOR_IS_RAINBOW_NONPRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], bPressedSpecialColorIsRainbow, LEDS_PROFILE3_SPECIAL_COLOR_IS_RAINBOW_PRESSED);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], bCaseSpecialColorIsRainbow, LEDS_PROFILE3_SPECIAL_COLOR_IS_RAINBOW_CASE);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], effectContextParam,  (LEDS_PROFILE3_CONTEXT_PARAM_NONPRESSED & 0xFF) | 
                                                                                    ((LEDS_PROFILE3_CONTEXT_PARAM_PRESSED & 0xFF)<<8) |
                                                                                    ((LEDS_PROFILE3_CONTEXT_PARAM_CASE & 0xFF)<<16));
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], baseNonPressedEffect, LEDS_PROFILE3_BASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], basePressedEffect, LEDS_PROFILE3_PRESSED_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], baseCaseEffect, LEDS_PROFILE3_CASE_ANIMATION_INDEX);
        INIT_UNSET_PROPERTY(config.animationOptions.profiles[3], bUseCaseLightsInPressedAnimations, LEDS_PROFILE3_USE_CASE_IN_PRESSED);
        memset(localBuffer, LEDS_PROFILE3_STATIC_COLOR_UNPRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[3], notPressedStaticColors, localBuffer);
        memset(localBuffer, LEDS_PROFILE3_STATIC_COLOR_PRESSED, NUM_BANK0_GPIOS);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[3], pressedStaticColors, localBuffer);
        memset(localCaseBuffer, LEDS_PROFILE3_STATIC_COLOR_CASE, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[3], nonButtonStaticColors, localCaseBuffer);

        config.animationOptions.profiles_count = MAX_ANIMATION_PROFILES;
    }

    // Hall Effect button light colors, set outside the fresh install block so older configs get them too.
    const uint8_t extNotPressedDefaults[MAX_ANIMATION_PROFILES] = {
        LEDS_PROFILE0_STATIC_COLOR_UNPRESSED, LEDS_PROFILE1_STATIC_COLOR_UNPRESSED,
        LEDS_PROFILE2_STATIC_COLOR_UNPRESSED, LEDS_PROFILE3_STATIC_COLOR_UNPRESSED };
    const uint8_t extPressedDefaults[MAX_ANIMATION_PROFILES] = {
        LEDS_PROFILE0_STATIC_COLOR_PRESSED, LEDS_PROFILE1_STATIC_COLOR_PRESSED,
        LEDS_PROFILE2_STATIC_COLOR_PRESSED, LEDS_PROFILE3_STATIC_COLOR_PRESSED };
    unsigned char extBuffer[MAX_EXT_INPUT_LIGHT_COLOR_INDEXES];
    for (int profileIndex = 0; profileIndex < MAX_ANIMATION_PROFILES; profileIndex++) {
        memset(extBuffer, extNotPressedDefaults[profileIndex], sizeof(extBuffer));
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[profileIndex], extNotPressedStaticColors, extBuffer);
        memset(extBuffer, extPressedDefaults[profileIndex], sizeof(extBuffer));
        INIT_UNSET_PROPERTY_BYTES(config.animationOptions.profiles[profileIndex], extPressedStaticColors, extBuffer);
    }

    // addonOptions.bootselButtonOptions
    INIT_UNSET_PROPERTY(config.addonOptions.bootselButtonOptions, enabled, !!BOOTSEL_BUTTON_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.bootselButtonOptions, buttonMap, BOOTSEL_BUTTON_MASK);

    // addonOptions.onBoardLedOptions
    INIT_UNSET_PROPERTY(config.addonOptions.onBoardLedOptions, enabled, !!BOARD_LED_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.onBoardLedOptions, mode, BOARD_LED_TYPE);

    // addonOptions.analogOptions
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, enabled, !!ANALOG_INPUT_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc1PinX, ANALOG_ADC_1_VRX);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc1PinY, ANALOG_ADC_1_VRY);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc1Mode, ANALOG_ADC_1_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc1Invert, ANALOG_ADC_1_INVERT);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc2PinX, ANALOG_ADC_2_VRX);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc2PinY, ANALOG_ADC_2_VRY);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc2Mode, ANALOG_ADC_2_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analogAdc2Invert, ANALOG_ADC_2_INVERT);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, forced_circularity, !!FORCED_CIRCULARITY_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, inner_deadzone, DEFAULT_INNER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, outer_deadzone, DEFAULT_OUTER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, auto_calibrate, !!AUTO_CALIBRATE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analog_smoothing, !!ANALOG_SMOOTHING_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, smoothing_factor, SMOOTHING_FACTOR);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analog_error, ANALOG_ERROR);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analog_smoothing2, !!ANALOG_SMOOTHING2_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, smoothing_factor2, SMOOTHING_FACTOR2);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, analog_error2, ANALOG_ERROR2);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, inner_deadzone2, DEFAULT_INNER_DEADZONE2);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, outer_deadzone2, DEFAULT_OUTER_DEADZONE2);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, auto_calibrate2, !!AUTO_CALIBRATE2_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, forced_circularity2, !!FORCED_CIRCULARITY2_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_min_x, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_max_x, 4095);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_min_y, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_max_y, 4095);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_min_x2, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_max_x2, 4095);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_min_y2, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.analogOptions, joystick_max_y2, 4095);

    // addonOptions.turboOptions
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, enabled, !!TURBO_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, deprecatedButtonPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, ledPin, TURBO_LED_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shotCount, DEFAULT_SHOT_PER_SEC);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupDialPin, PIN_SHMUP_DIAL);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupModeEnabled, !!TURBO_SHMUP_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupAlwaysOn1, SHMUP_ALWAYS_ON1);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupAlwaysOn2, SHMUP_ALWAYS_ON2);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupAlwaysOn3, SHMUP_ALWAYS_ON3);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupAlwaysOn4, SHMUP_ALWAYS_ON4);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtn1Pin, PIN_SHMUP_BUTTON1);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtn2Pin, PIN_SHMUP_BUTTON2);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtn3Pin, PIN_SHMUP_BUTTON3);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtn4Pin, PIN_SHMUP_BUTTON4);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtnMask1, SHMUP_BUTTON1);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtnMask2, SHMUP_BUTTON2);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtnMask3, SHMUP_BUTTON3);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupBtnMask4, SHMUP_BUTTON4);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, shmupMixMode, SHMUP_MIX_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, turboLedType, TURBO_LED_TYPE);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, holdToClear, !!TURBO_HOLD_TO_CLEAR);
    INIT_UNSET_PROPERTY(config.addonOptions.turboOptions, holdToClearTime, TURBO_HOLD_CLEAR_TIME);
    const Pin_t turboTogglePins[TURBO_TOGGLE_SLOT_COUNT] = {
        TURBO_TOGGLE_1_PIN, TURBO_TOGGLE_2_PIN, TURBO_TOGGLE_3_PIN, TURBO_TOGGLE_4_PIN,
        TURBO_TOGGLE_5_PIN, TURBO_TOGGLE_6_PIN, TURBO_TOGGLE_7_PIN, TURBO_TOGGLE_8_PIN };
    const uint32_t turboToggleButtons[TURBO_TOGGLE_SLOT_COUNT] = {
        TURBO_TOGGLE_1_BUTTON, TURBO_TOGGLE_2_BUTTON, TURBO_TOGGLE_3_BUTTON, TURBO_TOGGLE_4_BUTTON,
        TURBO_TOGGLE_5_BUTTON, TURBO_TOGGLE_6_BUTTON, TURBO_TOGGLE_7_BUTTON, TURBO_TOGGLE_8_BUTTON };
    for (uint8_t toggleIndex = 0; toggleIndex < TURBO_TOGGLE_SLOT_COUNT; toggleIndex++) {
        TurboToggleSlot& toggleSlot = config.addonOptions.turboOptions.toggleSlots[toggleIndex];
        INIT_UNSET_PROPERTY(toggleSlot, pin, turboTogglePins[toggleIndex]);
        INIT_UNSET_PROPERTY(toggleSlot, buttonMask, turboToggleButtons[toggleIndex]);
    }
    config.addonOptions.turboOptions.toggleSlots_count = TURBO_TOGGLE_SLOT_COUNT;

    // addonOptions.reverseOptions
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, enabled, !!REVERSE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, buttonPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, ledPin, REVERSE_LED_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, actionUp, REVERSE_UP_DEFAULT);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, actionDown, REVERSE_DOWN_DEFAULT);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, actionLeft, REVERSE_LEFT_DEFAULT);
    INIT_UNSET_PROPERTY(config.addonOptions.reverseOptions, actionRight, REVERSE_RIGHT_DEFAULT);

    // addonOptions.profileSliderOptions
    INIT_UNSET_PROPERTY(config.addonOptions.profileSliderOptions, enabled, !!SLIDER_PROFILE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.profileSliderOptions, numPositions, SLIDER_PROFILE_NUM_POSITIONS);
    INIT_UNSET_PROPERTY(config.addonOptions.profileSliderOptions, defaultProfile, SLIDER_PROFILE_DEFAULT_PROFILE);

    // addonOptions.analogADS1115Options
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, enabled, !!I2C_ANALOG1115_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel_enabled, ANALOG1115_CHANNEL_ENABLE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel_inner_deadzone_enabled, ANALOG1115_INNER_DEADZONE_ENABLE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel_outer_deadzone_enabled, ANALOG1115_OUTER_DEADZONE_ENABLE);

    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, left_stick_deadzone_enabled, ANALOG1115_LSTICK_DEADZONE_ENABLE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, right_stick_deadzone_enabled, ANALOG1115_RSTICK_DEADZONE_ENABLE);

    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, leftStickDeadzone, ANALOG1115_LSTICK_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, rightStickDeadzone, ANALOG1115_RSTICK_DEADZONE);

    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel0InnerDeadzone, ANALOG1115_CHANNEL_INNER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel1InnerDeadzone, ANALOG1115_CHANNEL_INNER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel2InnerDeadzone, ANALOG1115_CHANNEL_INNER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel3InnerDeadzone, ANALOG1115_CHANNEL_INNER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel0OuterDeadzone, ANALOG1115_CHANNEL_OUTER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel1OuterDeadzone, ANALOG1115_CHANNEL_OUTER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel2OuterDeadzone, ANALOG1115_CHANNEL_OUTER_DEADZONE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, channel3OuterDeadzone, ANALOG1115_CHANNEL_OUTER_DEADZONE);

    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, invert_enabled, ANALOG1115_INVERT);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, autoCalibrate, ANALOG1115_AUTOCALIBRATE);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, lxChannel, ANALOG1115_LX_CHANNEL);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, lyChannel, ANALOG1115_LY_CHANNEL);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, rxChannel, ANALOG1115_RX_CHANNEL);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1115Options, ryChannel, ANALOG1115_RY_CHANNEL);

    // addonOptions.analogADS1219Options
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, enabled, !!I2C_ANALOG1219_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, deprecatedI2cBlock, (I2C_ANALOG1219_BLOCK == i2c0) ? 0 : 1)
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, deprecatedI2cSDAPin, -1);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, deprecatedI2cSCLPin, -1);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, deprecatedI2cAddress, I2C_ANALOG1219_ADDRESS);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1219Options, deprecatedI2cSpeed, I2C_ANALOG1219_SPEED);

    // addonOptions.analogADS1256Options
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, enabled, !!SPI_ANALOG1256_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, spiBlock, (SPI_ANALOG1256_BLOCK == spi0) ? 0 : 1)
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, csPin, SPI_ANALOG1256_CS_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, drdyPin, SPI_ANALOG1256_DRDY_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, avdd, (ADS1256_MAX_3V * 10));
    INIT_UNSET_PROPERTY(config.addonOptions.analogADS1256Options, enableTriggers, false);

    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, enabled, !!DUAL_DIRECTIONAL_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, deprecatedUpPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, deprecatedDownPin, (Pin_t)-1)
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, deprecatedLeftPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, deprecatedRightPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, dpadMode, static_cast<DpadMode>(DUAL_DIRECTIONAL_STICK_MODE));
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, combineMode, DualDirectionalCombinationMode::MIXED_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.dualDirectionalOptions, fourWayMode, false);

	// addonOptions.tiltOptions
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, enabled, !!TILT_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tilt1Pin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt1LeftX, TILT1_FACTOR_LEFT_X);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt1LeftY, TILT1_FACTOR_LEFT_Y);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt1RightX, TILT1_FACTOR_RIGHT_X);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt1RightY, TILT1_FACTOR_RIGHT_Y);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tilt2Pin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt2LeftX, TILT2_FACTOR_LEFT_X);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt2LeftY, TILT2_FACTOR_LEFT_Y);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt2RightX, TILT2_FACTOR_RIGHT_X);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, factorTilt2RightY, TILT2_FACTOR_RIGHT_Y);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltLeftAnalogDownPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltLeftAnalogUpPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltLeftAnalogLeftPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltLeftAnalogRightPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltRightAnalogDownPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltRightAnalogUpPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltRightAnalogLeftPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltRightAnalogRightPin, (Pin_t)-1);
    INIT_UNSET_PROPERTY(config.addonOptions.tiltOptions, tiltSOCDMode, TILT_SOCD_MODE);

    // addonOptions.buzzerOptions
    INIT_UNSET_PROPERTY(config.addonOptions.buzzerOptions, enabled, !!BUZZER_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.buzzerOptions, pin, BUZZER_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.buzzerOptions, volume, BUZZER_VOLUME);
    INIT_UNSET_PROPERTY(config.addonOptions.buzzerOptions, enablePin, BUZZER_ENABLE_PIN);
    INIT_UNSET_PROPERTY_STR(config.addonOptions.buzzerOptions, songPattern, "");

    // addonOptions.ps4Options
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, serial, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, signature, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaN, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaE, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaD, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaP, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaQ, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaDP, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaDQ, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaQP, emptyByteArray);
    INIT_UNSET_PROPERTY_BYTES(config.addonOptions.ps4Options, rsaRN, emptyByteArray);

    // addonOptions.wiiOptions
    INIT_UNSET_PROPERTY(config.addonOptions.wiiOptions, enabled, WII_EXTENSION_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.wiiOptions, deprecatedI2cBlock, (WII_EXTENSION_I2C_BLOCK == i2c0) ? 0 : 1);
    INIT_UNSET_PROPERTY(config.addonOptions.wiiOptions, deprecatedI2cSDAPin, -1);
    INIT_UNSET_PROPERTY(config.addonOptions.wiiOptions, deprecatedI2cSCLPin, -1);
    INIT_UNSET_PROPERTY(config.addonOptions.wiiOptions, deprecatedI2cSpeed, WII_EXTENSION_I2C_SPEED);

    // addonOptions.snesOptions
    INIT_UNSET_PROPERTY(config.addonOptions.snesOptions, enabled, !!SNES_PAD_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.snesOptions, clockPin, SNES_PAD_CLOCK_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.snesOptions, latchPin, SNES_PAD_LATCH_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.snesOptions, dataPin, SNES_PAD_DATA_PIN);

    // addonOptions.pcf8575Options
    INIT_UNSET_PROPERTY(config.addonOptions.pcf8575Options, enabled, I2C_PCF8575_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.pcf8575Options, deprecatedI2cBlock, (I2C_PCF8575_BLOCK == i2c0) ? 0 : 1);

    GpioAction pcf8575Actions[PCF8575_PIN_COUNT] = {
        PCF8575_PIN00_ACTION,PCF8575_PIN01_ACTION,PCF8575_PIN02_ACTION,PCF8575_PIN03_ACTION,
        PCF8575_PIN04_ACTION,PCF8575_PIN05_ACTION,PCF8575_PIN06_ACTION,PCF8575_PIN07_ACTION,
        PCF8575_PIN08_ACTION,PCF8575_PIN09_ACTION,PCF8575_PIN10_ACTION,PCF8575_PIN11_ACTION,
        PCF8575_PIN12_ACTION,PCF8575_PIN13_ACTION,PCF8575_PIN14_ACTION,PCF8575_PIN15_ACTION
    };

    GpioDirection pcf8575Directions[PCF8575_PIN_COUNT] = {
        PCF8575_PIN00_DIRECTION,PCF8575_PIN01_DIRECTION,PCF8575_PIN02_DIRECTION,PCF8575_PIN03_DIRECTION,
        PCF8575_PIN04_DIRECTION,PCF8575_PIN05_DIRECTION,PCF8575_PIN06_DIRECTION,PCF8575_PIN07_DIRECTION,
        PCF8575_PIN08_DIRECTION,PCF8575_PIN09_DIRECTION,PCF8575_PIN10_DIRECTION,PCF8575_PIN11_DIRECTION,
        PCF8575_PIN12_DIRECTION,PCF8575_PIN13_DIRECTION,PCF8575_PIN14_DIRECTION,PCF8575_PIN15_DIRECTION
    };

    for (uint16_t pin = 0; pin < PCF8575_PIN_COUNT; pin++) {
        INIT_UNSET_PROPERTY(config.addonOptions.pcf8575Options.pins[pin], action, pcf8575Actions[pin]);
        INIT_UNSET_PROPERTY(config.addonOptions.pcf8575Options.pins[pin], direction, pcf8575Directions[pin]);
    }
    // reminder that this must be set or else nanopb won't retain anything
    config.addonOptions.pcf8575Options.pins_count = PCF8575_PIN_COUNT;

    // addonOptions.drv8833RumbleOptions
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, enabled, !!DRV8833_RUMBLE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, leftMotorPin, DRV8833_RUMBLE_LEFT_MOTOR_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, rightMotorPin, DRV8833_RUMBLE_RIGHT_MOTOR_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, motorSleepPin, DRV8833_RUMBLE_MOTOR_SLEEP_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, pwmFrequency, DRV8833_RUMBLE_PWM_FREQUENCY);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, dutyMin, DRV8833_RUMBLE_DUTY_MIN);
    INIT_UNSET_PROPERTY(config.addonOptions.drv8833RumbleOptions, dutyMax, DRV8833_RUMBLE_DUTY_MAX);

    // addonOptions.rotaryOptions
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions, enabled, !!ROTARY_ENCODER_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, enabled, !!ENCODER_ONE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, pinA, (Pin_t)ENCODER_ONE_PIN_A);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, pinB, (Pin_t)ENCODER_ONE_PIN_B);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, mode, ENCODER_ONE_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, pulsesPerRevolution, ENCODER_ONE_PPR);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, resetAfter, ENCODER_ONE_RESET);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, allowWrapAround, ENCODER_ONE_WRAP);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderOne, multiplier, ENCODER_ONE_MULTIPLIER);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, enabled, !!ENCODER_TWO_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, pinA, (Pin_t)ENCODER_TWO_PIN_A);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, pinB, (Pin_t)ENCODER_TWO_PIN_B);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, mode, ENCODER_TWO_MODE);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, pulsesPerRevolution, ENCODER_TWO_PPR);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, resetAfter, ENCODER_TWO_RESET);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, allowWrapAround, ENCODER_TWO_WRAP);
    INIT_UNSET_PROPERTY(config.addonOptions.rotaryOptions.encoderTwo, multiplier, ENCODER_TWO_MULTIPLIER);

    // addonOptions.reactiveLEDOptions
    INIT_UNSET_PROPERTY(config.addonOptions.reactiveLEDOptions, enabled, !!REACTIVE_LED_ENABLED);
    const Pin_t reactiveLEDPins[] = {
        REACTIVE_LED_0_PIN, REACTIVE_LED_1_PIN, REACTIVE_LED_2_PIN, REACTIVE_LED_3_PIN, REACTIVE_LED_4_PIN,
        REACTIVE_LED_5_PIN, REACTIVE_LED_6_PIN, REACTIVE_LED_7_PIN, REACTIVE_LED_8_PIN, REACTIVE_LED_9_PIN };
    const GpioAction reactiveLEDActions[] = {
        REACTIVE_LED_0_ACTION, REACTIVE_LED_1_ACTION, REACTIVE_LED_2_ACTION, REACTIVE_LED_3_ACTION, REACTIVE_LED_4_ACTION,
        REACTIVE_LED_5_ACTION, REACTIVE_LED_6_ACTION, REACTIVE_LED_7_ACTION, REACTIVE_LED_8_ACTION, REACTIVE_LED_9_ACTION };
    const ReactiveLEDMode reactiveLEDModesDown[] = {
        REACTIVE_LED_0_MODE_DOWN, REACTIVE_LED_1_MODE_DOWN, REACTIVE_LED_2_MODE_DOWN, REACTIVE_LED_3_MODE_DOWN, REACTIVE_LED_4_MODE_DOWN,
        REACTIVE_LED_5_MODE_DOWN, REACTIVE_LED_6_MODE_DOWN, REACTIVE_LED_7_MODE_DOWN, REACTIVE_LED_8_MODE_DOWN, REACTIVE_LED_9_MODE_DOWN };
    const ReactiveLEDMode reactiveLEDModesUp[] = {
        REACTIVE_LED_0_MODE_UP, REACTIVE_LED_1_MODE_UP, REACTIVE_LED_2_MODE_UP, REACTIVE_LED_3_MODE_UP, REACTIVE_LED_4_MODE_UP,
        REACTIVE_LED_5_MODE_UP, REACTIVE_LED_6_MODE_UP, REACTIVE_LED_7_MODE_UP, REACTIVE_LED_8_MODE_UP, REACTIVE_LED_9_MODE_UP };
    for (uint16_t led = 0; led < REACTIVE_LED_COUNT; led++) {
        ReactiveLEDInfo& ledInfo = config.addonOptions.reactiveLEDOptions.leds[led];
        INIT_UNSET_PROPERTY(ledInfo, pin, reactiveLEDPins[led]);
        INIT_UNSET_PROPERTY(ledInfo, action, reactiveLEDActions[led]);
        INIT_UNSET_PROPERTY(ledInfo, modeDown, reactiveLEDModesDown[led]);
        INIT_UNSET_PROPERTY(ledInfo, modeUp, reactiveLEDModesUp[led]);
    }
    // reminder that this must be set or else nanopb won't retain anything
    config.addonOptions.reactiveLEDOptions.leds_count = REACTIVE_LED_COUNT;

    // addonOptions.heTriggerOptions
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, enabled, !!HETRIGGER_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, muxADCPin0, HETRIGGER_ADC0);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, muxADCPin1, HETRIGGER_ADC1);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, muxADCPin2, HETRIGGER_ADC2);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, muxADCPin3, HETRIGGER_ADC3);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, muxChannels, HETRIGGER_MUX_CHANNELS);
    if (!HETriggerAddon::isValidMuxChannels(config.addonOptions.heTriggerOptions.muxChannels))
        config.addonOptions.heTriggerOptions.muxChannels = HETRIGGER_MUX_CHANNELS;
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, emaSmoothing, HETRIGGER_SMOOTHING_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, smoothingFactor, HETRIGGER_SMOOTHING_FACTOR);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, separateSelectPins, !!HETRIGGER_SEPARATE_SELECT_PINS);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[0], selectPin0, HETRIGGER_S0_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[0], selectPin1, HETRIGGER_S1_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[0], selectPin2, HETRIGGER_S2_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[0], selectPin3, HETRIGGER_S3_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[1], selectPin0, HETRIGGER_MUX1_S0_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[1], selectPin1, HETRIGGER_MUX1_S1_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[1], selectPin2, HETRIGGER_MUX1_S2_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[1], selectPin3, HETRIGGER_MUX1_S3_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[2], selectPin0, HETRIGGER_MUX2_S0_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[2], selectPin1, HETRIGGER_MUX2_S1_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[2], selectPin2, HETRIGGER_MUX2_S2_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[2], selectPin3, HETRIGGER_MUX2_S3_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[3], selectPin0, HETRIGGER_MUX3_S0_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[3], selectPin1, HETRIGGER_MUX3_S1_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[3], selectPin2, HETRIGGER_MUX3_S2_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.muxes[3], selectPin3, HETRIGGER_MUX3_S3_PIN);
    config.addonOptions.heTriggerOptions.muxes_count = 4;

    // Legacy Rapid Trigger moved once a reading changed by more than `noise`; keep that feel.
    // Runs before the trigger defaults below so only settings loaded from flash count as legacy.
    for (int i = 0; i < HETRIGGER_COUNT; i++) {
        HETriggerInfo& trigger = config.addonOptions.heTriggerOptions.triggers[i];
        const bool legacyRapidTrigger = trigger.has_rapidTrigger && trigger.rapidTrigger && trigger.has_noise && trigger.noise > 0;
        INIT_UNSET_PROPERTY(trigger, rtPressSensitivity, legacyRapidTrigger ? trigger.noise + 1 : HETRIGGER_DEFAULT_RT_PRESS_SENSITIVITY);
        INIT_UNSET_PROPERTY(trigger, rtReleaseSensitivity, legacyRapidTrigger ? trigger.noise + 1 : HETRIGGER_DEFAULT_RT_RELEASE_SENSITIVITY);
        INIT_UNSET_PROPERTY(trigger, rtSeparateSensitivity, !!HETRIGGER_DEFAULT_RT_SEPARATE_SENSITIVITY);
        INIT_UNSET_PROPERTY(trigger, rtContinuous, !!HETRIGGER_DEFAULT_RT_CONTINUOUS);
    }

    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], action, HETRIGGER_HE0_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], active, HETRIGGER_HE0_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], idle, HETRIGGER_HE0_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], pressed, HETRIGGER_HE0_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], is_polarized, HETRIGGER_HE0_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], release, HETRIGGER_HE0_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], noise, HETRIGGER_HE0_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[0], rapidTrigger, HETRIGGER_HE0_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], action, HETRIGGER_HE1_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], active, HETRIGGER_HE1_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], idle, HETRIGGER_HE1_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], pressed, HETRIGGER_HE1_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], is_polarized, HETRIGGER_HE1_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], release, HETRIGGER_HE1_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], noise, HETRIGGER_HE1_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[1], rapidTrigger, HETRIGGER_HE1_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], action, HETRIGGER_HE2_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], active, HETRIGGER_HE2_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], idle, HETRIGGER_HE2_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], pressed, HETRIGGER_HE2_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], is_polarized, HETRIGGER_HE2_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], release, HETRIGGER_HE2_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], noise, HETRIGGER_HE2_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[2], rapidTrigger, HETRIGGER_HE2_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], action, HETRIGGER_HE3_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], active, HETRIGGER_HE3_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], idle, HETRIGGER_HE3_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], pressed, HETRIGGER_HE3_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], is_polarized, HETRIGGER_HE3_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], release, HETRIGGER_HE3_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], noise, HETRIGGER_HE3_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[3], rapidTrigger, HETRIGGER_HE3_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], action, HETRIGGER_HE4_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], active, HETRIGGER_HE4_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], idle, HETRIGGER_HE4_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], pressed, HETRIGGER_HE4_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], is_polarized, HETRIGGER_HE4_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], release, HETRIGGER_HE4_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], noise, HETRIGGER_HE4_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[4], rapidTrigger, HETRIGGER_HE4_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], action, HETRIGGER_HE5_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], active, HETRIGGER_HE5_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], idle, HETRIGGER_HE5_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], pressed, HETRIGGER_HE5_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], is_polarized, HETRIGGER_HE5_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], release, HETRIGGER_HE5_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], noise, HETRIGGER_HE5_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[5], rapidTrigger, HETRIGGER_HE5_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], action, HETRIGGER_HE6_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], active, HETRIGGER_HE6_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], idle, HETRIGGER_HE6_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], pressed, HETRIGGER_HE6_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], is_polarized, HETRIGGER_HE6_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], release, HETRIGGER_HE6_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], noise, HETRIGGER_HE6_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[6], rapidTrigger, HETRIGGER_HE6_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], action, HETRIGGER_HE7_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], active, HETRIGGER_HE7_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], idle, HETRIGGER_HE7_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], pressed, HETRIGGER_HE7_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], is_polarized, HETRIGGER_HE7_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], release, HETRIGGER_HE7_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], noise, HETRIGGER_HE7_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[7], rapidTrigger, HETRIGGER_HE7_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], action, HETRIGGER_HE8_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], active, HETRIGGER_HE8_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], idle, HETRIGGER_HE8_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], pressed, HETRIGGER_HE8_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], is_polarized, HETRIGGER_HE8_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], release, HETRIGGER_HE8_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], noise, HETRIGGER_HE8_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[8], rapidTrigger, HETRIGGER_HE8_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], action, HETRIGGER_HE9_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], active, HETRIGGER_HE9_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], idle, HETRIGGER_HE9_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], pressed, HETRIGGER_HE9_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], is_polarized, HETRIGGER_HE9_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], release, HETRIGGER_HE9_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], noise, HETRIGGER_HE9_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[9], rapidTrigger, HETRIGGER_HE9_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], action, HETRIGGER_HE10_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], active, HETRIGGER_HE10_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], idle, HETRIGGER_HE10_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], pressed, HETRIGGER_HE10_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], is_polarized, HETRIGGER_HE10_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], release, HETRIGGER_HE10_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], noise, HETRIGGER_HE10_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[10], rapidTrigger, HETRIGGER_HE10_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], action, HETRIGGER_HE11_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], active, HETRIGGER_HE11_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], idle, HETRIGGER_HE11_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], pressed, HETRIGGER_HE11_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], is_polarized, HETRIGGER_HE11_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], release, HETRIGGER_HE11_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], noise, HETRIGGER_HE11_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[11], rapidTrigger, HETRIGGER_HE11_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], action, HETRIGGER_HE12_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], active, HETRIGGER_HE12_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], idle, HETRIGGER_HE12_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], pressed, HETRIGGER_HE12_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], is_polarized, HETRIGGER_HE12_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], release, HETRIGGER_HE12_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], noise, HETRIGGER_HE12_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[12], rapidTrigger, HETRIGGER_HE12_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], action, HETRIGGER_HE13_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], active, HETRIGGER_HE13_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], idle, HETRIGGER_HE13_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], pressed, HETRIGGER_HE13_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], is_polarized, HETRIGGER_HE13_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], release, HETRIGGER_HE13_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], noise, HETRIGGER_HE13_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[13], rapidTrigger, HETRIGGER_HE13_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], action, HETRIGGER_HE14_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], active, HETRIGGER_HE14_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], idle, HETRIGGER_HE14_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], pressed, HETRIGGER_HE14_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], is_polarized, HETRIGGER_HE14_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], release, HETRIGGER_HE14_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], noise, HETRIGGER_HE14_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[14], rapidTrigger, HETRIGGER_HE14_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], action, HETRIGGER_HE15_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], active, HETRIGGER_HE15_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], idle, HETRIGGER_HE15_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], pressed, HETRIGGER_HE15_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], is_polarized, HETRIGGER_HE15_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], release, HETRIGGER_HE15_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], noise, HETRIGGER_HE15_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[15], rapidTrigger, HETRIGGER_HE15_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], action, HETRIGGER_HE16_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], active, HETRIGGER_HE16_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], idle, HETRIGGER_HE16_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], pressed, HETRIGGER_HE16_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], is_polarized, HETRIGGER_HE16_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], release, HETRIGGER_HE16_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], noise, HETRIGGER_HE16_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[16], rapidTrigger, HETRIGGER_HE16_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], action, HETRIGGER_HE17_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], active, HETRIGGER_HE17_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], idle, HETRIGGER_HE17_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], pressed, HETRIGGER_HE17_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], is_polarized, HETRIGGER_HE17_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], release, HETRIGGER_HE17_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], noise, HETRIGGER_HE17_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[17], rapidTrigger, HETRIGGER_HE17_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], action, HETRIGGER_HE18_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], active, HETRIGGER_HE18_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], idle, HETRIGGER_HE18_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], pressed, HETRIGGER_HE18_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], is_polarized, HETRIGGER_HE18_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], release, HETRIGGER_HE18_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], noise, HETRIGGER_HE18_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[18], rapidTrigger, HETRIGGER_HE18_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], action, HETRIGGER_HE19_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], active, HETRIGGER_HE19_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], idle, HETRIGGER_HE19_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], pressed, HETRIGGER_HE19_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], is_polarized, HETRIGGER_HE19_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], release, HETRIGGER_HE19_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], noise, HETRIGGER_HE19_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[19], rapidTrigger, HETRIGGER_HE19_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], action, HETRIGGER_HE20_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], active, HETRIGGER_HE20_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], idle, HETRIGGER_HE20_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], pressed, HETRIGGER_HE20_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], is_polarized, HETRIGGER_HE20_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], release, HETRIGGER_HE20_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], noise, HETRIGGER_HE20_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[20], rapidTrigger, HETRIGGER_HE20_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], action, HETRIGGER_HE21_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], active, HETRIGGER_HE21_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], idle, HETRIGGER_HE21_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], pressed, HETRIGGER_HE21_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], is_polarized, HETRIGGER_HE21_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], release, HETRIGGER_HE21_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], noise, HETRIGGER_HE21_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[21], rapidTrigger, HETRIGGER_HE21_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], action, HETRIGGER_HE22_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], active, HETRIGGER_HE22_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], idle, HETRIGGER_HE22_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], pressed, HETRIGGER_HE22_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], is_polarized, HETRIGGER_HE22_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], release, HETRIGGER_HE22_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], noise, HETRIGGER_HE22_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[22], rapidTrigger, HETRIGGER_HE22_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], action, HETRIGGER_HE23_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], active, HETRIGGER_HE23_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], idle, HETRIGGER_HE23_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], pressed, HETRIGGER_HE23_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], is_polarized, HETRIGGER_HE23_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], release, HETRIGGER_HE23_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], noise, HETRIGGER_HE23_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[23], rapidTrigger, HETRIGGER_HE23_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], action, HETRIGGER_HE24_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], active, HETRIGGER_HE24_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], idle, HETRIGGER_HE24_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], pressed, HETRIGGER_HE24_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], is_polarized, HETRIGGER_HE24_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], release, HETRIGGER_HE24_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], noise, HETRIGGER_HE24_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[24], rapidTrigger, HETRIGGER_HE24_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], action, HETRIGGER_HE25_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], active, HETRIGGER_HE25_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], idle, HETRIGGER_HE25_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], pressed, HETRIGGER_HE25_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], is_polarized, HETRIGGER_HE25_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], release, HETRIGGER_HE25_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], noise, HETRIGGER_HE25_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[25], rapidTrigger, HETRIGGER_HE25_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], action, HETRIGGER_HE26_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], active, HETRIGGER_HE26_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], idle, HETRIGGER_HE26_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], pressed, HETRIGGER_HE26_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], is_polarized, HETRIGGER_HE26_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], release, HETRIGGER_HE26_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], noise, HETRIGGER_HE26_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[26], rapidTrigger, HETRIGGER_HE26_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], action, HETRIGGER_HE27_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], active, HETRIGGER_HE27_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], idle, HETRIGGER_HE27_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], pressed, HETRIGGER_HE27_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], is_polarized, HETRIGGER_HE27_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], release, HETRIGGER_HE27_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], noise, HETRIGGER_HE27_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[27], rapidTrigger, HETRIGGER_HE27_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], action, HETRIGGER_HE28_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], active, HETRIGGER_HE28_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], idle, HETRIGGER_HE28_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], pressed, HETRIGGER_HE28_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], is_polarized, HETRIGGER_HE28_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], release, HETRIGGER_HE28_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], noise, HETRIGGER_HE28_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[28], rapidTrigger, HETRIGGER_HE28_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], action, HETRIGGER_HE29_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], active, HETRIGGER_HE29_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], idle, HETRIGGER_HE29_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], pressed, HETRIGGER_HE29_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], is_polarized, HETRIGGER_HE29_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], release, HETRIGGER_HE29_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], noise, HETRIGGER_HE29_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[29], rapidTrigger, HETRIGGER_HE29_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], action, HETRIGGER_HE30_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], active, HETRIGGER_HE30_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], idle, HETRIGGER_HE30_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], pressed, HETRIGGER_HE30_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], is_polarized, HETRIGGER_HE30_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], release, HETRIGGER_HE30_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], noise, HETRIGGER_HE30_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[30], rapidTrigger, HETRIGGER_HE30_RAPID);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], action, HETRIGGER_HE31_ACTION);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], active, HETRIGGER_HE31_ACTIVE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], idle, HETRIGGER_HE31_IDLE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], pressed, HETRIGGER_HE31_PRESSED);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], is_polarized, HETRIGGER_HE31_POLARITY);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], release, HETRIGGER_HE31_RELEASE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], noise, HETRIGGER_HE31_NOISE);
    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions.triggers[31], rapidTrigger, HETRIGGER_HE31_RAPID);

    INIT_UNSET_PROPERTY(config.addonOptions.heTriggerOptions, switchTravel, HETRIGGER_DEFAULT_SWITCH_TRAVEL);

    // reminder that this must be set or else nanopb won't retain anything
    config.addonOptions.heTriggerOptions.triggers_count = HETRIGGER_COUNT;

    // addonOptions.absoluteAnalogOptions
    INIT_UNSET_PROPERTY(config.addonOptions.absoluteAnalogOptions, enabled, !!ABSOLUTE_ANALOG_ENABLED);
    for (uint8_t absoluteAnalogIndex = 0; absoluteAnalogIndex < ABSOLUTE_ANALOG_COUNT; absoluteAnalogIndex++) {
        AbsoluteAnalogEntry& absoluteAnalogEntry = config.addonOptions.absoluteAnalogOptions.entries[absoluteAnalogIndex];
        INIT_UNSET_PROPERTY(absoluteAnalogEntry, enabled, false);
        INIT_UNSET_PROPERTY(absoluteAnalogEntry, stick, ABSOLUTE_ANALOG_STICK_LEFT);
        INIT_UNSET_PROPERTY(absoluteAnalogEntry, x, 0);
        INIT_UNSET_PROPERTY(absoluteAnalogEntry, y, 0);
    }
    config.addonOptions.absoluteAnalogOptions.entries_count = ABSOLUTE_ANALOG_COUNT;

    // keyboardMapping
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, enabled, KEYBOARD_HOST_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, deprecatedPinDplus, KEYBOARD_HOST_PIN_DPLUS);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, deprecatedPin5V, KEYBOARD_HOST_PIN_5V);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyDpadUp, KEY_DPAD_UP);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyDpadDown, KEY_DPAD_DOWN);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyDpadRight, KEY_DPAD_RIGHT);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyDpadLeft, KEY_DPAD_LEFT);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonB1, KEY_BUTTON_B1);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonB2, KEY_BUTTON_B2);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonR2, KEY_BUTTON_R2);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonL2, KEY_BUTTON_L2);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonB3, KEY_BUTTON_B3);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonB4, KEY_BUTTON_B4);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonR1, KEY_BUTTON_R1);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonL1, KEY_BUTTON_L1);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonS1, KEY_BUTTON_S1);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonS2, KEY_BUTTON_S2);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonL3, KEY_BUTTON_L3);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonR3, KEY_BUTTON_R3);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonA1, KEY_BUTTON_A1);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions.mapping, keyButtonA2, KEY_BUTTON_A2);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, mouseLeft, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, mouseMiddle, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, mouseRight, 0);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, mouseSensitivity, KEYBOARD_HOST_MOUSE_SENSITIVITY);
    INIT_UNSET_PROPERTY(config.addonOptions.keyboardHostOptions, bootDelayMs, 1000);

    // addonOptions.focusModeOptions
    INIT_UNSET_PROPERTY(config.addonOptions.focusModeOptions, enabled, !!FOCUS_MODE_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.focusModeOptions, pin, -1);
    INIT_UNSET_PROPERTY(config.addonOptions.focusModeOptions, buttonLockMask, FOCUS_MODE_BUTTON_MASK);
    INIT_UNSET_PROPERTY(config.addonOptions.focusModeOptions, buttonLockEnabled, !!FOCUS_MODE_BUTTON_LOCK_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.focusModeOptions, macroLockEnabled, !!FOCUS_MODE_MACRO_LOCK_ENABLED);


    // addonOptions.hostLightingOptions
    INIT_UNSET_PROPERTY(config.addonOptions.hostLightingOptions, enabled, !!HOST_LIGHTING_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.hostLightingOptions, xinputMode,
        HOST_LIGHTING_XINPUT ? HOST_LIGHTING_XINPUT_MODE_AUTO : HOST_LIGHTING_XINPUT_MODE_OFF);
    INIT_UNSET_PROPERTY(config.addonOptions.hostLightingOptions, allowKeyboardMappingChanges,
        !!HOST_LIGHTING_ALLOW_KEYBOARD_MAPPING_CHANGES);

    // addonOptions.lightingReportOptions
    INIT_UNSET_PROPERTY(config.addonOptions.lightingReportOptions, enabled, !!LIGHTING_REPORT_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.lightingReportOptions, xinputMode,
        LIGHTING_REPORT_XINPUT ? LIGHTING_REPORT_XINPUT_MODE_AUTO : LIGHTING_REPORT_XINPUT_MODE_OFF);

    // addonOptions.gamepadUSBHostOptions
    INIT_UNSET_PROPERTY(config.addonOptions.gamepadUSBHostOptions, enabled, GAMEPAD_USB_HOST_ENABLED)

    // Macro options (always on)
    INIT_UNSET_PROPERTY(config.addonOptions.macroOptions, enabled, true);
    INIT_UNSET_PROPERTY(config.addonOptions.macroOptions, macroBoardLedEnabled, INPUT_MACRO_BOARD_LED_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.macroOptions, deprecatedPin, -1);

    // Set all macros
    for(int i = 0; i < MAX_MACRO_LIMIT; i++) {
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], enabled, 0);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], exclusive, 1);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], interruptible, 1);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], showFrames, 1);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], macroType, MacroType::ON_PRESS);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], useMacroTriggerButton, 0);
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], macroTriggerButton, 0);
        INIT_UNSET_PROPERTY_STR(config.addonOptions.macroOptions.macroList[i], macroLabel, "");
        INIT_UNSET_PROPERTY(config.addonOptions.macroOptions.macroList[i], deprecatedMacroTriggerPin, -1);
    }

    // addonOptions.tg16Options
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, enabled, !!TG16_PAD_ENABLED);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, oePin, TG16_PAD_OE_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, selectPin, TG16_PAD_SELECT_PIN);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, dataPin0, TG16_PAD_DATA_PIN0);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, dataPin1, TG16_PAD_DATA_PIN1);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, dataPin2, TG16_PAD_DATA_PIN2);
    INIT_UNSET_PROPERTY(config.addonOptions.tg16Options, dataPin3, TG16_PAD_DATA_PIN3);
}


// -----------------------------------------------------
// migrations
// used for when we might need to populate configs with
// something *other than* the board defaults
// -----------------------------------------------------

// Don't inline this function, a 64-bit shift at every pin in the list costs flash
static Mask_t __attribute__((noinline)) pinToMask(Pin_t pin)
{
    return isValidPin(pin) ? (Mask_t{1} << pin) : 0;
}

// pins set in the LED and addon options, which are marked as assigned to an addon
// in the GPIO mappings (the peripheral pins are handled in the migration below)
Mask_t ConfigUtils::getAddonPinMask(const Config& config)
{
    const AddonOptions& addonOptions = config.addonOptions;
    Mask_t addonPinMask = 0;

    addonPinMask |= pinToMask(config.ledOptions.dataPin);
    // check if PLED PINs are actually GPIOs or not
    // pledPin used to be used for RGB indexes, so we should only mark the GPIO
    // as assigned to addon if in PWM mode
    if (config.ledOptions.pledType == PLEDType::PLED_TYPE_PWM)
    {
        // fields are being used for PWM, so they are GPIOs; reserve them
        addonPinMask |= pinToMask(config.ledOptions.pledPin1);
        addonPinMask |= pinToMask(config.ledOptions.pledPin2);
        addonPinMask |= pinToMask(config.ledOptions.pledPin3);
        addonPinMask |= pinToMask(config.ledOptions.pledPin4);
    }
    addonPinMask |= pinToMask(addonOptions.analogOptions.analogAdc1PinX);
    addonPinMask |= pinToMask(addonOptions.analogOptions.analogAdc1PinY);
    addonPinMask |= pinToMask(addonOptions.analogOptions.analogAdc2PinX);
    addonPinMask |= pinToMask(addonOptions.analogOptions.analogAdc2PinY);
    addonPinMask |= pinToMask(addonOptions.analogADS1256Options.csPin);
    addonPinMask |= pinToMask(addonOptions.analogADS1256Options.drdyPin);
    addonPinMask |= pinToMask(addonOptions.buzzerOptions.pin);
    addonPinMask |= pinToMask(addonOptions.buzzerOptions.enablePin);
    addonPinMask |= pinToMask(addonOptions.drv8833RumbleOptions.leftMotorPin);
    addonPinMask |= pinToMask(addonOptions.drv8833RumbleOptions.rightMotorPin);
    addonPinMask |= pinToMask(addonOptions.drv8833RumbleOptions.motorSleepPin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.ledPin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.shmupDialPin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.shmupBtn1Pin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.shmupBtn2Pin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.shmupBtn3Pin);
    addonPinMask |= pinToMask(addonOptions.turboOptions.shmupBtn4Pin);
    for (uint8_t toggleIndex = 0; toggleIndex < TURBO_TOGGLE_SLOT_COUNT; toggleIndex++) {
        addonPinMask |= pinToMask(addonOptions.turboOptions.toggleSlots[toggleIndex].pin);
    }
    addonPinMask |= pinToMask(addonOptions.reverseOptions.ledPin);
    addonPinMask |= pinToMask(addonOptions.rotaryOptions.encoderOne.pinA);
    addonPinMask |= pinToMask(addonOptions.rotaryOptions.encoderOne.pinB);
    addonPinMask |= pinToMask(addonOptions.rotaryOptions.encoderTwo.pinA);
    addonPinMask |= pinToMask(addonOptions.rotaryOptions.encoderTwo.pinB);
    for (uint16_t led = 0; led < REACTIVE_LED_COUNT; led++) {
        addonPinMask |= pinToMask(addonOptions.reactiveLEDOptions.leds[led].pin);
    }
    addonPinMask |= pinToMask(addonOptions.snesOptions.clockPin);
    addonPinMask |= pinToMask(addonOptions.snesOptions.latchPin);
    addonPinMask |= pinToMask(addonOptions.snesOptions.dataPin);
    addonPinMask |= pinToMask(addonOptions.tg16Options.oePin);
    addonPinMask |= pinToMask(addonOptions.tg16Options.selectPin);
    addonPinMask |= pinToMask(addonOptions.tg16Options.dataPin0);
    addonPinMask |= pinToMask(addonOptions.tg16Options.dataPin1);
    addonPinMask |= pinToMask(addonOptions.tg16Options.dataPin2);
    addonPinMask |= pinToMask(addonOptions.tg16Options.dataPin3);

    // Set our HE trigger options
    if (addonOptions.heTriggerOptions.enabled) {
        const HETriggerOptions& heOptions = addonOptions.heTriggerOptions;
        addonPinMask |= pinToMask(heOptions.muxADCPin0);
        addonPinMask |= pinToMask(heOptions.muxADCPin1);
        addonPinMask |= pinToMask(heOptions.muxADCPin2);
        addonPinMask |= pinToMask(heOptions.muxADCPin3);
        int muxSelectRows = heOptions.separateSelectPins ? 4 : 1;
        for (int m = 0; m < muxSelectRows; m++) {
            addonPinMask |= pinToMask(heOptions.muxes[m].selectPin0);
            addonPinMask |= pinToMask(heOptions.muxes[m].selectPin1);
            addonPinMask |= pinToMask(heOptions.muxes[m].selectPin2);
            addonPinMask |= pinToMask(heOptions.muxes[m].selectPin3);
        }
    }

    return addonPinMask;
}

// convert core and addon pin mappings to GPIO mapping config
// NOTE: this also handles initializations for a blank config! if/when the deprecated
// pin mappings go away, the remainder of this code should go in there (there was no point
// in duplicating it right now)
void gpioMappingsMigrationCore(Config& config)
{
    PinMappings& deprecatedPinMappings = config.deprecatedPinMappings;
    ExtraButtonOptions& extraButtonOptions = config.addonOptions.deprecatedExtraButtonOptions;
    DualDirectionalOptions& ddiOptions = config.addonOptions.dualDirectionalOptions;
    SliderOptions& jsSliderOptions = config.addonOptions.deprecatedSliderOptions;
    SOCDSliderOptions& socdSliderOptions = config.addonOptions.deprecatedSocdSliderOptions;
    PeripheralOptions& peripheralOptions = config.peripheralOptions;
    KeyboardHostOptions& keyboardHostOptions = config.addonOptions.keyboardHostOptions;
    PSPassthroughOptions& psPassthroughOptions = config.addonOptions.psPassthroughOptions;
    TiltOptions& tiltOptions = config.addonOptions.tiltOptions;
    FocusModeOptions& focusModeOptions = config.addonOptions.focusModeOptions;
    ReverseOptions& reverseOptions = config.addonOptions.reverseOptions;

    const auto gamepadMaskToGpioAction = [&](Mask_t gpMask) -> GpioAction
    {
        switch (gpMask)
        {
            case GAMEPAD_MASK_DU:
                return GpioAction::BUTTON_PRESS_UP;
            case GAMEPAD_MASK_DD:
                return GpioAction::BUTTON_PRESS_DOWN;
            case GAMEPAD_MASK_DL:
                return GpioAction::BUTTON_PRESS_LEFT;
            case GAMEPAD_MASK_DR:
                return GpioAction::BUTTON_PRESS_RIGHT;
            case GAMEPAD_MASK_B1:
                return GpioAction::BUTTON_PRESS_B1;
            case GAMEPAD_MASK_B2:
                return GpioAction::BUTTON_PRESS_B2;
            case GAMEPAD_MASK_B3:
                return GpioAction::BUTTON_PRESS_B3;
            case GAMEPAD_MASK_B4:
                return GpioAction::BUTTON_PRESS_B4;
            case GAMEPAD_MASK_L1:
                return GpioAction::BUTTON_PRESS_L1;
            case GAMEPAD_MASK_R1:
                return GpioAction::BUTTON_PRESS_R1;
            case GAMEPAD_MASK_L2:
                return GpioAction::BUTTON_PRESS_L2;
            case GAMEPAD_MASK_R2:
                return GpioAction::BUTTON_PRESS_R2;
            case GAMEPAD_MASK_S1:
                return GpioAction::BUTTON_PRESS_S1;
            case GAMEPAD_MASK_S2:
                return GpioAction::BUTTON_PRESS_S2;
            case GAMEPAD_MASK_L3:
                return GpioAction::BUTTON_PRESS_L3;
            case GAMEPAD_MASK_R3:
                return GpioAction::BUTTON_PRESS_R3;
            case GAMEPAD_MASK_A1:
                return GpioAction::BUTTON_PRESS_A1;
            case GAMEPAD_MASK_A2:
                return GpioAction::BUTTON_PRESS_A2;
            case AUX_MASK_FUNCTION:
                return GpioAction::BUTTON_PRESS_FN;
            default:
                return GpioAction::NONE;
        }
    };

    // create an array of the old
    GpioAction actions[NUM_BANK0_GPIOS] = {GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
#if NUM_BANK0_GPIOS > 32
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
                                           GpioAction::NONE, GpioAction::NONE, GpioAction::NONE,
#endif
                                           };

    // flag additional pins as being used by an addon not managed here
    const auto markAddonPinIfUsed = [&](Pin_t gpPin) -> void {
        if (isValidPin(gpPin))
            actions[gpPin] = GpioAction::ASSIGNED_TO_ADDON;
    };

    // From Protobuf or Board Config
    const auto fromProtoBuf = [&](bool isInProtobuf, Pin_t *protobufEntry, GpioAction action) -> void {
        // get the core config value for a pin either from protobuf or, failing that, BoardConfig.h
        if (isInProtobuf) {
            if (*protobufEntry >= 0 && *protobufEntry < 30) {
                actions[*protobufEntry] = action;
                *protobufEntry = -1;
            }
        }
    };

    const auto fromBoardConfig = [&](Pin_t pinAssign, GpioAction action) -> void {
        if (actions[pinAssign] == GpioAction::NONE && isValidPin(pinAssign)) {
            actions[pinAssign] = action;
        }
    };

    fromProtoBuf(deprecatedPinMappings.has_pinDpadUp,    &deprecatedPinMappings.pinDpadUp,    GpioAction::BUTTON_PRESS_UP);
    fromProtoBuf(deprecatedPinMappings.has_pinDpadDown,  &deprecatedPinMappings.pinDpadDown,  GpioAction::BUTTON_PRESS_DOWN);
    fromProtoBuf(deprecatedPinMappings.has_pinDpadLeft,  &deprecatedPinMappings.pinDpadLeft,  GpioAction::BUTTON_PRESS_LEFT);
    fromProtoBuf(deprecatedPinMappings.has_pinDpadRight, &deprecatedPinMappings.pinDpadRight, GpioAction::BUTTON_PRESS_RIGHT);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonB1,  &deprecatedPinMappings.pinButtonB1,  GpioAction::BUTTON_PRESS_B1);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonB2,  &deprecatedPinMappings.pinButtonB2,  GpioAction::BUTTON_PRESS_B2);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonB3,  &deprecatedPinMappings.pinButtonB3,  GpioAction::BUTTON_PRESS_B3);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonB4,  &deprecatedPinMappings.pinButtonB4,  GpioAction::BUTTON_PRESS_B4);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonL1,  &deprecatedPinMappings.pinButtonL1,  GpioAction::BUTTON_PRESS_L1);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonR1,  &deprecatedPinMappings.pinButtonR1,  GpioAction::BUTTON_PRESS_R1);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonL2,  &deprecatedPinMappings.pinButtonL2,  GpioAction::BUTTON_PRESS_L2);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonR2,  &deprecatedPinMappings.pinButtonR2,  GpioAction::BUTTON_PRESS_R2);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonS1,  &deprecatedPinMappings.pinButtonS1,  GpioAction::BUTTON_PRESS_S1);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonS2,  &deprecatedPinMappings.pinButtonS2,  GpioAction::BUTTON_PRESS_S2);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonL3,  &deprecatedPinMappings.pinButtonL3,  GpioAction::BUTTON_PRESS_L3);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonR3,  &deprecatedPinMappings.pinButtonR3,  GpioAction::BUTTON_PRESS_R3);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonA1,  &deprecatedPinMappings.pinButtonA1,  GpioAction::BUTTON_PRESS_A1);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonA2,  &deprecatedPinMappings.pinButtonA2,  GpioAction::BUTTON_PRESS_A2);
    fromProtoBuf(deprecatedPinMappings.has_pinButtonFn,  &deprecatedPinMappings.pinButtonFn,  GpioAction::BUTTON_PRESS_FN);

    // convert extra pin mapping to GPIO mapping config
    if (extraButtonOptions.enabled && isValidPin(extraButtonOptions.pin)) {
        // previous config had a value we haven't migrated yet, it can/should apply in the new config
        actions[extraButtonOptions.pin] = gamepadMaskToGpioAction(extraButtonOptions.buttonMap);
        extraButtonOptions.pin = -1;
        extraButtonOptions.enabled = false;
    }

    // convert DDI direction pin mapping to GPIO mapping config
    if (ddiOptions.enabled) {
        fromProtoBuf(ddiOptions.has_deprecatedUpPin,    &ddiOptions.deprecatedUpPin, GpioAction::BUTTON_PRESS_DDI_UP);
        fromProtoBuf(ddiOptions.has_deprecatedDownPin,  &ddiOptions.deprecatedDownPin, GpioAction::BUTTON_PRESS_DDI_DOWN);
        fromProtoBuf(ddiOptions.has_deprecatedLeftPin,  &ddiOptions.deprecatedLeftPin, GpioAction::BUTTON_PRESS_DDI_LEFT);
        fromProtoBuf(ddiOptions.has_deprecatedRightPin, &ddiOptions.deprecatedRightPin, GpioAction::BUTTON_PRESS_DDI_RIGHT);
    }

    // convert JS slider pin mappings to GPIO mapping config
    if (jsSliderOptions.enabled && isValidPin(jsSliderOptions.deprecatedPinSliderOne)) {
        switch (jsSliderOptions.deprecatedModeOne) {
            case DpadMode::DPAD_MODE_DIGITAL: {
                actions[jsSliderOptions.deprecatedPinSliderOne] = GpioAction::SUSTAIN_DP_MODE_DP; break;
            }
            case DpadMode::DPAD_MODE_LEFT_ANALOG: {
                actions[jsSliderOptions.deprecatedPinSliderOne] = GpioAction::SUSTAIN_DP_MODE_LS; break;
            }
            case DpadMode::DPAD_MODE_RIGHT_ANALOG: {
                actions[jsSliderOptions.deprecatedPinSliderOne] = GpioAction::SUSTAIN_DP_MODE_RS; break;
            }
            default: break;
        }
        jsSliderOptions.deprecatedPinSliderOne = -1;
    }
    if (jsSliderOptions.enabled && isValidPin(jsSliderOptions.deprecatedPinSliderTwo)) {
        switch (jsSliderOptions.deprecatedModeTwo) {
            case DpadMode::DPAD_MODE_DIGITAL: {
                actions[jsSliderOptions.deprecatedPinSliderTwo] = GpioAction::SUSTAIN_DP_MODE_DP; break;
            }
            case DpadMode::DPAD_MODE_LEFT_ANALOG: {
                actions[jsSliderOptions.deprecatedPinSliderTwo] = GpioAction::SUSTAIN_DP_MODE_LS; break;
            }
            case DpadMode::DPAD_MODE_RIGHT_ANALOG: {
                actions[jsSliderOptions.deprecatedPinSliderTwo] = GpioAction::SUSTAIN_DP_MODE_RS; break;
            }
            default: break;
        }
        jsSliderOptions.deprecatedPinSliderTwo = -1;
    }
    // convert SOCD slider pin mappings to GPIO mapping config
    if (socdSliderOptions.enabled && isValidPin(socdSliderOptions.deprecatedPinOne)) {
        switch (socdSliderOptions.deprecatedModeOne) {
            case SOCDMode::SOCD_MODE_UP_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinOne] = GpioAction::SUSTAIN_SOCD_MODE_UP_PRIO; break;
            }
            case SOCDMode::SOCD_MODE_NEUTRAL: {
                actions[socdSliderOptions.deprecatedPinOne] = GpioAction::SUSTAIN_SOCD_MODE_NEUTRAL; break;
            }
            case SOCDMode::SOCD_MODE_SECOND_INPUT_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinOne] = GpioAction::SUSTAIN_SOCD_MODE_SECOND_WIN; break;
            }
            case SOCDMode::SOCD_MODE_FIRST_INPUT_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinOne] = GpioAction::SUSTAIN_SOCD_MODE_FIRST_WIN; break;
            }
            case SOCDMode::SOCD_MODE_BYPASS: {
                actions[socdSliderOptions.deprecatedPinOne] = GpioAction::SUSTAIN_SOCD_MODE_BYPASS; break;
            }
            default: break;
        }
        socdSliderOptions.deprecatedPinOne = -1;
    }

    if (socdSliderOptions.enabled && isValidPin(socdSliderOptions.deprecatedPinTwo)) {
        switch (socdSliderOptions.deprecatedModeTwo) {
            case SOCDMode::SOCD_MODE_UP_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinTwo] = GpioAction::SUSTAIN_SOCD_MODE_UP_PRIO; break;
            }
            case SOCDMode::SOCD_MODE_NEUTRAL: {
                actions[socdSliderOptions.deprecatedPinTwo] = GpioAction::SUSTAIN_SOCD_MODE_NEUTRAL; break;
            }
            case SOCDMode::SOCD_MODE_SECOND_INPUT_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinTwo] = GpioAction::SUSTAIN_SOCD_MODE_SECOND_WIN; break;
            }
            case SOCDMode::SOCD_MODE_FIRST_INPUT_PRIORITY: {
                actions[socdSliderOptions.deprecatedPinTwo] = GpioAction::SUSTAIN_SOCD_MODE_FIRST_WIN; break;
            }
            case SOCDMode::SOCD_MODE_BYPASS: {
                actions[socdSliderOptions.deprecatedPinTwo] = GpioAction::SUSTAIN_SOCD_MODE_BYPASS; break;
            }
            default: break;
        }
        socdSliderOptions.deprecatedPinTwo = -1;
    }

    if (focusModeOptions.enabled) {
        fromProtoBuf(focusModeOptions.has_pin, &focusModeOptions.pin, GpioAction::SUSTAIN_FOCUS_MODE);
    }

    if (reverseOptions.enabled) {
        fromProtoBuf(reverseOptions.has_buttonPin, &reverseOptions.buttonPin, GpioAction::BUTTON_PRESS_INPUT_REVERSE);
    }

    // verify that tilt factors are not set to -1
    if (tiltOptions.enabled) {
        if (tiltOptions.factorTilt1LeftX == -1) tiltOptions.factorTilt1LeftX = TILT1_FACTOR_LEFT_X;
        if (tiltOptions.factorTilt1LeftY == -1) tiltOptions.factorTilt1LeftY = TILT1_FACTOR_LEFT_Y;
        if (tiltOptions.factorTilt1RightX == -1) tiltOptions.factorTilt1RightX = TILT1_FACTOR_RIGHT_X;
        if (tiltOptions.factorTilt1RightY == -1) tiltOptions.factorTilt1RightY = TILT1_FACTOR_RIGHT_Y;
        if (tiltOptions.factorTilt2LeftX == -1) tiltOptions.factorTilt2LeftX = TILT2_FACTOR_LEFT_X;
        if (tiltOptions.factorTilt2LeftY == -1) tiltOptions.factorTilt2LeftY = TILT2_FACTOR_LEFT_Y;
        if (tiltOptions.factorTilt2RightX == -1) tiltOptions.factorTilt2RightX = TILT2_FACTOR_RIGHT_X;
        if (tiltOptions.factorTilt2RightY == -1) tiltOptions.factorTilt2RightY = TILT2_FACTOR_RIGHT_Y;

        fromProtoBuf(tiltOptions.has_tilt1Pin, &tiltOptions.tilt1Pin, GpioAction::ANALOG_DIRECTION_MOD_LOW);
        fromProtoBuf(tiltOptions.has_tilt2Pin, &tiltOptions.tilt2Pin, GpioAction::ANALOG_DIRECTION_MOD_HIGH);
        fromProtoBuf(tiltOptions.has_tiltLeftAnalogUpPin, &tiltOptions.tiltLeftAnalogUpPin, GpioAction::ANALOG_DIRECTION_LS_Y_NEG);
        fromProtoBuf(tiltOptions.has_tiltLeftAnalogDownPin, &tiltOptions.tiltLeftAnalogDownPin, GpioAction::ANALOG_DIRECTION_LS_Y_POS);
        fromProtoBuf(tiltOptions.has_tiltLeftAnalogLeftPin, &tiltOptions.tiltLeftAnalogLeftPin, GpioAction::ANALOG_DIRECTION_LS_X_NEG);
        fromProtoBuf(tiltOptions.has_tiltLeftAnalogRightPin, &tiltOptions.tiltLeftAnalogRightPin, GpioAction::ANALOG_DIRECTION_LS_X_POS);
        fromProtoBuf(tiltOptions.has_tiltRightAnalogUpPin, &tiltOptions.tiltRightAnalogUpPin, GpioAction::ANALOG_DIRECTION_RS_Y_NEG);
        fromProtoBuf(tiltOptions.has_tiltRightAnalogDownPin, &tiltOptions.tiltRightAnalogDownPin, GpioAction::ANALOG_DIRECTION_RS_Y_POS);
        fromProtoBuf(tiltOptions.has_tiltRightAnalogLeftPin, &tiltOptions.tiltRightAnalogLeftPin, GpioAction::ANALOG_DIRECTION_RS_X_NEG);
        fromProtoBuf(tiltOptions.has_tiltRightAnalogRightPin, &tiltOptions.tiltRightAnalogRightPin, GpioAction::ANALOG_DIRECTION_RS_X_POS);
    }

    // Assign all potential board config pins
    GpioAction boardConfig[NUM_BANK0_GPIOS] = {GPIO_PIN_00, GPIO_PIN_01, GPIO_PIN_02,
											   GPIO_PIN_03, GPIO_PIN_04, GPIO_PIN_05,
                                               GPIO_PIN_06, GPIO_PIN_07, GPIO_PIN_08,
                                               GPIO_PIN_09, GPIO_PIN_10, GPIO_PIN_11,
                                               GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14,
                                               GPIO_PIN_15, GPIO_PIN_16, GPIO_PIN_17,
                                               GPIO_PIN_18, GPIO_PIN_19, GPIO_PIN_20,
                                               GPIO_PIN_21, GPIO_PIN_22, GPIO_PIN_23,
                                               GPIO_PIN_24, GPIO_PIN_25, GPIO_PIN_26,
                                               GPIO_PIN_27, GPIO_PIN_28, GPIO_PIN_29,
#if NUM_BANK0_GPIOS > 32
                                               GPIO_PIN_30, GPIO_PIN_31, GPIO_PIN_32,
                                               GPIO_PIN_33, GPIO_PIN_34, GPIO_PIN_35,
                                               GPIO_PIN_36, GPIO_PIN_37, GPIO_PIN_38,
                                               GPIO_PIN_39, GPIO_PIN_40, GPIO_PIN_41,
                                               GPIO_PIN_42, GPIO_PIN_43, GPIO_PIN_44,
                                               GPIO_PIN_45, GPIO_PIN_46, GPIO_PIN_47,
#endif
                                               };

    // If we didn't import from protobuf, import from boardconfig
    for(unsigned int i = 0; i < NUM_BANK0_GPIOS; i++) {
        fromBoardConfig(i, boardConfig[i]);
    }

    // migrate I2C addons to use peripheral manager
    if (!peripheralOptions.blockI2C0.enabled && (
            (config.displayOptions.enabled && (config.displayOptions.deprecatedI2cBlock == 0)) ||
            (config.addonOptions.analogADS1219Options.enabled && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 0)) ||
            (config.addonOptions.wiiOptions.enabled && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 0))
        )
    ) {
        peripheralOptions.blockI2C0.enabled = (
            (config.displayOptions.enabled && (config.displayOptions.deprecatedI2cBlock == 0)) |
            (config.addonOptions.analogADS1219Options.enabled && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 0)) |
            (config.addonOptions.wiiOptions.enabled && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 0)) |
            (!!I2C0_ENABLED)
        );

        // pin configuration
        peripheralOptions.blockI2C0.sda = (
            isValidPin(config.displayOptions.deprecatedI2cSDAPin) && (config.displayOptions.deprecatedI2cBlock == 0) ?
            config.displayOptions.deprecatedI2cSDAPin :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSDAPin) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 0) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSDAPin :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSDAPin) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 0) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSDAPin :
                    I2C0_PIN_SDA
                )
            )
        );
        markAddonPinIfUsed(peripheralOptions.blockI2C0.sda);

        peripheralOptions.blockI2C0.scl = (
            isValidPin(config.displayOptions.deprecatedI2cSCLPin) && (config.displayOptions.deprecatedI2cBlock == 0) ?
            config.displayOptions.deprecatedI2cSCLPin :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSCLPin) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 0) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSCLPin :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSCLPin) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 0) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSCLPin :
                    I2C0_PIN_SCL
                )
            )
        );
        markAddonPinIfUsed(peripheralOptions.blockI2C0.scl);

        // option configuration
        peripheralOptions.blockI2C0.speed = (
            isValidPin(config.displayOptions.deprecatedI2cSpeed) && (config.displayOptions.deprecatedI2cBlock == 0) ?
            config.displayOptions.deprecatedI2cSpeed :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSpeed) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 0) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSpeed :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSpeed) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 0) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSpeed :
                    I2C0_SPEED
                )
            )
        );
    }

    if (!peripheralOptions.blockI2C1.enabled && (
            (config.displayOptions.enabled && (config.displayOptions.deprecatedI2cBlock == 1)) ||
            (config.addonOptions.analogADS1219Options.enabled && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 1)) ||
            (config.addonOptions.wiiOptions.enabled && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 1))
        )
    ) {
        peripheralOptions.blockI2C1.enabled = (
            (config.displayOptions.enabled && (config.displayOptions.deprecatedI2cBlock == 1)) |
            (config.addonOptions.analogADS1219Options.enabled && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 1)) |
            (config.addonOptions.wiiOptions.enabled && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 1)) |
            (!!I2C1_ENABLED)
        );

        // pin configuration
        peripheralOptions.blockI2C1.sda = (
            isValidPin(config.displayOptions.deprecatedI2cSDAPin) && (config.displayOptions.deprecatedI2cBlock == 1) ?
            config.displayOptions.deprecatedI2cSDAPin :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSDAPin) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 1) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSDAPin :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSDAPin) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 1) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSDAPin :
                    I2C1_PIN_SDA
                )
            )
        );
        markAddonPinIfUsed(peripheralOptions.blockI2C1.sda);

        peripheralOptions.blockI2C1.scl = (
            isValidPin(config.displayOptions.deprecatedI2cSCLPin) && (config.displayOptions.deprecatedI2cBlock == 1) ?
            config.displayOptions.deprecatedI2cSCLPin :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSCLPin) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 1) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSCLPin :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSCLPin) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 1) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSCLPin :
                    I2C1_PIN_SCL
                )
            )
        );
        markAddonPinIfUsed(peripheralOptions.blockI2C1.scl);

        // option configuration
        peripheralOptions.blockI2C1.speed = (
            isValidPin(config.displayOptions.deprecatedI2cSpeed) && (config.displayOptions.deprecatedI2cBlock == 1) ?
            config.displayOptions.deprecatedI2cSpeed :
            (
                isValidPin(config.addonOptions.analogADS1219Options.deprecatedI2cSpeed) && (config.addonOptions.analogADS1219Options.deprecatedI2cBlock == 1) ?
                config.addonOptions.analogADS1219Options.deprecatedI2cSpeed :
                (
                    isValidPin(config.addonOptions.wiiOptions.deprecatedI2cSpeed) && (config.addonOptions.wiiOptions.deprecatedI2cBlock == 1) ?
                    config.addonOptions.wiiOptions.deprecatedI2cSpeed :
                    I2C1_SPEED
                )
            )
        );
    }

    // migrate USB addons to use peripheral manager
    if (!peripheralOptions.blockUSB0.enabled && (keyboardHostOptions.enabled || psPassthroughOptions.enabled)) {
        peripheralOptions.blockUSB0.enabled = keyboardHostOptions.enabled | psPassthroughOptions.enabled | false;

        if (peripheralOptions.blockUSB0.enabled) {
            peripheralOptions.blockUSB0.enable5v = (
                isValidPin(keyboardHostOptions.deprecatedPin5V) ?
                keyboardHostOptions.deprecatedPin5V :
                (
                    isValidPin(psPassthroughOptions.deprecatedPin5V) ?
                    psPassthroughOptions.deprecatedPin5V :
                    -1
                )
            );
            markAddonPinIfUsed(peripheralOptions.blockUSB0.enable5v);

            peripheralOptions.blockUSB0.dp = (
                isValidPin(keyboardHostOptions.deprecatedPinDplus) ?
                keyboardHostOptions.deprecatedPinDplus :
                (
                    isValidPin(psPassthroughOptions.deprecatedPinDplus) ?
                    psPassthroughOptions.deprecatedPinDplus :
                    -1
                )
            );
            markAddonPinIfUsed(peripheralOptions.blockUSB0.dp);
            if (isValidPin(peripheralOptions.blockUSB0.dp))
                actions[peripheralOptions.blockUSB0.dp+1] = GpioAction::ASSIGNED_TO_ADDON;
        }
    }

    const Mask_t addonPinMask = ConfigUtils::getAddonPinMask(config);
    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
        if (addonPinMask & (Mask_t{1} << pin))
            actions[pin] = GpioAction::ASSIGNED_TO_ADDON;
        config.gpioMappings.pins[pin].action = actions[pin];
    }
    // reminder that this must be set or else nanopb won't retain anything
    config.gpioMappings.pins_count = NUM_BANK0_GPIOS;

    config.migrations.gpioMappingsMigrated = true;
}

// if the user previously had the JS slider addon enabled, copy its default to the
// core gamepad setting, since the functionality is within the core now
void migrateJSliderToCore(Config& config)
{
    if (config.addonOptions.deprecatedSliderOptions.enabled) {
        config.gamepadOptions.dpadMode = config.addonOptions.deprecatedSliderOptions.deprecatedModeDefault;
        config.addonOptions.deprecatedSliderOptions.enabled = false;
    }
}

void migrateSOCDSliderToCore(Config& config)
{
    if (config.addonOptions.deprecatedSocdSliderOptions.enabled) {
        config.gamepadOptions.socdMode = config.addonOptions.deprecatedSocdSliderOptions.deprecatedModeDefault;
        config.addonOptions.deprecatedSocdSliderOptions.enabled = false;
    }
}

// populate the alternative gpio mapping sets, aka profiles, with
// the old values or whatever is in the core mappings
// NOTE: this also handles initializations for a blank config! if/when the deprecated
// pin mappings go away, the remainder of this code should go in there (there was no point
// in duplicating it right now)
void gpioMappingsMigrationProfiles(Config& config)
{
    AlternativePinMappings* deprecatedAlts = config.profileOptions.deprecatedAlternativePinMappings;

    const auto assignProfilePinIfUsed = [&](uint8_t profileNum, Pin_t profilePin, GpioAction action) -> void {
        if (isValidPin(profilePin)) {
            config.profileOptions.gpioMappingsSets[profileNum].pins[profilePin].action = action;
        }
    };

    for (uint8_t profileNum = 0; profileNum <= MAX_PROFILES-2; profileNum++) {
        for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
            config.profileOptions.gpioMappingsSets[profileNum].pins[pin].action = config.gpioMappings.pins[pin].action;
        }
        // only check protobuf if profiles are defined
        if (profileNum < config.profileOptions.deprecatedAlternativePinMappings_count) {
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonB1,  GpioAction::BUTTON_PRESS_B1);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonB2,  GpioAction::BUTTON_PRESS_B2);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonB3,  GpioAction::BUTTON_PRESS_B3);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonB4,  GpioAction::BUTTON_PRESS_B4);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonL1,  GpioAction::BUTTON_PRESS_L1);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonR1,  GpioAction::BUTTON_PRESS_R1);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonL2,  GpioAction::BUTTON_PRESS_L2);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinButtonR2,  GpioAction::BUTTON_PRESS_R2);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinDpadUp,    GpioAction::BUTTON_PRESS_UP);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinDpadDown,  GpioAction::BUTTON_PRESS_DOWN);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinDpadLeft,  GpioAction::BUTTON_PRESS_LEFT);
            assignProfilePinIfUsed(profileNum, deprecatedAlts[profileNum].pinDpadRight, GpioAction::BUTTON_PRESS_RIGHT);
        }

        // reminder that this must be set or else nanopb won't retain anything
        config.profileOptions.gpioMappingsSets[profileNum].pins_count = NUM_BANK0_GPIOS;
    }
    // reminder that this must be set or else nanopb won't retain anything
    config.profileOptions.gpioMappingsSets_count = 5;

    config.migrations.buttonProfilesMigrated = true;
}

void migrateTurboPinToGpio(Config& config) {
    // Features converted here must set their previous deprecated pin/set value as well (pin = -1)
    TurboOptions & turboOptions = config.addonOptions.turboOptions;

    // Convert turbo pin mapping to GPIO mapping config
    if (turboOptions.enabled && isValidPin(turboOptions.deprecatedButtonPin)) {
        Pin_t pin = turboOptions.deprecatedButtonPin;
        // previous config had a value we haven't migrated yet, it can/should apply in the new config
        config.gpioMappings.pins[pin].action = GpioAction::BUTTON_PRESS_TURBO;
        for (uint8_t profileNum = 0; profileNum <= MAX_PROFILES-2; profileNum++) {
            config.profileOptions.gpioMappingsSets[profileNum].pins[pin].action = GpioAction::BUTTON_PRESS_TURBO;
        }
        turboOptions.deprecatedButtonPin = -1; // set our turbo options to -1 for subsequent calls
    }

    // Make sure we set PWM mode if we are using led pin
    if ( turboOptions.turboLedType == PLED_TYPE_NONE && isValidPin(turboOptions.ledPin) ) {
        turboOptions.turboLedType = PLED_TYPE_PWM;
    }
}

// 0.7.x stored brightness as a step out of ledOptions.brightnessSteps (default 5).
// Current firmware uses a fixed 10 steps, so rescale to keep the same output.
void migrateBrightnessSteps(Config& config) {
    if (!config.ledOptions.has_brightnessSteps)
        return;

    const uint32_t oldSteps = config.ledOptions.brightnessSteps;
    const uint32_t newSteps = AnimationStation::getInstance().getBrightnessSteps();

    if (config.animationOptions.has_brightness && oldSteps > 0 && oldSteps != newSteps) {
        uint32_t scaled = (config.animationOptions.brightness * newSteps + oldSteps / 2) / oldSteps;
        config.animationOptions.brightness = std::min(scaled, newSteps);
    }

    // One-shot: drop the deprecated field so this never runs again
    config.ledOptions.has_brightnessSteps = false;
    config.ledOptions.brightnessSteps = 0;
}

void migrateAuthenticationMethods(Config& config) {
    // Auth migrations
    GamepadOptions & gamepadOptions = config.gamepadOptions;
    PS4Options & ps4Options = config.addonOptions.ps4Options;
    PSPassthroughOptions & psPassthroughOptions = config.addonOptions.psPassthroughOptions;
    XBOnePassthroughOptions & xbonePassthroughOptions = config.addonOptions.xbonePassthroughOptions;

    if ( ps4Options.enabled == true ) { // PS4-Mode "on", assume keys are loaded, do not change modes
        gamepadOptions.ps4AuthType = InputModeAuthType::INPUT_MODE_AUTH_TYPE_KEYS;
        ps4Options.enabled = false; // disable PS4-Mode add-on permanently
    }

    if ( psPassthroughOptions.enabled == true ) { // PS5 add-on "on", USB pass through, update ps4->ps5 boot
        gamepadOptions.ps5AuthType = InputModeAuthType::INPUT_MODE_AUTH_TYPE_USB;
        // If current mode is PS4, update to PS5
        if ( gamepadOptions.inputMode == INPUT_MODE_PS4 ) {
            gamepadOptions.inputMode = INPUT_MODE_PS5;
        }
        // Also update our boot mode from PS4 to PS5 if set
        int32_t * bootModes[8] = { &config.gamepadOptions.inputModeB1, &config.gamepadOptions.inputModeB2,
            &config.gamepadOptions.inputModeB3, &config.gamepadOptions.inputModeB4,
            &config.gamepadOptions.inputModeL1, &config.gamepadOptions.inputModeL2,
            &config.gamepadOptions.inputModeR1, &config.gamepadOptions.inputModeR2};
        for(int32_t i = 0; i < 8; i++ ) {
            if ( *bootModes[i] == INPUT_MODE_PS4 ) {
                *bootModes[i] = INPUT_MODE_PS5; // modify ps4 -> ps5
            }
        }
        psPassthroughOptions.enabled = false; // disable PS-Passthrough add-on permanently
    }

    if ( xbonePassthroughOptions.enabled == true ) { // Xbox One add-on "on", USB pass through is assumed
        xbonePassthroughOptions.enabled = false; // disable and go on our way
    }
}

// enable profiles that have real data in them (profile 1 is always enabled)
// note that profiles 2-4 are no longer populated with profile 1's data on a fresh
// config, and this is checking previous configs with non-copy mappings to enable them
void profileEnabledFlagsMigration(Config& config) {
    config.gpioMappings.enabled = true;
    for (uint8_t profileNum = 0; profileNum < config.profileOptions.gpioMappingsSets_count; profileNum++) {
        if (!config.profileOptions.gpioMappingsSets[profileNum].pins_count) {
            // uninitialized profile, skip it and leave it disabled
            config.profileOptions.gpioMappingsSets[profileNum].enabled = false;
            continue;
        }
        for (uint8_t pinNum = 0; pinNum < config.gpioMappings.pins_count; pinNum++) {
            // check each pin: if the alt. mapping pin is different than the base (profile 1)
            // mapping, enable the profile and check the next one
            if (config.gpioMappings.pins[pinNum].action !=
                        config.profileOptions.gpioMappingsSets[profileNum].pins[pinNum].action ||
                    config.gpioMappings.pins[pinNum].customButtonMask !=
                        config.profileOptions.gpioMappingsSets[profileNum].pins[pinNum].customButtonMask ||
                    config.gpioMappings.pins[pinNum].customDpadMask !=
                        config.profileOptions.gpioMappingsSets[profileNum].pins[pinNum].customDpadMask) {
                config.profileOptions.gpioMappingsSets[profileNum].enabled = true;
                break;
            }
        }
    }
    config.migrations.profileEnabledFlagsMigrated = true;
}

void heTriggerSelectPinsMigration(Config& config) {
    // Migrate the legacy shared select pins (selectPin0-3) into muxes[0]
    HETriggerOptions& heOptions = config.addonOptions.heTriggerOptions;
    if (heOptions.has_selectPin0) {
        heOptions.muxes[0].selectPin0 = heOptions.selectPin0;
        heOptions.muxes[0].has_selectPin0 = true;
    }
    if (heOptions.has_selectPin1) {
        heOptions.muxes[0].selectPin1 = heOptions.selectPin1;
        heOptions.muxes[0].has_selectPin1 = true;
    }
    if (heOptions.has_selectPin2) {
        heOptions.muxes[0].selectPin2 = heOptions.selectPin2;
        heOptions.muxes[0].has_selectPin2 = true;
    }
    if (heOptions.has_selectPin3) {
        heOptions.muxes[0].selectPin3 = heOptions.selectPin3;
        heOptions.muxes[0].has_selectPin3 = true;
    }
    config.migrations.heTriggerSelectPinsMigrated = true;
}

static bool savedBeforeV080(const Config& config) {
    if (!config.has_boardVersion)
        return true;
    const char* version = config.boardVersion;
    if (*version == 'v' || *version == 'V')
        version++;
    int major = 0, minor = 0;
    if (sscanf(version, "%d.%d", &major, &minor) != 2)
        return false;
    return major == 0 && minor < 8;
}

static float smoothingFactorToStrength(float factor) {
    if (factor >= 1000.0f)
        return 0.0f;
    if (factor <= 0.01f)
        return 10.0f;
    return std::min(10.0f, std::max(0.0f, roundf(6.0f - 2.0f * log10f(factor))));
}

void normalizeBootModePinMasks(Config& config) {
    BootModeOptions& bootModeOptions = config.bootModeOptions;
    if (bootModeOptions.webConfigPinMask == 0xFFFFFFFFu)
        bootModeOptions.webConfigPinMask = 0;
    if (bootModeOptions.usbModePinMask == 0xFFFFFFFFu)
        bootModeOptions.usbModePinMask = 0;
}

void migrateAnalogSmoothing(Config& config) {
    AnalogOptions& analogOptions = config.addonOptions.analogOptions;
    if (analogOptions.has_smoothing_factor)
        analogOptions.smoothing_factor = smoothingFactorToStrength(analogOptions.smoothing_factor);
    if (analogOptions.has_smoothing_factor2)
        analogOptions.smoothing_factor2 = smoothingFactorToStrength(analogOptions.smoothing_factor2);
}

void migrateMacroPinsToGpio(Config& config) {
    // Convert Macro pin mapping to GPIO mapping configs
    MacroOptions & macroOptions = config.addonOptions.macroOptions;
    if (macroOptions.has_deprecatedPin && isValidPin(macroOptions.deprecatedPin) ) {
        Pin_t pin = macroOptions.deprecatedPin;
        config.gpioMappings.pins[pin].action = GpioAction::BUTTON_PRESS_MACRO;
        for (uint8_t profileNum = 0; profileNum <= MAX_PROFILES-2; profileNum++) {
            config.profileOptions.gpioMappingsSets[profileNum].pins[pin].action = GpioAction::BUTTON_PRESS_MACRO;
        }
        macroOptions.deprecatedPin = -1; // set our turbo options to -1 for subsequent calls
        macroOptions.has_deprecatedPin = false;
    }

    if ( macroOptions.macroList_count == MAX_MACRO_LIMIT ) {
        const static GpioAction actionList[6] = { GpioAction::BUTTON_PRESS_MACRO_1, GpioAction::BUTTON_PRESS_MACRO_2,
                                                    GpioAction::BUTTON_PRESS_MACRO_3, GpioAction::BUTTON_PRESS_MACRO_4,
                                                    GpioAction::BUTTON_PRESS_MACRO_5, GpioAction::BUTTON_PRESS_MACRO_6 };
        for(int i = 0; i < MAX_MACRO_LIMIT; i++ ) {
            if ( macroOptions.macroList[i].has_deprecatedMacroTriggerPin &&
                    isValidPin(macroOptions.macroList[i].deprecatedMacroTriggerPin) ) {
                Pin_t pin = macroOptions.macroList[i].deprecatedMacroTriggerPin;
                config.gpioMappings.pins[pin].action = actionList[i];
                for (uint8_t profileNum = 0; profileNum <= MAX_PROFILES-2; profileNum++) {
                    config.profileOptions.gpioMappingsSets[profileNum].pins[pin].action = actionList[i];
                }
                macroOptions.macroList[i].deprecatedMacroTriggerPin = -1; // set our turbo options to -1 for subsequent calls
                macroOptions.macroList[i].has_deprecatedMacroTriggerPin = false;
            }
        }
    }
}

// populate existing configurations' buttonsMask and auxMask to mirror behavior
// from the behavior before this code merged. totally new configs get their
// board defaults via initUnsetPropertiesWithDefaults
void hotkeysMigration(Config& config)
{
    HotkeyOptions& hotkeys = config.hotkeyOptions;

    // if dpadMask is defined and buttonsMask and auxMask aren't, then this
    // hotkey was saved at least once in the past when the button shortcut was
    // known as F1/F2, so they should be made to reflect the
    // previously-hardcoded values for those hotkeys

    // F1 == S1 | S2, no Fn
    if (hotkeys.hotkey01.has_dpadMask && (!hotkeys.hotkey01.has_auxMask || !hotkeys.hotkey01.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey01, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey01, buttonsMask, GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
    }
    if (hotkeys.hotkey02.has_dpadMask && (!hotkeys.hotkey02.has_auxMask || !hotkeys.hotkey02.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey02, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey02, buttonsMask, GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
    }
    if (hotkeys.hotkey03.has_dpadMask && (!hotkeys.hotkey03.has_auxMask || !hotkeys.hotkey03.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey03, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey03, buttonsMask, GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
    }
    if (hotkeys.hotkey04.has_dpadMask && (!hotkeys.hotkey04.has_auxMask || !hotkeys.hotkey04.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey04, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey04, buttonsMask, GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
    }

    // F2 == S2 | A1, no Fn
    if (hotkeys.hotkey05.has_dpadMask && (!hotkeys.hotkey05.has_auxMask || !hotkeys.hotkey05.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey05, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey05, buttonsMask, GAMEPAD_MASK_S2 | GAMEPAD_MASK_A1);
    }
    if (hotkeys.hotkey06.has_dpadMask && (!hotkeys.hotkey06.has_auxMask || !hotkeys.hotkey06.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey06, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey06, buttonsMask, GAMEPAD_MASK_S2 | GAMEPAD_MASK_A1);
    }
    if (hotkeys.hotkey07.has_dpadMask && (!hotkeys.hotkey07.has_auxMask || !hotkeys.hotkey07.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey07, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey07, buttonsMask, GAMEPAD_MASK_S2 | GAMEPAD_MASK_A1);
    }
    if (hotkeys.hotkey08.has_dpadMask && (!hotkeys.hotkey08.has_auxMask || !hotkeys.hotkey08.has_buttonsMask)) {
	INIT_UNSET_PROPERTY(hotkeys.hotkey08, auxMask, 0);
	INIT_UNSET_PROPERTY(hotkeys.hotkey08, buttonsMask, GAMEPAD_MASK_S2 | GAMEPAD_MASK_A1);
    }

    config.migrations.hotkeysMigrated = true;
}

// -----------------------------------------------------
// Loading / Saving
// -----------------------------------------------------

// We put a ConfigFooter struct at the end of the flash area reserved for FlashPROM. It contains a magicvalue, the size
// of the serialized config data and a CRC of that data. This information allows us to both locate and verify the stored
// data. The serialized data is located directly before the footer:
//
//                       FlashPROM block
// ┌────────────────────────────┴─────────────────────────────┐
// ┌──────────────┬────────────────────────────────────┬──────┐
// │Unused memory │Protobuf data                       │Footer│
// └──────────────┴────────────────────────────────────┴──────┘
//
struct ConfigFooter
{
    uint32_t dataSize;
    uint32_t dataCrc;
    uint32_t magic;

    bool operator==(const ConfigFooter& other) const
    {
        return
            dataSize == other.dataSize &&
            dataCrc == other.dataCrc &&
            magic == other.magic;
    }
};

static const uint32_t FOOTER_MAGIC = 0xd2f1e365;

// Verify that the maximum size of the serialized Config object fits into the allocated flash block
#if defined(Config_size)
    static_assert(Config_size + sizeof(ConfigFooter) <= EEPROM_SIZE_BYTES, "Maximum size of Config exceeds the maximum size allocated for FlashPROM");
#else
    #error "Maximum size of Config cannot be determined statically, make sure that you do not use any dynamically sized arrays or strings"
#endif

static_assert(std::size(GpioMappings{}.pins) >= NUM_BANK0_GPIOS, "GpioMappings.pins max_count is smaller than NUM_BANK0_GPIOS for this platform");

static bool loadConfigInner(Config& config)
{
    config = Config Config_init_zero;

    const uint8_t* flashEnd = reinterpret_cast<const uint8_t*>(EEPROM_ADDRESS_START) + EEPROM_SIZE_BYTES;
    ConfigFooter footer;
    memcpy(&footer, flashEnd - sizeof(ConfigFooter), sizeof(footer));

    // Check for presence of magic value
    if (footer.magic != FOOTER_MAGIC)
    {
        return false;
    }

        // Check if dataSize exceeds the reserved space
    if (footer.dataSize > EEPROM_SIZE_BYTES - sizeof(ConfigFooter))
    {
        return false;
    }

    const uint8_t* dataPtr = flashEnd - sizeof(ConfigFooter) - footer.dataSize;

    // Verify CRC32 hash
    if (CRC32::calculate(dataPtr, footer.dataSize) != footer.dataCrc)
    {
        return false;
    }

    // We are now sufficiently confident that the data is valid so we run the deserialization
    pb_istream_t inputStream = pb_istream_from_buffer(dataPtr, footer.dataSize);
    return pb_decode(&inputStream, Config_fields, &config);
}

void ConfigUtils::load(Config& config)
{
    // First try to load from Protobuf storage, if that fails fall back to legacy storage.
    const bool loaded = loadConfigInner(config) || fromLegacyStorage(config);

    if (!loaded)
    {
        // We could neither deserialize Protobuf config data nor legacy config data.
        // We are probably dealing with a new device and therefore initialize the config to default values.
        config = Config Config_init_default;
    }

    // Must run before boardVersion is updated below
    const bool analogSmoothingNeedsMigration = loaded && savedBeforeV080(config);

    // run migrations
    if (!config.migrations.hotkeysMigrated)
        hotkeysMigration(config);

    if (loaded && savedBeforeV080(config))
        migrateBrightnessSteps(config);

    // Make sure that fields that were not deserialized are properly initialized.
    // They were probably added with a newer version of the firmware.
    initUnsetPropertiesWithDefaults(config);

    // Migrate legacy HE Trigger shared select pins into muxes[0]
    if (!config.migrations.heTriggerSelectPinsMigrated)
        heTriggerSelectPinsMigration(config);

    // Run migrations that need to happen after initUnset...
    // ProtoBuf && Board Config settings are loaded here
    if (!config.migrations.gpioMappingsMigrated)
        gpioMappingsMigrationCore(config);

    // Run migration to enable or disable pre-existing profiles
    if (!config.migrations.profileEnabledFlagsMigrated)
        profileEnabledFlagsMigration(config);

    // following migrations are simple enough to not need a protobuf boolean to track
    // Migrate turbo into GpioMappings
    migrateTurboPinToGpio(config);
    // Migrate PS4/PS5/XBone authentication methods to new organization
    migrateAuthenticationMethods(config);
    // Macro pins to gpio
    migrateMacroPinsToGpio(config);
    // Migrate old JS slider add-on to core
    migrateJSliderToCore(config);
    migrateSOCDSliderToCore(config);
    if (analogSmoothingNeedsMigration)
        migrateAnalogSmoothing(config);
    normalizeBootModePinMasks(config);

    // Update boardVersion, in case we migrated from an older version
    strncpy(config.boardVersion, GP2040VERSION, sizeof(config.boardVersion));
    config.boardVersion[sizeof(config.boardVersion) - 1] = '\0';
    config.has_boardVersion = true;

    // Save, to make sure we persist any performed migration steps
    save(config);
}

static void setHasFlags(const pb_msgdesc_t* fields, void* s)
{
    pb_field_iter_t iter;
    if (!pb_field_iter_begin(&iter, fields, s))
    {
        return;
    }

    do
    {
        // Not implemented for extension fields
        assert(PB_LTYPE(iter.type) != PB_LTYPE_EXTENSION);

        switch (PB_HTYPE(iter.type))
        {
            case PB_HTYPE_OPTIONAL:
            {
                *reinterpret_cast<bool*>(iter.pSize) = true;

                // Recurse into sub-messages
                if (PB_LTYPE(iter.type) == PB_LTYPE_SUBMESSAGE)
                {
                    assert(iter.submsg_desc);
                    assert(iter.pData);

                    setHasFlags(iter.submsg_desc, iter.pData);
                }
                break;
            }

            case PB_HTYPE_REPEATED:
            {
                // Recurse into sub-messages
                if (PB_LTYPE(iter.type) == PB_LTYPE_SUBMESSAGE)
                {
                    assert(iter.submsg_desc);
                    assert(iter.pData);
                    assert(iter.pSize);

                    const pb_size_t array_size = *reinterpret_cast<pb_size_t*>(iter.pSize);
                    pb_byte_t* item_ptr = reinterpret_cast<pb_byte_t*>(iter.pData);
                    for (pb_size_t index = 0; index < array_size; ++index)
                    {
                        setHasFlags(iter.submsg_desc, item_ptr);
                        item_ptr += iter.data_size;
                    }
                }
                break;
            }

            default:
                // We do not support any other htypes of fields
                assert(false);
                continue;
        }
    } while (pb_field_iter_next(&iter));
}

bool ConfigUtils::save(Config& config)
{
    // We only allow saves from core0. Saves from core1 have to be marshalled to core0.
    assert(get_core_num() == 0);
    if (get_core_num() != 0)
    {
        return false;
    }

    // Set all has_XXX flags to true, we want to save all fields.
    // If we didn't do this we would have to remember to set the has_XXX flag manually whenever we change a field from
    // its default value.
    setHasFlags(Config_fields, &config);

    // An LED preview runs on the test profile; save the user's profile instead
    AnimationStation& animStation = AnimationStation::getInstance();
    const int32_t activeProfileIndex = config.animationOptions.baseProfileIndex;
    if (animStation.IsTestModeActive())
        config.animationOptions.baseProfileIndex = animStation.GetSavedMode();

    // Encode the data directly into the cache of FlashPROM
    pb_ostream_t outputStream = pb_ostream_from_buffer(EEPROM.writeCache, EEPROM_SIZE_BYTES - sizeof(ConfigFooter));
    const bool encoded = pb_encode(&outputStream, Config_fields, &config);
    config.animationOptions.baseProfileIndex = activeProfileIndex;
    if (!encoded)
    {
        return false;
    }

    // Create the new footer
    ConfigFooter newFooter;
    newFooter.dataSize = outputStream.bytes_written;
    newFooter.dataCrc = CRC32::calculate(EEPROM.writeCache, newFooter.dataSize);
    newFooter.magic = FOOTER_MAGIC;

    // The data has changed when the footer content has changed. Only then do we acutally need to save.
    ConfigFooter oldFooter;
    memcpy(&oldFooter, EEPROM.writeCache + EEPROM_SIZE_BYTES - sizeof(ConfigFooter), sizeof(oldFooter));
    if (newFooter == oldFooter)
    {
        // The data has not changed, no saving neccessary.
        return true;
    }

    // Write the footer
    memcpy(EEPROM.writeCache + EEPROM_SIZE_BYTES - sizeof(ConfigFooter), &newFooter, sizeof(newFooter));

    // Move the encoded data in memory down to the footer
    memmove(EEPROM.writeCache + EEPROM_SIZE_BYTES - sizeof(ConfigFooter) - newFooter.dataSize, EEPROM.writeCache, newFooter.dataSize);
    memset(EEPROM.writeCache, 0, EEPROM_SIZE_BYTES - sizeof(ConfigFooter) - newFooter.dataSize);

    EEPROM.commit();

    return true;
}

// -----------------------------------------------------
// To JSON
// -----------------------------------------------------

// Low enough to stay negative at every level
static constexpr int COMPACT_JSON = -100;

// A negative level is for compact JSON, without any whitespace
static void __attribute__((noinline)) startLine(std::string& str, int level)
{
    if (level < 0) return;
    str.push_back('\n');
    str.append(static_cast<std::string::size_type>(level), '\t');
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendQuoted(std::string& str, const char* value)
{
    str.push_back('"');
    for (; *value != '\0'; ++value)
    {
        const unsigned char c = *value;
        if (c == '"' || c == '\\')
        {
            str.push_back('\\');
            str.push_back(c);
        }
        else if (c < 0x20)
        {
            char escaped[7];
            snprintf(escaped, sizeof(escaped), "\\u%04x", c);
            str.append(escaped);
        }
        else
        {
            str.push_back(c);
        }
    }
    str.push_back('"');
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, bool value)
{
    str.append(value ? "true" : "false");
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, double value)
{
    str.append(std::to_string(value));
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, float value)
{
    str.append(std::to_string(value));
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, int32_t value)
{
    str.append(std::to_string(value));
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, uint32_t value)
{
    str.append(std::to_string(value));
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, int64_t value)
{
    str.append(std::to_string(value));
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) appendAsString(std::string& str, uint64_t value)
{
    str.append(std::to_string(value));
}

// Set while measuring: the text of the previous field is then counted and dropped
static size_t* measuredSize = nullptr;

// Don't inline this function, it is called for every field
static void __attribute__((noinline)) startField(std::string& str, const char* fieldname, bool& firstField, int level)
{
    if (measuredSize)
    {
        *measuredSize += str.size();
        str.clear();
    }
    if (!firstField) str.push_back(',');
    firstField = false;
    startLine(str, level);
    str.push_back('"');
    str.append(fieldname);
    str.append("\": ");
}

#define TO_JSON_ENUM(fieldname, submessageType) appendAsString(str, static_cast<int32_t>(s.fieldname));
#define TO_JSON_UENUM(fieldname, submessageType) appendAsString(str, static_cast<uint32_t>(s.fieldname));
#define TO_JSON_DOUBLE(fieldname, submessageType) appendAsString(str, static_cast<double>(s.fieldname));
#define TO_JSON_FLOAT(fieldname, submessageType) appendAsString(str, static_cast<float>(s.fieldname));
#define TO_JSON_INT32(fieldname, submessageType) appendAsString(str, s.fieldname);
#define TO_JSON_UINT32(fieldname, submessageType) appendAsString(str, static_cast<uint32_t>(s.fieldname));
#define TO_JSON_INT64(fieldname, submessageType) appendAsString(str, static_cast<int64_t>(s.fieldname));
#define TO_JSON_UINT64(fieldname, submessageType) appendAsString(str, static_cast<uint64_t>(s.fieldname));
#define TO_JSON_BOOL(fieldname, submessageType) appendAsString(str, static_cast<bool>(s.fieldname));
#define TO_JSON_STRING(fieldname, submessageType) appendQuoted(str, s.fieldname);
#define TO_JSON_BYTES(fieldname, submessageType) str.push_back('"'); str.append(Base64::Encode(reinterpret_cast<const char*>(s.fieldname.bytes), s.fieldname.size)); str.push_back('"');
#define TO_JSON_MESSAGE(fieldname, submessageType) PREPROCESSOR_JOIN(toJSON, submessageType)(str, s.fieldname, indentLevel + 1);

#define TO_JSON_REPEATED_ENUM(fieldname, submessageType) appendAsString(str, static_cast<int32_t>(s.fieldname[i]));
#define TO_JSON_REPEATED_UENUM(fieldname, submessageType) appendAsString(str, static_cast<uint32_t>(s.fieldname[i]));
#define TO_JSON_REPEATED_DOUBLE(fieldname, submessageType) appendAsString(str, static_cast<double>(s.fieldname[i]));
#define TO_JSON_REPEATED_FLOAT(fieldname, submessageType) appendAsString(str, static_cast<float>(s.fieldname[i]));
#define TO_JSON_REPEATED_INT32(fieldname, submessageType) appendAsString(str, s.fieldname[i]);
#define TO_JSON_REPEATED_UINT32(fieldname, submessageType) appendAsString(str, static_cast<uint32_t>(s.fieldname[i]));
#define TO_JSON_REPEATED_BOOL(fieldname, submessageType) str.append((s.fieldname[i]) ? "true" : "false");
#define TO_JSON_REPEATED_STRING(fieldname, submessageType) appendQuoted(str, s.fieldname[i]);
#define TO_JSON_REPEATED_BYTES(fieldname, submessageType) static_assert(false, "not supported");
#define TO_JSON_REPEATED_MESSAGE(fieldname, submessageType) PREPROCESSOR_JOIN(toJSON, submessageType)(str, s.fieldname[i], indentLevel + 1);

#define TO_JSON_REPEATED(ltype, fieldname, submessageType) \
    str.append("["); \
    for (int i = 0; i < s.PREPROCESSOR_JOIN(fieldname, _count); ++i) \
    { \
        if (i != 0) str.push_back(','); \
        startLine(str, indentLevel + 1); \
        PREPROCESSOR_JOIN(TO_JSON_REPEATED_, ltype)(fieldname, submessageType) \
    } \
    startLine(str, indentLevel); \
    str.append("]"); \

#define TO_JSON_REQUIRED(ltype, fieldname, submessageType) PREPROCESSOR_JOIN(TO_JSON_, ltype)(fieldname, submessageType)
#define TO_JSON_OPTIONAL(ltype, fieldname, submessageType) PREPROCESSOR_JOIN(TO_JSON_, ltype)(fieldname, submessageType)
#define TO_JSON_SINGULAR(ltype, fieldname, submessageType) static_assert(false, "not supported");
#define TO_JSON_FIXARRAY(ltype, fieldname, submessageType) static_assert(false, "not supported");
#define TO_JSON_ONEOF(ltype, fieldname, submessageType) static_assert(false, "not supported");

#define TO_JSON_STATIC(htype, ltype, fieldname, submessageType) PREPROCESSOR_JOIN(TO_JSON_, htype)(ltype, fieldname, submessageType)
#define TO_JSON_POINTER(htype, ltype, fieldname, submessageType) static_assert(false, "not supported");
#define TO_JSON_CALLBACK(htype, ltype, fieldname, submessageType) static_assert(false, "not supported");

#define TO_JSON_FIELD(parenttype, atype, htype, ltype, fieldname, tag, disallow_export) \
    if (!disallow_export) \
    { \
        startField(str, #fieldname, firstField, indentLevel); \
        PREPROCESSOR_JOIN(TO_JSON_, atype)(htype, ltype, fieldname, parenttype ## _ ## fieldname ## _MSGTYPE) \
    }

#define GEN_TO_JSON_FUNCTION_DECL(structtype) static void toJSON ## structtype(std::string& str, const structtype& s, int indentLevel);

// A webapi.proto field is left out if its has_XXX flag is not set
#define WEBAPI_HAS_FIELD_OPTIONAL(fieldname) s.has_ ## fieldname
#define WEBAPI_HAS_FIELD_REPEATED(fieldname) true

#define TO_WEBAPI_JSON_FIELD(parenttype, atype, htype, ltype, fieldname, tag, disallow_export) \
    if (PREPROCESSOR_JOIN(WEBAPI_HAS_FIELD_, htype)(fieldname)) \
        TO_JSON_FIELD(parenttype, atype, htype, ltype, fieldname, tag, disallow_export)

#define GEN_TO_JSON_FUNCTION_WITH(structtype, toJsonField) \
    static void toJSON ## structtype(std::string& str, const structtype& s, int indentLevel) \
    { \
        bool firstField = true; \
        str.push_back('{'); \
        structtype ## _FIELDLIST(toJsonField, structtype) \
        startLine(str, indentLevel - 1); \
        str.push_back('}'); \
    }

#define GEN_TO_JSON_FUNCTION(structtype) GEN_TO_JSON_FUNCTION_WITH(structtype, TO_JSON_FIELD)
#define GEN_TO_WEBAPI_JSON_FUNCTION(structtype) GEN_TO_JSON_FUNCTION_WITH(structtype, TO_WEBAPI_JSON_FIELD)

#if defined(CONFIG_MESSAGES_GP2040)
    CONFIG_MESSAGES_GP2040(GEN_TO_JSON_FUNCTION_DECL)
    CONFIG_MESSAGES_GP2040(GEN_TO_JSON_FUNCTION)
#endif
#if defined(ENUM_MESSAGES_GP2040)
    ENUM_MESSAGES_GP2040(GEN_TO_JSON_FUNCTION_DECL)
    ENUM_MESSAGES_GP2040(GEN_TO_JSON_FUNCTION)
#endif
WEBAPI_MESSAGES_GP2040(GEN_TO_JSON_FUNCTION_DECL)
WEBAPI_MESSAGES_GP2040(GEN_TO_WEBAPI_JSON_FUNCTION)

size_t ConfigUtils::measureJSON(const Config& config)
{
    size_t size = 0;
    std::string str;
    measuredSize = &size;
    toJSONConfig(str, config, COMPACT_JSON);
    measuredSize = nullptr;

    return size + str.size();
}

std::string ConfigUtils::toJSON(const Config& config, size_t reservedSize)
{
    std::string str;
    str.reserve(reservedSize);
    toJSONConfig(str, config, COMPACT_JSON);

    return str;
}

// -----------------------------------------------------
// From JSON
// -----------------------------------------------------

#define TEST_VALUE(name, value) if (v == value) return true;

#define GEN_IS_VALID_ENUM_VALUE_FUNCTION(enumtype) \
    static bool isValid ## enumtype(int v) \
    { \
        PREPROCESSOR_JOIN(enumtype, _VALUELIST)(TEST_VALUE) \
        return false; \
    }

#if defined(CONFIG_ENUMS_GP2040)
    CONFIG_ENUMS_GP2040(GEN_IS_VALID_ENUM_VALUE_FUNCTION)
#endif
#if defined(ENUMS_ENUMS_GP2040)
    ENUMS_ENUMS_GP2040(GEN_IS_VALID_ENUM_VALUE_FUNCTION)
#endif

// Don't inline this function, it is called for every field
static JsonVariantConst __attribute__((noinline)) getField(JsonObjectConst jsonObject, const char* fieldname)
{
    return jsonObject[fieldname];
}

// Accepts what the web config pages and old backups contain: a number can also be a string or a boolean,
// and loses its decimals if the field is an integer
template <typename T>
static bool __attribute__((noinline)) readNumber(JsonVariantConst json, T& value)
{
    if (json.is<T>())
    {
        value = json.as<T>();
        return true;
    }

    double number;
    if (json.is<bool>())
    {
        number = json.as<bool>() ? 1 : 0;
    }
    else if (json.is<const char*>())
    {
        const char* str = json.as<const char*>();
        char* end;
        number = strtod(str, &end);
        if (end == str || *end != '\0') return false;
    }
    else if (json.is<double>())
    {
        number = json.as<double>();
    }
    else
    {
        return false;
    }

    // JavaScript makes a button mask with the highest bit (E12) negative
    if (std::is_same_v<T, uint32_t> && number < 0 && number >= std::numeric_limits<int32_t>::min())
    {
        number += 4294967296.0;
    }

    // Also refuses NaN
    if (!(number >= static_cast<double>(std::numeric_limits<T>::lowest()) &&
            number <= static_cast<double>(std::numeric_limits<T>::max())))
    {
        return false;
    }
    value = static_cast<T>(number);
    return true;
}

// Don't inline this function, it is called for every field
static bool __attribute__((noinline)) fromJsonEnum(JsonObjectConst jsonObject, const char* fieldname, bool (*isValid)(int), int& value, bool& flag)
{
    JsonVariantConst json = getField(jsonObject, fieldname);
    if (json.isNull()) return true;
    int number;
    if (!readNumber(json, number) || !isValid(number)) return false;
    value = number;
    flag = true;
    return true;
}

#define FROM_JSON_ENUM(fieldname, enumType) \
    { \
        int value = configStruct.fieldname; \
        if (!fromJsonEnum(jsonObject, #fieldname, PREPROCESSOR_JOIN(isValid, PREPROCESSOR_JOIN(enumType, _ENUMTYPE)), value, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) \
        { \
            return false; \
        } \
        configStruct.fieldname = static_cast<decltype(configStruct.fieldname)>(value); \
    }
#define FROM_JSON_UENUM(fieldname, enumType) FROM_JSON_ENUM(fieldname, enumType)

// Don't inline this function, it is called for every field
template <typename T>
static bool __attribute__((noinline)) fromJsonNumber(JsonObjectConst jsonObject, const char* fieldname, T& value, bool& flag)
{
    JsonVariantConst json = getField(jsonObject, fieldname);
    if (json.isNull()) return true;
    if (!readNumber(json, value)) return false;
    flag = true;
    return true;
}

// Don't inline this function, it is called for every field
static bool __attribute__((noinline)) fromJsonBool(JsonObjectConst jsonObject, const char* fieldname, bool& value, bool& flag)
{
    int number = value;
    if (!fromJsonNumber(jsonObject, fieldname, number, flag)) return false;
    value = number != 0;
    return true;
}

#define FROM_JSON_DOUBLE(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_FLOAT(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_INT32(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_UINT32(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_INT64(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_UINT64(fieldname, submessageType) if (!fromJsonNumber(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }
#define FROM_JSON_BOOL(fieldname, submessageType) if (!fromJsonBool(jsonObject, #fieldname, configStruct.fieldname, configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }

// Don't inline this function, it is called for every field
static bool __attribute__((noinline)) fromJsonString(JsonObjectConst jsonObject, const char* fieldname, char* value, size_t size, bool& flag)
{
    JsonVariantConst json = getField(jsonObject, fieldname);
    if (json.isNull()) return true;
    if (!json.is<const char*>() || strlen(json.as<const char*>()) >= size) return false;
    strcpy(value, json.as<const char*>());
    flag = true;
    return true;
}

#define FROM_JSON_STRING(fieldname, submessageType) if (!fromJsonString(jsonObject, #fieldname, configStruct.fieldname, sizeof(configStruct.fieldname), configStruct.PREPROCESSOR_JOIN(has_, fieldname))) { return false; }

static bool fromJsonBytes(JsonObjectConst jsonObject, const char* fieldname, uint8_t* bytes, uint16_t& size, size_t maxSize, bool& flag)
{
    if (!jsonObject[fieldname].isNull())
    {
        JsonVariantConst value = jsonObject[fieldname];
        if (!value.is<const char*>())
        {
            return false;
        }
        const char* str = value.as<const char*>();
        const size_t strLength = strlen(str);

        // Length of Base64 encoded data has to be divisible by 4
        if (strLength % 4 != 0)
        {
            return false;
        }

        size_t decodedLength = strLength / 4 * 3;
        if (strLength >= 1 && str[strLength - 1] == '=') --decodedLength;
        if (strLength >= 2 && str[strLength - 2] == '=') --decodedLength;
        if (decodedLength > maxSize)
        {
            return false;
        }

        std::string decoded;
        if (!Base64::Decode(str, strLength, decoded))
        {
            return false;
        }
        memcpy(bytes, decoded.data(), decoded.length());
        size = decoded.length();
        flag = true;
    }

    return true;
}

#define FROM_JSON_BYTES(fieldname, submessageType) if (!fromJsonBytes(jsonObject, #fieldname, configStruct.fieldname.bytes, configStruct.fieldname.size, sizeof(configStruct.fieldname.bytes), configStruct.PREPROCESSOR_JOIN(has_, fieldname))) return false;

#define FROM_JSON_MESSAGE(fieldname, submessageType) \
    if (JsonVariantConst value = getField(jsonObject, #fieldname); !value.isNull()) \
    { \
        if (!value.is<JsonObjectConst>() || !PREPROCESSOR_JOIN(fromJSON, PREPROCESSOR_JOIN(submessageType, _MSGTYPE))(value.as<JsonObjectConst>(), configStruct.fieldname)) \
        { \
            return false; \
        } \
    }

#define FROM_JSON_REPEATED_ENUM(fieldname, enumType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!array[index].is<int>() || !PREPROCESSOR_JOIN(isValid, PREPROCESSOR_JOIN(enumType, _ENUMTYPE))(array[index].as<int>())) \
        { \
            return false; \
        } \
        configStruct.fieldname[index] = static_cast<PREPROCESSOR_JOIN(enumType, _ENUMTYPE)>(array[index].as<int>()); \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_UENUM(fieldname, enumType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!array[index].is<unsigned int>() || !PREPROCESSOR_JOIN(isValid, PREPROCESSOR_JOIN(enumType, _ENUMTYPE))(array[index].as<unsigned int>())) \
        { \
            return false; \
        } \
        configStruct.fieldname[index] = static_cast<PREPROCESSOR_JOIN(enumType, _ENUMTYPE)>(array[index].as<unsigned int>()); \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_INT32(fieldname, submessageType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!readNumber(array[index], configStruct.fieldname[index])) \
        { \
            return false; \
        } \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_UINT32(fieldname, submessageType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!readNumber(array[index], configStruct.fieldname[index])) \
        { \
            return false; \
        } \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_BOOL(fieldname, submessageType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!array[index].is<bool>()) \
        { \
            return false; \
        } \
        configStruct.fieldname[index] = array[index].as<bool>(); \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_STRING(fieldname, submessageType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (!array[index].is<const char*>() || strlen(array[index].as<const char*>()) >= sizeof(configStruct.fieldname[index])) \
        { \
            return false; \
        } \
        strncpy(configStruct.fieldname[index], array[index].as<const char*>(), sizeof(configStruct.fieldname[index])); \
        configStruct.fieldname[index][sizeof(configStruct.fieldname[index]) - 1] = '\0'; \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED_BYTES(fieldname, submessageType) static_assert(false, "not supported");

#define FROM_JSON_REPEATED_MESSAGE(fieldname, submessageType) \
    configStruct.fieldname ## _count = 0; \
    for (size_t index = 0; index < array.size(); ++index) \
    { \
        if (array[index].isNull()) \
        { \
            /* Keep the element as it is, like a missing field */ \
        } \
        else if (!array[index].is<JsonObjectConst>() || !PREPROCESSOR_JOIN(fromJSON, PREPROCESSOR_JOIN(submessageType, _MSGTYPE))(array[index].as<JsonObjectConst>(), configStruct.fieldname[index])) \
        { \
            return false; \
        } \
        ++configStruct.fieldname ## _count; \
    }

#define FROM_JSON_REPEATED(ltype, fieldname, submessageType) \
    if (JsonVariantConst value = getField(jsonObject, #fieldname); !value.isNull()) \
    { \
        if (!value.is<JsonArrayConst>()) \
        { \
            return false; \
        } \
        JsonArrayConst array = value.as<JsonArrayConst>(); \
        if (array.size() > sizeof(configStruct.fieldname) / sizeof(configStruct.fieldname[0])) \
        { \
            return false; \
        } \
        PREPROCESSOR_JOIN(FROM_JSON_REPEATED_, ltype)(fieldname, submessageType) \
    }

#define FROM_JSON_REQUIRED(ltype, fieldname, submessageType) PREPROCESSOR_JOIN(FROM_JSON_, ltype)(fieldname, submessageType)
#define FROM_JSON_OPTIONAL(ltype, fieldname, submessageType) PREPROCESSOR_JOIN(FROM_JSON_, ltype)(fieldname, submessageType)
#define FROM_JSON_SINGULAR(ltype, fieldname, submessageType) static_assert(false, "not supported");
#define FROM_JSON_FIXARRAY(ltype, fieldname, submessageType) static_assert(false, "not supported");
#define FROM_JSON_ONEOF(ltype, fieldname, submessageType) static_assert(false, "not supported");

#define FROM_JSON_STATIC(htype, ltype, fieldname, submessageType) PREPROCESSOR_JOIN(FROM_JSON_, htype)(ltype, fieldname, submessageType)
#define FROM_JSON_POINTER(htype, ltype, fieldname, submessageType) static_assert(false, "not supported");
#define FROM_JSON_CALLBACK(htype, ltype, fieldname, submessageType) static_assert(false, "not supported");

#define FROM_JSON_FIELD(parenttype, atype, htype, ltype, fieldname, tag, disallow_export) \
    PREPROCESSOR_JOIN(FROM_JSON_, atype)(htype, ltype, fieldname, parenttype ## _ ## fieldname)

#define GEN_FROM_JSON_FUNCTION_DECL(structtype) static bool fromJSON ## structtype(JsonObjectConst jsonObject, structtype& configStruct);

#define GEN_FROM_JSON_FUNCTION(structtype) \
    static bool fromJSON ## structtype(JsonObjectConst jsonObject, structtype& configStruct) \
    { \
        structtype ## _FIELDLIST(FROM_JSON_FIELD, structtype) \
        return true; \
    }

#if defined(CONFIG_MESSAGES_GP2040)
    CONFIG_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION_DECL)
    CONFIG_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION)
#endif
#if defined(ENUM_MESSAGES_GP2040)
    ENUM_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION_DECL)
    ENUM_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION)
#endif
WEBAPI_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION_DECL)
WEBAPI_MESSAGES_GP2040(GEN_FROM_JSON_FUNCTION)

#define GEN_WEBAPI_JSON_FUNCTIONS(structtype) \
    std::string WebApi::toJSON(const structtype& message) \
    { \
        std::string str; \
        toJSON ## structtype(str, message, COMPACT_JSON); \
        return str; \
    } \
    bool WebApi::fromJSON(structtype& message, JsonObjectConst jsonObject) \
    { \
        return !jsonObject.isNull() && fromJSON ## structtype(jsonObject, message); \
    }

WEBAPI_MESSAGES_GP2040(GEN_WEBAPI_JSON_FUNCTIONS)

// Missing properties are ignored and initialized with default values
// Type mismatches, buffer overruns or illegal enum values cause an error
bool ConfigUtils::fromJSON(Config& config, const char* data, size_t dataLen)
{
    DynamicJsonDocument doc(1024 * 10);
    if (deserializeJson(doc, data, dataLen) != DeserializationError::Ok || !doc.is<JsonObject>())
    {
        return false;
    }

    // Store config struct on the heap to avoid stack overflow
    if (!fromJSONConfig(doc.as<JsonObjectConst>(), config))
    {
        return false;
    }

    initUnsetPropertiesWithDefaults(config);

    // we need to run migrations here too, in case the json document changed pins or things derived from pins
    if (!config.migrations.heTriggerSelectPinsMigrated)
        heTriggerSelectPinsMigration(config);

    gpioMappingsMigrationCore(config);
    migrateTurboPinToGpio(config);
    migrateAuthenticationMethods(config);
    migrateMacroPinsToGpio(config);

    return true;
}

bool ConfigUtils::isPinInverted(const GpioMappings& mappings, uint32_t pin)
{
    const uint32_t byteIndex = pin / 8;
    if (!mappings.has_invertedPins || byteIndex >= mappings.invertedPins.size)
        return false;
    return (mappings.invertedPins.bytes[byteIndex] >> (pin % 8)) & 1;
}

void ConfigUtils::setPinInverted(GpioMappings& mappings, uint32_t pin, bool inverted)
{
    const uint32_t byteIndex = pin / 8;
    if (byteIndex >= sizeof(mappings.invertedPins.bytes))
        return;
    if (!mappings.has_invertedPins)
        ConfigUtils::clearInvertedPins(mappings);

    while (mappings.invertedPins.size <= byteIndex)
        mappings.invertedPins.bytes[mappings.invertedPins.size++] = 0;

    if (inverted)
        mappings.invertedPins.bytes[byteIndex] |= (1u << (pin % 8));
    else
        mappings.invertedPins.bytes[byteIndex] &= ~(1u << (pin % 8));

    while (mappings.invertedPins.size > 0 && mappings.invertedPins.bytes[mappings.invertedPins.size - 1] == 0)
        mappings.invertedPins.size--;
}

void ConfigUtils::clearInvertedPins(GpioMappings& mappings)
{
    memset(mappings.invertedPins.bytes, 0, sizeof(mappings.invertedPins.bytes));
    mappings.invertedPins.size = 0;
    mappings.has_invertedPins = true;
}
