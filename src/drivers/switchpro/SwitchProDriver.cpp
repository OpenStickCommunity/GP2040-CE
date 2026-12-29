#include "drivers/switchpro/SwitchProDriver.h"
#include "drivers/shared/driverhelper.h"
#include "drivers/shared/InputReportPolicy.h"
#include "drivers/shared/USBReportScheduler.h"
#include "drivers/shared/switchidentity.h"
#include "storagemanager.h"
#include <cmath>

// force a report to be sent every X ms
#define SWITCH_PRO_KEEPALIVE_TIMER 5

static bool isRailType(SwitchControllerType type) {
    switch (type) {
        case SWITCH_TYPE_LEFT_JOYCON:
        case SWITCH_TYPE_RIGHT_JOYCON:
        case SWITCH_TYPE_FAMICOM_LEFT_JOYCON:
        case SWITCH_TYPE_FAMICOM_RIGHT_JOYCON:
        case SWITCH_TYPE_NES_LEFT_JOYCON:
        case SWITCH_TYPE_NES_RIGHT_JOYCON:
            return true;
        default:
            return false;
    }
}

static void setSwitchColor(SwitchColorDefinition& color, uint32_t rgb) {
    color.red = (rgb >> 16) & 0xFF;
    color.green = (rgb >> 8) & 0xFF;
    color.blue = rgb & 0xFF;
}

static constexpr uint8_t SWITCH_PRO_INPUT_ENDPOINT = 0x81;

// File-static so paired Joy-Con instances share one watchdog state.
static bool rumbleWatchdogActive = false;
static uint32_t lastRumbleTime = 0;

static void setSwitchProRumbleZero() {
    Gamepad * processedGamepad = Storage::getInstance().GetProcessedGamepad();
    if (processedGamepad != nullptr) {
        if (processedGamepad->auxState.haptics.leftActuator.enabled) {
            processedGamepad->auxState.haptics.leftActuator.active = false;
            processedGamepad->auxState.haptics.leftActuator.intensity = 0;
        }
        if (processedGamepad->auxState.haptics.rightActuator.enabled) {
            processedGamepad->auxState.haptics.rightActuator.active = false;
            processedGamepad->auxState.haptics.rightActuator.intensity = 0;
        }
    }
    rumbleWatchdogActive = false;
    lastRumbleTime = 0;
}

static uint8_t decodeSwitchProMotor(const uint8_t *r) {
    if (r[0] == 0x00 && r[1] == 0x01 && r[2] == 0x40 && r[3] == 0x40)
        return 0;

    uint8_t hf_amp = (r[1] & 0xFE) >> 1;
    if (hf_amp > 100) hf_amp = 100;

    uint8_t lf_amp = 0;
    if (r[3] >= 0x40) {
        uint16_t step = ((uint16_t)(r[3] - 0x40) << 1) + ((r[2] & 0x80) ? 1 : 0);
        lf_amp = (step > 100) ? 100 : (uint8_t)step;
    }

    uint16_t combined = (uint16_t)hf_amp * 2 + (uint16_t)lf_amp * 4;
    if (combined == 0) return 0;
    if (combined > 255) combined = 255;

    uint32_t scaled = (uint32_t)(sqrtf((float)combined / 255.0f) * 255.0f);
    return (scaled > 255) ? 255 : (uint8_t)scaled;
}

static void setSwitchProRumble(SwitchControllerType controllerType, const uint8_t *rumbleData) {
    Gamepad * processedGamepad = Storage::getInstance().GetProcessedGamepad();
    if (processedGamepad == nullptr) return;

    if (controllerType == SWITCH_TYPE_LEFT_JOYCON) {
        if (processedGamepad->auxState.haptics.leftActuator.enabled) {
            uint8_t left = decodeSwitchProMotor(&rumbleData[0]);
            processedGamepad->auxState.haptics.leftActuator.active = (left > 0);
            processedGamepad->auxState.haptics.leftActuator.intensity = left;
        }
    } else if (controllerType == SWITCH_TYPE_RIGHT_JOYCON) {
        if (processedGamepad->auxState.haptics.rightActuator.enabled) {
            uint8_t right = decodeSwitchProMotor(&rumbleData[4]);
            processedGamepad->auxState.haptics.rightActuator.active = (right > 0);
            processedGamepad->auxState.haptics.rightActuator.intensity = right;
        }
    } else {
        if (processedGamepad->auxState.haptics.leftActuator.enabled) {
            uint8_t left = decodeSwitchProMotor(&rumbleData[0]);
            processedGamepad->auxState.haptics.leftActuator.active = (left > 0);
            processedGamepad->auxState.haptics.leftActuator.intensity = left;
        }
        if (processedGamepad->auxState.haptics.rightActuator.enabled) {
            uint8_t right = decodeSwitchProMotor(&rumbleData[4]);
            processedGamepad->auxState.haptics.rightActuator.active = (right > 0);
            processedGamepad->auxState.haptics.rightActuator.intensity = right;
        }
    }

    rumbleWatchdogActive =
        processedGamepad->auxState.haptics.leftActuator.active ||
        processedGamepad->auxState.haptics.rightActuator.active;
    lastRumbleTime = rumbleWatchdogActive ? to_ms_since_boot(get_absolute_time()) : 0;
}

static void switchpro_reset(uint8_t rhport) {
    hidd_reset(rhport);
    USBReportScheduler::getInstance().reset();
    setSwitchProRumbleZero();
}

