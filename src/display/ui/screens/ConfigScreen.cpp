#include "ConfigScreen.h"
#include "version.h"
#include "gp2040.h"

#define CONFIG_ADDRESS_ROW_CHARS 21
#define CONFIG_ADDRESS_STEP_MS 300
#define CONFIG_ADDRESS_HOLD_MS 2500

extern uint32_t getMillis();

void ConfigScreen::init() {
    version = "GP2040-CE : ";
    version += GP2040VERSION;
    address = WEB_CONFIG_HOSTNAME ".local (http://192.168.7.1)";
    addressOffset = 0;
    addressStepTime = getMillis() + CONFIG_ADDRESS_HOLD_MS;
    getRenderer()->clearScreen();
}

void ConfigScreen::shutdown() {
    clearElements();
}

int8_t ConfigScreen::update() {
    uint16_t buttonState = getGamepad()->state.buttons;
    if (prevButtonState && !buttonState) {
        switch (prevButtonState) {
            case (GAMEPAD_MASK_B1):
                prevButtonState = 0;
                return DisplayMode::BUTTONS;
            case (GAMEPAD_MASK_B2):
                prevButtonState = 0;
                return DisplayMode::SPLASH;
            case (GAMEPAD_MASK_R2):
                prevButtonState = 0;
                return DisplayMode::PIN_VIEWER;
            case (GAMEPAD_MASK_L2):
                prevButtonState = 0;
                return DisplayMode::STATS;
            default:
                break;
        }
    }
    prevButtonState = buttonState;
    return -1;
}

void ConfigScreen::drawScreen() {
    getRenderer()->drawText(2, 0, "[Web Config Mode]");
    getRenderer()->drawText(0, 1, version);
    getRenderer()->drawText(0, 2, getAddressText());
    getRenderer()->drawText(0, 3, "Preview:");
    getRenderer()->drawText(0, 4, " B1 > Button");
    getRenderer()->drawText(0, 5, " B2 > Splash");
    getRenderer()->drawText(0, 6, " R2 > GPIO Pin Viewer");
    getRenderer()->drawText(0, 7, " L2 > Stats");
}

std::string ConfigScreen::getAddressText() {
    if (address.size() <= CONFIG_ADDRESS_ROW_CHARS) return address;

    std::string loop = address + "   ";
    uint32_t now = getMillis();
    if ((int32_t)(now - addressStepTime) >= 0) {
        addressOffset = (addressOffset + 1) % loop.size();
        addressStepTime = now + (addressOffset == 0 ? CONFIG_ADDRESS_HOLD_MS : CONFIG_ADDRESS_STEP_MS);
    }
    return (loop + loop).substr(addressOffset, CONFIG_ADDRESS_ROW_CHARS);
}