static uint16_t switchpro_open(uint8_t rhport, tusb_desc_interface_t const *itf, uint16_t max_len) {
    uint16_t const len = hidd_open(rhport, itf, max_len);
    if (len != 0 && itf->bInterfaceNumber == 0) {
        USBReportScheduler &scheduler = USBReportScheduler::getInstance();
        scheduler.configure(SWITCH_PRO_INPUT_ENDPOINT, true);
        scheduler.start();
    }
    return len;
}

static bool switchpro_xfer_cb(uint8_t rhport, uint8_t ep_addr, xfer_result_t result, uint32_t xferred_bytes) {
    if (ep_addr == SWITCH_PRO_INPUT_ENDPOINT) {
        USBReportScheduler &scheduler = USBReportScheduler::getInstance();
        bool const gameplay = scheduler.hasPendingReport();
        if (result == XFER_RESULT_SUCCESS) {
            scheduler.onReportComplete();
        } else {
            scheduler.onReportFailed();
        }
        // Only direct gameplay reports bypass HID's own completion buffer.
        if (gameplay) return true;
    }
    return hidd_xfer_cb(rhport, ep_addr, result, xferred_bytes);
}

void SwitchProDriver::loadControllerType() {
    switch (Storage::getInstance().getGamepadOptions().switchProControllerType) {
        case SWITCH_PRO_CONTROLLER_TYPE_SNES:
            controllerType = SWITCH_TYPE_SNES;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_SUPER_FAMICOM:
            controllerType = SWITCH_TYPE_SNES;
            controllerRegion = SWITCH_REGION_JAPAN;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_N64:
            controllerType = SWITCH_TYPE_N64;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_GENESIS:
            controllerType = SWITCH_TYPE_GENESIS;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_MEGA_DRIVE:
            controllerType = SWITCH_TYPE_GENESIS;
            controllerRegion = SWITCH_REGION_JAPAN;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_NES:
            controllerType = SWITCH_TYPE_NES_LEFT_JOYCON;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_FAMICOM_I:
            controllerType = SWITCH_TYPE_FAMICOM_LEFT_JOYCON;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_FAMICOM_II:
            controllerType = SWITCH_TYPE_FAMICOM_RIGHT_JOYCON;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_JOYCON_LEFT:
            controllerType = SWITCH_TYPE_LEFT_JOYCON;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_JOYCON_RIGHT:
            controllerType = SWITCH_TYPE_RIGHT_JOYCON;
            break;
        case SWITCH_PRO_CONTROLLER_TYPE_JOYCON_PAIR:
            controllerType = SWITCH_TYPE_LEFT_JOYCON;
            joyConPair = true;
            break;
        default:
            break;
    }
}

void SwitchProDriver::initialize() {
    if (hidInstance == 0) loadControllerType();

    playerID = 0;
    last_report_counter = 0;
    handshakeCounter = 0;
    isReady = false;

    memcpy(&deviceDescriptor, switch_pro_device_descriptor, sizeof(deviceDescriptor));
    switch (controllerType) {
        case SWITCH_TYPE_SNES:
            deviceDescriptor.idProduct = SWITCH_PRO_SNES_PRODUCT_ID;
            productString = controllerRegion == SWITCH_REGION_JAPAN ? switch_pro_super_famicom_string_product : switch_pro_snes_string_product;
            break;
        case SWITCH_TYPE_N64:
            deviceDescriptor.idProduct = SWITCH_PRO_N64_PRODUCT_ID;
            productString = switch_pro_n64_string_product;
            break;
        case SWITCH_TYPE_GENESIS:
            deviceDescriptor.idProduct = SWITCH_PRO_GENESIS_PRODUCT_ID;
            productString = controllerRegion == SWITCH_REGION_JAPAN ? switch_pro_mega_drive_string_product : switch_pro_genesis_string_product;
            break;
        default:
            break;
    }

    factoryConfig->deviceType = controllerType;
    if (controllerType != SWITCH_TYPE_PRO_CONTROLLER && !isRailType(controllerType)) factoryConfig->controllerRegion = controllerRegion;

    if (controllerType == SWITCH_TYPE_LEFT_JOYCON || controllerType == SWITCH_TYPE_RIGHT_JOYCON) {
        const GamepadOptions& options = Storage::getInstance().getGamepadOptions();
        const bool left = controllerType == SWITCH_TYPE_LEFT_JOYCON;
        uint32_t colors[2];
        if (options.switchProJoyConColorPreset == SWITCH_PRO_JOYCON_COLOR_CUSTOM) {
            colors[0] = left ? options.switchProJoyConLeftBodyColor : options.switchProJoyConRightBodyColor;
            colors[1] = left ? options.switchProJoyConLeftButtonsColor : options.switchProJoyConRightButtonsColor;
        } else {
            const SwitchJoyConColors* preset = &switch_pro_joycon_color_presets[0];
            for (const SwitchJoyConColors& p : switch_pro_joycon_color_presets) {
                if (p.preset == options.switchProJoyConColorPreset) {
                    preset = &p;
                    break;
                }
            }
            colors[0] = left ? preset->leftBody : preset->rightBody;
            colors[1] = left ? preset->leftButtons : preset->rightButtons;
        }
        setSwitchColor(factoryConfig->bodyColor, colors[0]);
        setSwitchColor(factoryConfig->buttonColor, colors[1]);
    }

    if (controllerType == SWITCH_TYPE_PRO_CONTROLLER) {
        const GamepadOptions& options = Storage::getInstance().getGamepadOptions();
        uint32_t colors[4] = { 0x333333, 0xFFFFFF, 0xEC008C, 0x00FF00 };
        if (options.switchProColorPreset == SWITCH_PRO_COLOR_STOCK) {
            const uint32_t stock[4] = { 0x323232, 0xFFFFFF, 0x323232, 0x323232 };
            memcpy(colors, stock, sizeof(colors));
        } else if (options.switchProColorPreset == SWITCH_PRO_COLOR_SPLAT) {
            // Splat/XBlade body colours make the console draw its own grips; grip colours here are for the web preview
            const uint32_t splat[4] = { 0x313232, 0xFFFFFF, 0x1EDC00, 0xFF3278 };
            memcpy(colors, splat, sizeof(colors));
        } else if (options.switchProColorPreset == SWITCH_PRO_COLOR_XBLADE) {
            const uint32_t xblade[4] = { 0x323132, 0xFFFFFF, 0xDD3B64, 0xDD3B64 };
            memcpy(colors, xblade, sizeof(colors));
        } else if (options.switchProColorPreset == SWITCH_PRO_COLOR_LEGENDARY_TEARS) {
            const uint32_t legendaryTears[4] = { 0x2D2D2D, 0xE6E6E6, 0x464646, 0xFFFFFF };
            memcpy(colors, legendaryTears, sizeof(colors));
        } else if (options.switchProColorPreset == SWITCH_PRO_COLOR_CUSTOM) {
            const uint32_t custom[4] = { options.switchProBodyColor, options.switchProButtonsColor,
                options.switchProLeftGripColor, options.switchProRightGripColor };
            memcpy(colors, custom, sizeof(colors));
        }
        setSwitchColor(factoryConfig->bodyColor, colors[0]);
        setSwitchColor(factoryConfig->buttonColor, colors[1]);
        setSwitchColor(factoryConfig->leftGripColor, colors[2]);
        setSwitchColor(factoryConfig->rightGripColor, colors[3]);
    }

    const uint8_t identityDomain = SWITCH_IDENTITY_DOMAIN_SWITCH + (Storage::getInstance().getGamepadOptions().switchProControllerType * 2) + hidInstance;
    uint8_t macIdentity[3];
    getSwitchIdentityBytes(identityDomain, macIdentity, sizeof(macIdentity));

    deviceInfo = {
        .majorVersion = 0x04,
        .minorVersion = 0x91,
        .controllerType = controllerType,
        .unknown00 = 0x02,
        // MAC address in reverse
        .macAddress = {0x7c, 0xbb, 0x8a, macIdentity[0], macIdentity[1], macIdentity[2]},
        .unknown01 = 0x01,
        .storedColors = 0x02,
    };

	switchReport = {
        .reportID = 0x30,
        .timestamp = 0,

        .inputs {
            .connectionInfo = 0,
            .batteryLevel = 0x08,

            // byte 00
            .buttonY = 0,
            .buttonX = 0,
            .buttonB = 0,
            .buttonA = 0,
            .buttonRightSR = 0,
            .buttonRightSL = 0,
            .buttonR = 0,
            .buttonZR = 0,

            // byte 01
            .buttonMinus = 0,
            .buttonPlus = 0,
            .buttonThumbR = 0,
            .buttonThumbL = 0,
            .buttonHome = 0,
            .buttonCapture = 0,
            .dummy = 0,
            .chargingGrip = 0,

            // byte 02
            .dpadDown = 0,
            .dpadUp = 0,
            .dpadRight = 0,
            .dpadLeft = 0,
            .buttonLeftSR = 0,
            .buttonLeftSL = 0,
            .buttonL = 0,
            .buttonZL = 0,
            .leftStick = {0xFF, 0xF7, 0x7F},
            .rightStick = {0xFF, 0xF7, 0x7F},
        },
        .rumbleReport = 0,
        .imuData = {0x00},
        .padding = {0x00}
    };

    if (isRailType(controllerType)) switchReport.inputs.connectionInfo = 0x0F;

    last_report_timer = to_ms_since_boot(get_absolute_time());

    factoryConfig->leftStickCalibration.getRealMin(leftMinX, leftMinY);
    factoryConfig->leftStickCalibration.getCenter(leftCenX, leftCenY);
    factoryConfig->leftStickCalibration.getRealMax(leftMaxX, leftMaxY);
    factoryConfig->rightStickCalibration.getRealMin(rightMinX, rightMinY);
    factoryConfig->rightStickCalibration.getCenter(rightCenX, rightCenY);
    factoryConfig->rightStickCalibration.getRealMax(rightMaxX, rightMaxY);

	class_driver = {
	#if CFG_TUSB_DEBUG >= 2
		.name = "SWITCHPRO",
	#endif
		.init = hidd_init,
		.reset = switchpro_reset,
		.open = switchpro_open,
		.control_xfer_cb = hidd_control_xfer_cb,
		.xfer_cb = switchpro_xfer_cb,
		.sof = USBReportScheduler::onSof
	};

    if (joyConPair && controllerType == SWITCH_TYPE_LEFT_JOYCON && pairRight == nullptr) {
        pairRight = new SwitchProDriver();
        pairRight->controllerType = SWITCH_TYPE_RIGHT_JOYCON;
        pairRight->controllerRegion = controllerRegion;
        pairRight->joyConPair = true;
        pairRight->hidInstance = 1;
        pairRight->initialize();
    }
}

bool SwitchProDriver::process(Gamepad * gamepad) {
    USBReportScheduler &scheduler = USBReportScheduler::getInstance();
    if (hidInstance == 0) {
        if (analogSchedulingProfile != gamepad->lastReinitProfileNumber) {
            analogSchedulingProfile = gamepad->lastReinitProfileNumber;
            analogSchedulingAllowed = !hasDigitalAxisMappings();
            scheduler.resetInputTiming();
        }
        scheduler.beginInputProcessing();
    }
    uint32_t now = to_ms_since_boot(get_absolute_time());
    reportSent = false;
    if (pairRight != nullptr)
        pairRight->process(gamepad);

    switchReport.inputs.dpadUp =    ((gamepad->state.dpad & GAMEPAD_MASK_UP) == GAMEPAD_MASK_UP);
    switchReport.inputs.dpadDown =  ((gamepad->state.dpad & GAMEPAD_MASK_DOWN) == GAMEPAD_MASK_DOWN);
    switchReport.inputs.dpadLeft =  ((gamepad->state.dpad & GAMEPAD_MASK_LEFT) == GAMEPAD_MASK_LEFT);
    switchReport.inputs.dpadRight = ((gamepad->state.dpad & GAMEPAD_MASK_RIGHT) == GAMEPAD_MASK_RIGHT);

    switchReport.inputs.chargingGrip = controllerType == SWITCH_TYPE_PRO_CONTROLLER || isRailType(controllerType);

    switchReport.inputs.buttonY = gamepad->pressedB3();
    switchReport.inputs.buttonX = gamepad->pressedB4();
    switchReport.inputs.buttonB = gamepad->pressedB1();
    switchReport.inputs.buttonA = gamepad->pressedB2();
    switchReport.inputs.buttonRightSR = 0;
    switchReport.inputs.buttonRightSL = 0;
    switchReport.inputs.buttonR = gamepad->pressedR1();
    switchReport.inputs.buttonZR = gamepad->pressedR2();
    if (gamepad->hasAnalogTriggers || gamepad->hasRightAnalogStick)
        switchReport.inputs.buttonZR |= gamepad->state.rt > 0;
    switchReport.inputs.buttonMinus = gamepad->pressedS1();
    switchReport.inputs.buttonPlus = gamepad->pressedS2();
    switchReport.inputs.buttonThumbR = gamepad->pressedR3();
    switchReport.inputs.buttonThumbL = gamepad->pressedL3();
    switchReport.inputs.buttonHome = gamepad->pressedA1();
    switchReport.inputs.buttonCapture = gamepad->pressedA2();
    switchReport.inputs.buttonLeftSR = 0;
    switchReport.inputs.buttonLeftSL = 0;
    switchReport.inputs.buttonL = gamepad->pressedL1();
    switchReport.inputs.buttonZL = gamepad->pressedL2();
    if (gamepad->hasAnalogTriggers || gamepad->hasLeftAnalogStick)
        switchReport.inputs.buttonZL |= gamepad->state.lt > 0;

    switch (controllerType) {
        case SWITCH_TYPE_SNES:
            switchReport.inputs.buttonZL = gamepad->pressedL2();
            switchReport.inputs.buttonZR = gamepad->pressedR2();
            switchReport.inputs.buttonThumbL = 0;
            switchReport.inputs.buttonThumbR = 0;
            switchReport.inputs.buttonHome = 0;
            switchReport.inputs.buttonCapture = 0;
            break;
        case SWITCH_TYPE_N64:
            switchReport.inputs.buttonX = gamepad->pressedB3();       // C left
            switchReport.inputs.buttonY = gamepad->pressedB4();       // C up
            switchReport.inputs.buttonZL = gamepad->pressedL2();      // Z
            switchReport.inputs.buttonThumbL = gamepad->pressedR2();  // ZR
            switchReport.inputs.buttonZR = gamepad->pressedL3();      // C down
            switchReport.inputs.buttonMinus = gamepad->pressedR3();   // C right
            switchReport.inputs.buttonThumbR = 0;
            break;
        case SWITCH_TYPE_GENESIS:
            switchReport.inputs.buttonA = gamepad->pressedB1();
            switchReport.inputs.buttonB = gamepad->pressedB2();
            switchReport.inputs.buttonX = gamepad->pressedB3();
            switchReport.inputs.buttonY = gamepad->pressedB4();
            switchReport.inputs.buttonL = gamepad->pressedR1();       // Z
            switchReport.inputs.buttonR = gamepad->pressedR2();       // C
            switchReport.inputs.buttonZR = gamepad->pressedS1();      // Mode
            switchReport.inputs.buttonZL = 0;
            switchReport.inputs.buttonMinus = 0;
            switchReport.inputs.buttonThumbL = 0;
            switchReport.inputs.buttonThumbR = 0;
            break;
        case SWITCH_TYPE_LEFT_JOYCON:
            switchReport.inputs.buttonY = 0;
            switchReport.inputs.buttonX = 0;
            switchReport.inputs.buttonB = 0;
            switchReport.inputs.buttonA = 0;
            switchReport.inputs.buttonR = 0;
            switchReport.inputs.buttonZR = 0;
            switchReport.inputs.buttonPlus = 0;
            switchReport.inputs.buttonThumbR = 0;
            switchReport.inputs.buttonHome = 0;
            if (joyConPair)
                break;
            switchReport.inputs.dpadLeft = gamepad->pressedB1();
            switchReport.inputs.dpadDown = gamepad->pressedB2();
            switchReport.inputs.dpadUp = gamepad->pressedB3();
            switchReport.inputs.dpadRight = gamepad->pressedB4();
            switchReport.inputs.buttonL = gamepad->pressedL2();
            switchReport.inputs.buttonZL = gamepad->pressedR2();
            switchReport.inputs.buttonLeftSL = gamepad->pressedL1();
            switchReport.inputs.buttonLeftSR = gamepad->pressedR1();
            break;
        case SWITCH_TYPE_RIGHT_JOYCON:
            switchReport.inputs.dpadUp = 0;
            switchReport.inputs.dpadDown = 0;
            switchReport.inputs.dpadLeft = 0;
            switchReport.inputs.dpadRight = 0;
            switchReport.inputs.buttonL = 0;
            switchReport.inputs.buttonZL = 0;
            switchReport.inputs.buttonMinus = 0;
            switchReport.inputs.buttonThumbL = 0;
            switchReport.inputs.buttonCapture = 0;
            if (joyConPair)
                break;
            switchReport.inputs.buttonA = gamepad->pressedB1();
            switchReport.inputs.buttonX = gamepad->pressedB2();
            switchReport.inputs.buttonB = gamepad->pressedB3();
            switchReport.inputs.buttonY = gamepad->pressedB4();
            switchReport.inputs.buttonThumbR = gamepad->pressedL3() || gamepad->pressedR3();
            switchReport.inputs.buttonR = gamepad->pressedL2();
            switchReport.inputs.buttonZR = gamepad->pressedR2();
            switchReport.inputs.buttonRightSL = gamepad->pressedL1();
            switchReport.inputs.buttonRightSR = gamepad->pressedR1();
            break;
        default:
            break;
    }

    // analog
    uint16_t scaleLeftStickX = scale16To12(gamepad->state.lx);
    uint16_t scaleLeftStickY = scale16To12(gamepad->state.ly);
    uint16_t scaleRightStickX = scale16To12(gamepad->state.rx);
    uint16_t scaleRightStickY = scale16To12(gamepad->state.ry);
    
    switchReport.inputs.leftStick.setX(std::min(std::max(scaleLeftStickX,leftMinX), leftMaxX));
    switchReport.inputs.leftStick.setY(-std::min(std::max(scaleLeftStickY,leftMinY), leftMaxY));
    switchReport.inputs.rightStick.setX(std::min(std::max(scaleRightStickX,rightMinX), rightMaxX));
    switchReport.inputs.rightStick.setY(-std::min(std::max(scaleRightStickY,rightMinY), rightMaxY));
    if (joyConPair) {
        if (controllerType == SWITCH_TYPE_LEFT_JOYCON) {
            switchReport.inputs.rightStick.setX(rightCenX);
            switchReport.inputs.rightStick.setY(rightCenY);
        } else {
            switchReport.inputs.leftStick.setX(leftCenX);
            switchReport.inputs.leftStick.setY(leftCenY);
        }
    } else if (controllerType == SWITCH_TYPE_LEFT_JOYCON || controllerType == SWITCH_TYPE_RIGHT_JOYCON) {
        uint16_t x = gamepad->state.lx;
        uint16_t y = gamepad->state.ly;
        if (gamepad->state.dpad & GAMEPAD_MASK_LEFT) x = GAMEPAD_JOYSTICK_MIN;
        if (gamepad->state.dpad & GAMEPAD_MASK_RIGHT) x = GAMEPAD_JOYSTICK_MAX;
        if (gamepad->state.dpad & GAMEPAD_MASK_UP) y = GAMEPAD_JOYSTICK_MIN;
        if (gamepad->state.dpad & GAMEPAD_MASK_DOWN) y = GAMEPAD_JOYSTICK_MAX;
        const bool left = controllerType == SWITCH_TYPE_LEFT_JOYCON;
        const uint16_t rotatedX = scale16To12(left ? GAMEPAD_JOYSTICK_MAX - y : y);
        const uint16_t rotatedY = scale16To12(left ? x : GAMEPAD_JOYSTICK_MAX - x);
        if (left) {
            switchReport.inputs.leftStick.setX(std::min(std::max(rotatedX,leftMinX), leftMaxX));
            switchReport.inputs.leftStick.setY(-std::min(std::max(rotatedY,leftMinY), leftMaxY));
            switchReport.inputs.rightStick.setX(rightCenX);
            switchReport.inputs.rightStick.setY(rightCenY);
        } else {
            switchReport.inputs.rightStick.setX(std::min(std::max(rotatedX,rightMinX), rightMaxX));
            switchReport.inputs.rightStick.setY(-std::min(std::max(rotatedY,rightMinY), rightMaxY));
            switchReport.inputs.leftStick.setX(leftCenX);
            switchReport.inputs.leftStick.setY(leftCenY);
        }
    }

    switchReport.rumbleReport = 0x09;
    //switchReport.reportID = inputMode;

	// Wake up TinyUSB device
    if (tud_suspended()) {
        tud_remote_wakeup();
        if (rumbleWatchdogActive)
            setSwitchProRumbleZero();
    }

    if (rumbleWatchdogActive && (uint32_t)(now - lastRumbleTime) > 1000) {
        setSwitchProRumbleZero();
    }

    bool const protocolQueued = isReportQueued;
    if (protocolQueued && (now - last_report_timer) > SWITCH_PRO_KEEPALIVE_TIMER) {
        if (tud_hid_n_ready(hidInstance) && tud_hid_n_report(hidInstance, queuedReportID, report, 64)) {
            last_report_counter++;
            isReportQueued = false;
            last_report_timer = now;
            reportSent = true;
        }
    }

    Gamepad * processedGamepad = Storage::getInstance().GetProcessedGamepad();
    processedGamepad->auxState.playerID.active = true;
    processedGamepad->auxState.playerID.ledValue = playerID;
    processedGamepad->auxState.playerID.value = playerID;

    if (isReady && !protocolQueued) {
        bool const pending = hidInstance == 0 && scheduler.hasQueuedReport();
        switchReport.timestamp = pending ? last_report[1] : last_report_counter;
        uint8_t const *inputReport = reinterpret_cast<uint8_t const *>(&switchReport);
        uint16_t const report_size = sizeof(switchReport);
        // Timestamp advances only for a fresh submission, not payload changes.
        if ((hidInstance == 0 && scheduler.needsReport()) || last_report[0] != inputReport[0] ||
            memcmp(last_report + 2, inputReport + 2, report_size - 2) != 0 ||
            (now - last_report_timer) > SWITCH_PRO_KEEPALIVE_TIMER) {
            USBReportPriority priority = {};
            priority.digital = uint64_t{inputReport[3]} |
                (uint64_t{inputReport[4] & 0x3fu} << 8) | (uint64_t{inputReport[5]} << 16);
            bool const allowAnalogScheduling = analogSchedulingAllowed &&
                gamepad->getActiveDpadMode() == DPAD_MODE_DIGITAL;
            // The scheduler owns the first HID interface; the Joy-Con pair's right half sends directly
            bool const sent = hidInstance == 0
                ? scheduler.sendDirectReport(inputReport, report_size, priority, allowAnalogScheduling)
                : (tud_hid_n_ready(hidInstance) && tud_hid_n_report(hidInstance, 0, inputReport, report_size));
            if (sent) {
                memcpy(last_report, inputReport, report_size);
                if (!pending) last_report_counter++;
                last_report_timer = now;
                reportSent = true;
            }
        }
    } else {
        if (!isInitialized && !protocolQueued) {
            // send identification
            sendIdentify();
            if (tud_hid_n_ready(hidInstance) && tud_hid_n_report(hidInstance, 0, report, 64) == true) {
                isInitialized = true;
                reportSent = true;
            }

            last_report_timer = now;
        }
    }

    if (hidInstance == 0)
        scheduler.endInputProcessing();
    return reportSent;
}

// tud_hid_get_report_cb
uint16_t SwitchProDriver::get_report(uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen) {
    //printf("SwitchProDriver::get_report Rpt: %02x, Type: %d, Len: %d\n", report_id, report_type, reqlen);
//    if (isReady) {
//        memcpy(buffer, &switchReport, sizeof(SwitchProReport));
//        return sizeof(SwitchProReport);
//    }

    return 0;
}

void SwitchProDriver::sendIdentify() {
    memset(report, 0x00, 64);
    report[0] = SwitchReportID::REPORT_USB_INPUT_81;
    report[1] = SwitchOutputSubtypes::IDENTIFY;
    report[2] = 0x00;
    report[3] = isRailType(controllerType) ? SWITCH_TYPE_PRO_CONTROLLER : deviceInfo.controllerType;
    // MAC address
    for (uint8_t i = 0; i < 6; i++) {
        report[4+i] = deviceInfo.macAddress[5-i];
    }
}

void SwitchProDriver::sendSubCommand(uint8_t subCommand) {

}

void SwitchProDriver::handleConfigReport(uint8_t switchReportID, uint8_t switchReportSubID, const uint8_t *reportData, uint16_t reportLength) {
    bool canSend = false;

    switch (switchReportSubID) {
        case SwitchOutputSubtypes::IDENTIFY:
            //printf("SwitchProDriver::set_report: IDENTIFY\n");
            sendIdentify();
            canSend = true;
            break;
        case SwitchOutputSubtypes::HANDSHAKE:
            //printf("SwitchProDriver::set_report: HANDSHAKE\n");
            report[0] = SwitchReportID::REPORT_USB_INPUT_81;
            report[1] = SwitchOutputSubtypes::HANDSHAKE;
            canSend = true;
            break;
        case SwitchOutputSubtypes::BAUD_RATE:
            //printf("SwitchProDriver::set_report: BAUD_RATE\n");
            report[0] = SwitchReportID::REPORT_USB_INPUT_81;
            report[1] = SwitchOutputSubtypes::BAUD_RATE;
            canSend = true;
            break;
        case SwitchOutputSubtypes::DISABLE_USB_TIMEOUT:
            //printf("SwitchProDriver::set_report: DISABLE_USB_TIMEOUT\n");
            report[0] = SwitchReportID::REPORT_OUTPUT_30;
            report[1] = switchReportSubID;
            //if (handshakeCounter < 4) {
            //    handshakeCounter++;
            //} else {
                isReady = true;
            //}
            canSend = true;
            break;
        case SwitchOutputSubtypes::ENABLE_USB_TIMEOUT:
            //printf("SwitchProDriver::set_report: ENABLE_USB_TIMEOUT\n");
            report[0] = SwitchReportID::REPORT_OUTPUT_30;
            report[1] = switchReportSubID;
            canSend = true;
            break;
        default:
            //printf("SwitchProDriver::set_report: Unknown Sub ID %02x\n", switchReportSubID);
            report[0] = SwitchReportID::REPORT_OUTPUT_30;
            report[1] = switchReportSubID;
            canSend = true;
            break;
    }

    if (canSend) isReportQueued = true;
}

void SwitchProDriver::handleFeatureReport(uint8_t switchReportID, uint8_t switchReportSubID, const uint8_t *reportData, uint16_t reportLength) {
    if (reportLength < 11) return;

    uint8_t commandID = reportData[10];
    uint32_t spiReadAddress = 0;
    uint8_t spiReadSize = 0;
    bool canSend = false;

    //uint8_t inputReportSize = sizeof(SwitchInputReport);
    //printf("inputReportSize: %d\n", inputReportSize);

    report[0] = SwitchReportID::REPORT_OUTPUT_21;
    report[1] = last_report_counter;
    memcpy(report+2,&switchReport.inputs,sizeof(SwitchInputReport));

    switch (commandID) {
        case SwitchCommands::GET_CONTROLLER_STATE:
            //printf("SwitchProDriver::set_report: Rpt 0x01 GET_CONTROLLER_STATE\n");
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x03;
            canSend = true;
            break;
        case SwitchCommands::BLUETOOTH_PAIR_REQUEST:
            //printf("SwitchProDriver::set_report: Rpt 0x01 BLUETOOTH_PAIR_REQUEST\n");
            report[13] = 0x81;
            report[14] = commandID;
            report[15] = 0x03;
            canSend = true;
            break;
        case SwitchCommands::REQUEST_DEVICE_INFO:
            //printf("SwitchProDriver::set_report: Rpt 0x01 REQUEST_DEVICE_INFO\n");
            report[13] = 0x82;
            report[14] = 0x02;
            memcpy(&report[15], &deviceInfo, sizeof(deviceInfo));
            canSend = true;
            break;
        case SwitchCommands::SET_MODE:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_MODE\n");
            inputMode = reportData[11];
            report[13] = 0x80;
            report[14] = 0x03;
            report[15] = inputMode;
            canSend = true;
            //printf("Input Mode set to ");
            switch (inputMode) {
                case 0x00:
                    //printf("NFC/IR Polling Data");
                    break;
                case 0x01:
                    //printf("NFC/IR Polling Config");
                    break;
                case 0x02:
                    //printf("NFC/IR Polling Data+Config");
                    break;
                case 0x03:
                    //printf("IR Scan");
                    break;
                case 0x23:
                    //printf("MCU Update");
                    break;
                case 0x30:
                    //printf("Full Input");
                    break;
                case 0x31:
                    //printf("NFC/IR");
                    break;
                case 0x3F:
                    //printf("Simple HID");
                    break;
                case 0x33:
                case 0x35:
                default:
                    //printf("Unknown");
                    break;
            }
            //printf("\n");
            break;
        case SwitchCommands::TRIGGER_BUTTONS:
            //printf("SwitchProDriver::set_report: Rpt 0x01 TRIGGER_BUTTONS\n");
            report[13] = 0x83;
            report[14] = 0x04;
            canSend = true;
            break;
        case SwitchCommands::SET_SHIPMENT:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_SHIPMENT\n");
            report[13] = 0x80;
            report[14] = commandID;
            canSend = true;
            //for (uint8_t i = 2; i < bufsize; i++) {
            //    //printf("%02x ", reportData[i]);
            //}
            //printf("\n");
            break;
        case SwitchCommands::SPI_READ:
            if (reportLength < 16 || reportData[15] > sizeof(report) - 20) return;

            //printf("SwitchProDriver::set_report: Rpt 0x01 SPI_READ\n");
            spiReadAddress = (reportData[14] << 24) | (reportData[13] << 16) | (reportData[12] << 8) | (reportData[11]);
            spiReadSize = reportData[15];
            //printf("Read From: 0x%08x Size %d\n", spiReadAddress, spiReadSize);
            report[13] = 0x90;
            report[14] = reportData[10];
            report[15] = reportData[11];
            report[16] = reportData[12];
            report[17] = reportData[13];
            report[18] = reportData[14];
            report[19] = reportData[15];
            readSPIFlash(&report[20], spiReadAddress, spiReadSize);
            canSend = true;
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::SET_NFC_IR_CONFIG:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_NFC_IR_CONFIG\n");
            report[13] = 0x80;
            report[14] = commandID;
            canSend = true;
            break;
        case SwitchCommands::SET_NFC_IR_STATE:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_NFC_IR_STATE\n");
            report[13] = 0x80;
            report[14] = commandID;
            canSend = true;
            break;
        case SwitchCommands::SET_PLAYER_LIGHTS:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_PLAYER_LIGHTS\n");
            playerID = reportData[11];
            report[13] = 0x80;
            report[14] = commandID;
            canSend = true;
            //printf("Player set to %d\n", playerID);
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::GET_PLAYER_LIGHTS:
            //printf("SwitchProDriver::set_report: Rpt 0x01 GET_PLAYER_LIGHTS\n");
            playerID = reportData[11];
            report[13] = 0xB0;
            report[14] = commandID;
            report[15] = playerID;
            canSend = true;
            //printf("Player is %d\n", playerID);
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::COMMAND_UNKNOWN_33:
            //printf("SwitchProDriver::set_report: Rpt 0x01 COMMAND_UNKNOWN_33\n");
            // Command typically thrown by Chromium to detect if a Switch controller exists. Can ignore.
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x03;
            canSend = true;
            break;
        case SwitchCommands::SET_HOME_LIGHT:
            //printf("SwitchProDriver::set_report: Rpt 0x01 SET_HOME_LIGHT\n");
            // NYI
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x00;
            canSend = true;
            break;
        case SwitchCommands::TOGGLE_IMU:
            //printf("SwitchProDriver::set_report: Rpt 0x01 TOGGLE_IMU\n");
            isIMUEnabled = reportData[11];
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x00;
            canSend = true;
            //printf("IMU set to %d\n", isIMUEnabled);
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::IMU_SENSITIVITY:
            //printf("SwitchProDriver::set_report: Rpt 0x01 IMU_SENSITIVITY\n");
            report[13] = 0x80;
            report[14] = commandID;
            canSend = true;
            break;
        case SwitchCommands::ENABLE_VIBRATION:
            //printf("SwitchProDriver::set_report: Rpt 0x01 ENABLE_VIBRATION\n");
            isVibrationEnabled = reportData[11];
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x00;
            canSend = true;
            //printf("Vibration set to %d\n", isVibrationEnabled);
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::READ_IMU:
            //printf("SwitchProDriver::set_report: Rpt 0x01 READ_IMU\n");
            report[13] = 0xC0;
            report[14] = commandID;
            report[15] = reportData[11];
            report[16] = reportData[12];
            canSend = true;
            //printf("IMU Addr: %02x, Size: %02x\n", reportData[11], reportData[12]);
            //printf("----------------------------------------------\n");
            break;
        case SwitchCommands::GET_VOLTAGE:
            //printf("SwitchProDriver::set_report: Rpt 0x01 GET_VOLTAGE\n");
            report[13] = 0xD0;
            report[14] = 0x50;
            report[15] = 0x83;
            report[16] = 0x06;
            canSend = true;
            break;
        default:
            //printf("SwitchProDriver::set_report: Rpt 0x01 Unknown 0x%02x\n", commandID);
            report[13] = 0x80;
            report[14] = commandID;
            report[15] = 0x03;
            canSend = true;
            break;
    }

    if (canSend) isReportQueued = true;
}

void SwitchProDriver::set_report(uint8_t report_id, hid_report_type_t report_type, const uint8_t *buffer, uint16_t bufsize) {
    if (report_type != HID_REPORT_TYPE_OUTPUT || bufsize < 2 || bufsize > sizeof(report)) return;

    uint8_t switchReportID = buffer[0];
    uint8_t switchReportSubID = buffer[1];
    //printf("SwitchProDriver::set_report Rpt: %02x, Type: %d, Len: %d :: SID: %02x, SSID: %02x\n", report_id, report_type, bufsize, switchReportID, switchReportSubID);
    if (switchReportID == SwitchReportID::REPORT_OUTPUT_00) {
    } else if (switchReportID == SwitchReportID::REPORT_OUTPUT_10) {
        if (isVibrationEnabled) {
            if (bufsize >= 10)
                setSwitchProRumble(controllerType, &buffer[2]);
        } else if (rumbleWatchdogActive) {
            setSwitchProRumbleZero();
        }
    } else if (switchReportID == SwitchReportID::REPORT_FEATURE) {
        if (isVibrationEnabled) {
            if (bufsize >= 10)
                setSwitchProRumble(controllerType, &buffer[2]);
        } else if (rumbleWatchdogActive) {
            setSwitchProRumbleZero();
        }
        memset(report, 0x00, bufsize);
        queuedReportID = report_id;
        handleFeatureReport(switchReportID, switchReportSubID, buffer, bufsize);
    } else if (switchReportID == SwitchReportID::REPORT_CONFIGURATION) {
        memset(report, 0x00, bufsize);
        queuedReportID = report_id;
        handleConfigReport(switchReportID, switchReportSubID, buffer, bufsize);
    } else {
        //printf("SwitchProDriver::set_report Rpt: %02x, Type: %d, Len: %d :: SID: %02x, SSID: %02x\n", report_id, report_type, bufsize, switchReportID, switchReportSubID);
    }
}

void SwitchProDriver::readSPIFlash(uint8_t* dest, uint32_t address, uint8_t size) {
    uint32_t addressBank = address & 0xFFFFFF00;
    uint32_t addressOffset = address & 0x000000FF;
    //printf("Address: %08x, Bank: %04x, Offset: %04x, Size: %d\n", address, addressBank, addressOffset, size);
    std::map<uint32_t, const uint8_t*>::iterator it = spiFlashData.find(addressBank);

    if (it != spiFlashData.end() &&
        addressOffset + size <= (addressBank == 0x6000 ? sizeof(factoryConfigData) : sizeof(userCalibrationData))) {
        // address found
        const uint8_t* data = it->second;
        memcpy(dest, data+addressOffset, size);
        //for (uint8_t i = 0; i < size; i++) printf("%02x ", dest[i]);
        //printf("\n---\n");
    } else {
        // could not find defined address
        //printf("Not Found\n");
        memset(dest, 0xFF, size);
    }
}

// Only XboxOG and Xbox One use vendor control xfer cb
bool SwitchProDriver::vendor_control_xfer_cb(uint8_t rhport, uint8_t stage, tusb_control_request_t const *request) {
    return false;
}

const uint16_t * SwitchProDriver::get_descriptor_string_cb(uint8_t index, uint16_t langid) {
	if (index >= TU_ARRAY_SIZE(switch_pro_string_descriptors))
		return nullptr;

	const char *value = (const char *)switch_pro_string_descriptors[index];
	if (index == 2) value = (const char *)productString;
	return getStringDescriptor(value, index); // getStringDescriptor returns a static array
}

const uint8_t * SwitchProDriver::get_descriptor_device_cb() {
    return (const uint8_t *)&deviceDescriptor;
}

const uint8_t * SwitchProDriver::get_hid_descriptor_report_cb(uint8_t itf) {
    return switch_pro_report_descriptor;
}

const uint8_t * SwitchProDriver::get_descriptor_configuration_cb(uint8_t index) {
    return joyConPair ? switch_pro_pair_configuration_descriptor : switch_pro_configuration_descriptor;
}

void SwitchProDriver::set_report_n(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize) {
    if (itf == 1 && pairRight != nullptr)
        pairRight->set_report(report_id, report_type, buffer, bufsize);
    else
        set_report(report_id, report_type, buffer, bufsize);
}

const uint8_t * SwitchProDriver::get_descriptor_device_qualifier_cb() {
	return nullptr;
}

uint16_t SwitchProDriver::GetJoystickMidValue() {
    return SWITCH_PRO_JOYSTICK_MID;
}
