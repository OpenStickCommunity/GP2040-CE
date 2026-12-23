/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2021 Jason Skuby (mytechtoybox.com)
 */

// GP2040 Libraries
#include "gamepad.h"
#include "enums.pb.h"
#include "storagemanager.h"
#include "types.h"

#include "FlashPROM.h"
#include "CRC32.h"

#include "drivermanager.h"
#include "storagemanager.h"
#include "system.h"

#include "addons/absolute_analog.h"

// MUST BE DEFINED for mpgs
uint32_t getMillis() {
	return to_ms_since_boot(get_absolute_time());
}

uint64_t __not_in_flash_func(getMicro)() {
	return to_us_since_boot(get_absolute_time());
}

Gamepad::Gamepad() :
	options(Storage::getInstance().getGamepadOptions())
	, hotkeyOptions(Storage::getInstance().getHotkeyOptions())
{
}

void Gamepad::setup()
{
	// Configure pin mapping
	GpioMappingInfo* pinMappings = Storage::getInstance().getProfilePinMappings();

	memset(socdModePinMasks, 0, sizeof(socdModePinMasks));
	updateStoredSOCDMode();
	activeSOCDMode = resolvedStoredSOCDMode;

	mapDpadUp       = new GamepadButtonMapping(GAMEPAD_MASK_UP);
	mapDpadDown     = new GamepadButtonMapping(GAMEPAD_MASK_DOWN);
	mapDpadLeft     = new GamepadButtonMapping(GAMEPAD_MASK_LEFT);
	mapDpadRight    = new GamepadButtonMapping(GAMEPAD_MASK_RIGHT);
	mapButtonB1     = new GamepadButtonMapping(GAMEPAD_MASK_B1);
	mapButtonB2     = new GamepadButtonMapping(GAMEPAD_MASK_B2);
	mapButtonB3     = new GamepadButtonMapping(GAMEPAD_MASK_B3);
	mapButtonB4     = new GamepadButtonMapping(GAMEPAD_MASK_B4);
	mapButtonL1     = new GamepadButtonMapping(GAMEPAD_MASK_L1);
	mapButtonR1     = new GamepadButtonMapping(GAMEPAD_MASK_R1);
	mapButtonL2     = new GamepadButtonMapping(GAMEPAD_MASK_L2);
	mapButtonR2     = new GamepadButtonMapping(GAMEPAD_MASK_R2);
	mapButtonS1     = new GamepadButtonMapping(GAMEPAD_MASK_S1);
	mapButtonS2     = new GamepadButtonMapping(GAMEPAD_MASK_S2);
	mapButtonL3     = new GamepadButtonMapping(GAMEPAD_MASK_L3);
	mapButtonR3     = new GamepadButtonMapping(GAMEPAD_MASK_R3);
	mapButtonA1     = new GamepadButtonMapping(GAMEPAD_MASK_A1);
	mapButtonA2     = new GamepadButtonMapping(GAMEPAD_MASK_A2);
	mapButtonA3     = new GamepadButtonMapping(GAMEPAD_MASK_A3);
	mapButtonA4     = new GamepadButtonMapping(GAMEPAD_MASK_A4);
	mapButtonE1     = new GamepadButtonMapping(GAMEPAD_MASK_E1);
	mapButtonE2     = new GamepadButtonMapping(GAMEPAD_MASK_E2);
	mapButtonE3     = new GamepadButtonMapping(GAMEPAD_MASK_E3);
	mapButtonE4     = new GamepadButtonMapping(GAMEPAD_MASK_E4);
	mapButtonE5     = new GamepadButtonMapping(GAMEPAD_MASK_E5);
	mapButtonE6     = new GamepadButtonMapping(GAMEPAD_MASK_E6);
	mapButtonE7     = new GamepadButtonMapping(GAMEPAD_MASK_E7);
	mapButtonE8     = new GamepadButtonMapping(GAMEPAD_MASK_E8);
	mapButtonE9     = new GamepadButtonMapping(GAMEPAD_MASK_E9);
	mapButtonE10    = new GamepadButtonMapping(GAMEPAD_MASK_E10);
	mapButtonE11    = new GamepadButtonMapping(GAMEPAD_MASK_E11);
	mapButtonE12    = new GamepadButtonMapping(GAMEPAD_MASK_E12);
	mapButtonFn     = new GamepadButtonMapping(AUX_MASK_FUNCTION);
	mapButtonDP     = new GamepadButtonMapping(SUSTAIN_DP_MODE_DP);
	mapButtonLS     = new GamepadButtonMapping(SUSTAIN_DP_MODE_LS);
	mapButtonRS     = new GamepadButtonMapping(SUSTAIN_DP_MODE_RS);
	mapDigitalUp    = new GamepadButtonMapping(GAMEPAD_MASK_UP);
	mapDigitalDown  = new GamepadButtonMapping(GAMEPAD_MASK_DOWN);
	mapDigitalLeft  = new GamepadButtonMapping(GAMEPAD_MASK_LEFT);
	mapDigitalRight = new GamepadButtonMapping(GAMEPAD_MASK_RIGHT);
	mapAnalogLSXNeg = new GamepadButtonMapping(ANALOG_DIRECTION_LS_X_NEG);
	mapAnalogLSXPos = new GamepadButtonMapping(ANALOG_DIRECTION_LS_X_POS);
	mapAnalogLSYNeg = new GamepadButtonMapping(ANALOG_DIRECTION_LS_Y_NEG);
	mapAnalogLSYPos = new GamepadButtonMapping(ANALOG_DIRECTION_LS_Y_POS);
	mapAnalogRSXNeg = new GamepadButtonMapping(ANALOG_DIRECTION_RS_X_NEG);
	mapAnalogRSXPos = new GamepadButtonMapping(ANALOG_DIRECTION_RS_X_POS);
	mapAnalogRSYNeg = new GamepadButtonMapping(ANALOG_DIRECTION_RS_Y_NEG);
	mapAnalogRSYPos = new GamepadButtonMapping(ANALOG_DIRECTION_RS_Y_POS);
	map48WayMode    = new GamepadButtonMapping(SUSTAIN_4_8_WAY_MODE);
	mapFocusMode    = new GamepadButtonMapping(SUSTAIN_FOCUS_MODE);

	const auto assignCustomMappingToMaps = [&](GpioMappingInfo mapInfo, Pin_t pin) -> void {
		if (mapDpadUp->buttonMask & mapInfo.customDpadMask)	mapDpadUp->pinMask |= Mask_t{1} << pin;
		if (mapDpadDown->buttonMask & mapInfo.customDpadMask)	mapDpadDown->pinMask |= Mask_t{1} << pin;
		if (mapDpadLeft->buttonMask & mapInfo.customDpadMask)	mapDpadLeft->pinMask |= Mask_t{1} << pin;
		if (mapDpadRight->buttonMask & mapInfo.customDpadMask)	mapDpadRight->pinMask |= Mask_t{1} << pin;
		if (mapButtonB1->buttonMask & mapInfo.customButtonMask)	mapButtonB1->pinMask |= Mask_t{1} << pin;
		if (mapButtonB2->buttonMask & mapInfo.customButtonMask)	mapButtonB2->pinMask |= Mask_t{1} << pin;
		if (mapButtonB3->buttonMask & mapInfo.customButtonMask)	mapButtonB3->pinMask |= Mask_t{1} << pin;
		if (mapButtonB4->buttonMask & mapInfo.customButtonMask)	mapButtonB4->pinMask |= Mask_t{1} << pin;
		if (mapButtonL1->buttonMask & mapInfo.customButtonMask)	mapButtonL1->pinMask |= Mask_t{1} << pin;
		if (mapButtonR1->buttonMask & mapInfo.customButtonMask)	mapButtonR1->pinMask |= Mask_t{1} << pin;
		if (mapButtonL2->buttonMask & mapInfo.customButtonMask)	mapButtonL2->pinMask |= Mask_t{1} << pin;
		if (mapButtonR2->buttonMask & mapInfo.customButtonMask)	mapButtonR2->pinMask |= Mask_t{1} << pin;
		if (mapButtonS1->buttonMask & mapInfo.customButtonMask)	mapButtonS1->pinMask |= Mask_t{1} << pin;
		if (mapButtonS2->buttonMask & mapInfo.customButtonMask)	mapButtonS2->pinMask |= Mask_t{1} << pin;
		if (mapButtonL3->buttonMask & mapInfo.customButtonMask)	mapButtonL3->pinMask |= Mask_t{1} << pin;
		if (mapButtonR3->buttonMask & mapInfo.customButtonMask)	mapButtonR3->pinMask |= Mask_t{1} << pin;
		if (mapButtonA1->buttonMask & mapInfo.customButtonMask)	mapButtonA1->pinMask |= Mask_t{1} << pin;
		if (mapButtonA2->buttonMask & mapInfo.customButtonMask)	mapButtonA2->pinMask |= Mask_t{1} << pin;
		if (mapDigitalUp->buttonMask & mapInfo.customDpadMask)	mapDigitalUp->pinMask |= Mask_t{1} << pin;
		if (mapDigitalDown->buttonMask & mapInfo.customDpadMask)	mapDigitalDown->pinMask |= Mask_t{1} << pin;
		if (mapDigitalLeft->buttonMask & mapInfo.customDpadMask)	mapDigitalLeft->pinMask |= Mask_t{1} << pin;
		if (mapDigitalRight->buttonMask & mapInfo.customDpadMask)	mapDigitalRight->pinMask |= Mask_t{1} << pin;
	};

	for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++)
	{
		switch (pinMappings[pin].action) {
			case GpioAction::BUTTON_PRESS_UP:	mapDpadUp->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_DOWN:	mapDpadDown->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_LEFT:	mapDpadLeft->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_RIGHT:	mapDpadRight->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_B1:	mapButtonB1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_B2:	mapButtonB2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_B3:	mapButtonB3->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_B4:	mapButtonB4->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_L1:	mapButtonL1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_R1:	mapButtonR1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_L2:	mapButtonL2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_R2:	mapButtonR2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_S1:	mapButtonS1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_S2:	mapButtonS2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_L3:	mapButtonL3->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_R3:	mapButtonR3->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_A1:	mapButtonA1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_A2:	mapButtonA2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_A3:	mapButtonA3->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_A4:	mapButtonA4->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E1:	mapButtonE1->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E2:	mapButtonE2->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E3:	mapButtonE3->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E4:	mapButtonE4->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E5:	mapButtonE5->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E6:	mapButtonE6->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E7:	mapButtonE7->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E8:	mapButtonE8->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E9:	mapButtonE9->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E10:	mapButtonE10->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E11:	mapButtonE11->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_E12:	mapButtonE12->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::BUTTON_PRESS_FN:	mapButtonFn->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_DP_MODE_DP:	mapButtonDP->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_DP_MODE_LS:	mapButtonLS->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_DP_MODE_RS:	mapButtonRS->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_UP_PRIO:	socdModePinMasks[SOCD_MODE_UP_PRIORITY] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_NEUTRAL:	socdModePinMasks[SOCD_MODE_NEUTRAL] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_SECOND_WIN:	socdModePinMasks[SOCD_MODE_SECOND_INPUT_PRIORITY] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_FIRST_WIN:	socdModePinMasks[SOCD_MODE_FIRST_INPUT_PRIORITY] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_BYPASS:	socdModePinMasks[SOCD_MODE_BYPASS] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_ADVANCED_1:	socdModePinMasks[SOCD_MODE_ADVANCED_1] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_ADVANCED_2:	socdModePinMasks[SOCD_MODE_ADVANCED_2] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_ADVANCED_3:	socdModePinMasks[SOCD_MODE_ADVANCED_3] |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_SOCD_MODE_ADVANCED_4:	socdModePinMasks[SOCD_MODE_ADVANCED_4] |= Mask_t{1} << pin; break;
			case GpioAction::CUSTOM_BUTTON_COMBO:	assignCustomMappingToMaps(pinMappings[pin], pin); break;
			case GpioAction::DIGITAL_DIRECTION_UP:	mapDigitalUp->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::DIGITAL_DIRECTION_DOWN:	mapDigitalDown->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::DIGITAL_DIRECTION_LEFT:	mapDigitalLeft->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::DIGITAL_DIRECTION_RIGHT:	mapDigitalRight->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_LS_X_NEG:	mapAnalogLSXNeg->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_LS_X_POS:	mapAnalogLSXPos->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_LS_Y_NEG:	mapAnalogLSYNeg->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_LS_Y_POS:	mapAnalogLSYPos->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_RS_X_NEG:	mapAnalogRSXNeg->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_RS_X_POS:	mapAnalogRSXPos->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_RS_Y_NEG:	mapAnalogRSYNeg->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::ANALOG_DIRECTION_RS_Y_POS:	mapAnalogRSYPos->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_4_8_WAY_MODE:	map48WayMode->pinMask |= Mask_t{1} << pin; break;
			case GpioAction::SUSTAIN_FOCUS_MODE: mapFocusMode->pinMask |= Mask_t{1} << pin; break;
			default:				break;
		}
	}

	socdModeAnyPinMask = 0;
	for (const Mask_t mask : socdModePinMasks) {
		socdModeAnyPinMask |= mask;
	}

	// Define our hotkey array
	hotkeys[0] = hotkeyOptions.hotkey01;
	hotkeys[1] = hotkeyOptions.hotkey02;
	hotkeys[2] = hotkeyOptions.hotkey03;
	hotkeys[3] = hotkeyOptions.hotkey04;
	hotkeys[4] = hotkeyOptions.hotkey05;
	hotkeys[5] = hotkeyOptions.hotkey06;
	hotkeys[6] = hotkeyOptions.hotkey07;
	hotkeys[7] = hotkeyOptions.hotkey08;
	hotkeys[8] = hotkeyOptions.hotkey09;
	hotkeys[9] = hotkeyOptions.hotkey10;
	hotkeys[10] = hotkeyOptions.hotkey11;
	hotkeys[11] = hotkeyOptions.hotkey12;
	hotkeys[12] = hotkeyOptions.hotkey13;
	hotkeys[13] = hotkeyOptions.hotkey14;
	hotkeys[14] = hotkeyOptions.hotkey15;
	hotkeys[15] = hotkeyOptions.hotkey16;

	commonHotkeyButtons = UINT32_MAX;
	ledHotkeysAssigned = false;
	for (const HotkeyEntry &hotkey : hotkeys) {
		if (hotkey.action != HOTKEY_NONE)
			commonHotkeyButtons &= hotkey.buttonsMask;
		if (isLedHotkeyAction(static_cast<GamepadHotkey>(hotkey.action)))
			ledHotkeysAssigned = true;
	}
}

/**
 * @brief Undo setup().
 */
void Gamepad::reinit()
{
	delete mapDpadUp;
	delete mapDpadDown;
	delete mapDpadLeft;
	delete mapDpadRight;
	delete mapButtonB1;
	delete mapButtonB2;
	delete mapButtonB3;
	delete mapButtonB4;
	delete mapButtonL1;
	delete mapButtonR1;
	delete mapButtonL2;
	delete mapButtonR2;
	delete mapButtonS1;
	delete mapButtonS2;
	delete mapButtonL3;
	delete mapButtonR3;
	delete mapButtonA1;
	delete mapButtonA2;
	delete mapButtonA3;
	delete mapButtonA4;
	delete mapButtonE1;
	delete mapButtonE2;
	delete mapButtonE3;
	delete mapButtonE4;
	delete mapButtonE5;
	delete mapButtonE6;
	delete mapButtonE7;
	delete mapButtonE8;
	delete mapButtonE9;
	delete mapButtonE10;
	delete mapButtonE11;
	delete mapButtonE12;
	delete mapButtonFn;
	delete mapButtonDP;
	delete mapButtonLS;
	delete mapButtonRS;
	delete mapDigitalUp;
	delete mapDigitalDown;
	delete mapDigitalLeft;
	delete mapDigitalRight;
	delete mapAnalogLSXNeg;
	delete mapAnalogLSXPos;
	delete mapAnalogLSYNeg;
	delete mapAnalogLSYPos;
	delete mapAnalogRSXNeg;
	delete mapAnalogRSXPos;
	delete mapAnalogRSYNeg;
	delete mapAnalogRSYPos;
	delete map48WayMode;
	delete mapFocusMode;

	// reinitialize pin mappings
	this->setup();
}

uint8_t __not_in_flash_func(Gamepad::invertDpadAxes)(uint8_t dpad)
{
	if (options.invertXAxis) {
		bool left = (dpad & mapDpadLeft->buttonMask) != 0;
		bool right = (dpad & mapDpadRight->buttonMask) != 0;
		dpad &= ~(mapDpadLeft->buttonMask | mapDpadRight->buttonMask);
		if (left)
			dpad |= mapDpadRight->buttonMask;
		if (right)
			dpad |= mapDpadLeft->buttonMask;
	}

	if (options.invertYAxis) {
		bool up = (dpad & mapDpadUp->buttonMask) != 0;
		bool down = (dpad & mapDpadDown->buttonMask) != 0;
		dpad &= ~(mapDpadUp->buttonMask | mapDpadDown->buttonMask);
		if (up)
			dpad |= mapDpadDown->buttonMask;
		if (down)
			dpad |= mapDpadUp->buttonMask;
	}
	return dpad;
}

void __not_in_flash_func(Gamepad::process)()
{
	// NOTE: Inverted X/Y-axis must run before SOCD and Dpad processing
	state.dpad = invertDpadAxes(state.dpad);

	// 4-way before SOCD, might have better history without losing any coherent functionality
	if (options.fourWayMode ^ map48WayModeToggle) {
		state.dpad = (state.dpad & 0xF0) | filterToFourWayMode(state.dpad);
	}

	uint8_t currentDpadSnapshot = state.dpad;

	// stash digital-only dpad state for later
	uint8_t dpadOnlyMask = ((currentDpadSnapshot & 0xF0) >> 4);

	// and mask out the mode-specific mask
	uint8_t dpadModeMask = (currentDpadSnapshot & 0x0F);

	// set dpad back to dpad mode-specific state
	state.dpad = dpadModeMask;

	// and join both states before cleanup, but only if the mode is dpad
	// combine dpad mode directions and standalone digital directions
	if (activeDpadMode == DpadMode::DPAD_MODE_DIGITAL) {
		state.dpad |= dpadOnlyMask;
	}

	// clean up after yourself. nobody likes bad inputs.
	state.dpad = runConfiguredSOCDCleaner(state.dpad);

	analogDpad = (activeDpadMode == DpadMode::DPAD_MODE_DIGITAL) ? 0 : state.dpad;

	// since analog modes only care about the dpad mode inputs, set the dpad state to digital only dpad values
	switch (activeDpadMode)
	{
		case DpadMode::DPAD_MODE_LEFT_ANALOG:
			state.lx = dpadToAnalogX(state.dpad);
			state.ly = dpadToAnalogY(state.dpad);
			state.dpad = dpadOnlyMask;
			break;

		case DpadMode::DPAD_MODE_RIGHT_ANALOG:
			state.rx = dpadToAnalogX(state.dpad);
			state.ry = dpadToAnalogY(state.dpad);
			state.dpad = dpadOnlyMask;
			break;

		default:
			break;
	}

	processedButtons = state.buttons;
}

void __not_in_flash_func(Gamepad::read)()
{
	Mask_t values = debouncedGpio;
	// Only Bank 0 pins participate in debouncing.
	if constexpr (NUM_BANK0_GPIOS <= 32)
		values = static_cast<uint32_t>(values);

	// Get the midpoint value for the current mode
	uint16_t joystickMid = GAMEPAD_JOYSTICK_MID;
	if ( DriverManager::getInstance().getDriver() != nullptr ) {
		joystickMid = DriverManager::getInstance().getDriver()->GetJoystickMidValue();
	}

	state.aux = (values != 0 && (values & mapButtonFn->pinMask)) ? mapButtonFn->buttonMask : 0;

	state.dpad = values == 0 ? 0 :
		  ((values & mapDpadUp->pinMask)       ? mapDpadUp->buttonMask              : 0)
		| ((values & mapDpadDown->pinMask)     ? mapDpadDown->buttonMask            : 0)
		| ((values & mapDpadLeft->pinMask)     ? mapDpadLeft->buttonMask            : 0)
		| ((values & mapDpadRight->pinMask)    ? mapDpadRight->buttonMask           : 0)
		| ((values & mapDigitalUp->pinMask)    ? (mapDigitalUp->buttonMask << 4)    : 0)
		| ((values & mapDigitalDown->pinMask)  ? (mapDigitalDown->buttonMask << 4)  : 0)
		| ((values & mapDigitalLeft->pinMask)  ? (mapDigitalLeft->buttonMask << 4)  : 0)
		| ((values & mapDigitalRight->pinMask) ? (mapDigitalRight->buttonMask << 4) : 0)
	;

	state.buttons = values == 0 ? 0 :
		  ((values & mapButtonB1->pinMask)  ? mapButtonB1->buttonMask  : 0)
		| ((values & mapButtonB2->pinMask)  ? mapButtonB2->buttonMask  : 0)
		| ((values & mapButtonB3->pinMask)  ? mapButtonB3->buttonMask  : 0)
		| ((values & mapButtonB4->pinMask)  ? mapButtonB4->buttonMask  : 0)
		| ((values & mapButtonL1->pinMask)  ? mapButtonL1->buttonMask  : 0)
		| ((values & mapButtonR1->pinMask)  ? mapButtonR1->buttonMask  : 0)
		| ((values & mapButtonL2->pinMask)  ? mapButtonL2->buttonMask  : 0)
		| ((values & mapButtonR2->pinMask)  ? mapButtonR2->buttonMask  : 0)
		| ((values & mapButtonS1->pinMask)  ? mapButtonS1->buttonMask  : 0)
		| ((values & mapButtonS2->pinMask)  ? mapButtonS2->buttonMask  : 0)
		| ((values & mapButtonL3->pinMask)  ? mapButtonL3->buttonMask  : 0)
		| ((values & mapButtonR3->pinMask)  ? mapButtonR3->buttonMask  : 0)
		| ((values & mapButtonA1->pinMask)  ? mapButtonA1->buttonMask  : 0)
		| ((values & mapButtonA2->pinMask)  ? mapButtonA2->buttonMask  : 0)
		| ((values & mapButtonA3->pinMask)  ? mapButtonA3->buttonMask  : 0)
		| ((values & mapButtonA4->pinMask)  ? mapButtonA4->buttonMask  : 0)
		| ((values & mapButtonE1->pinMask)  ? mapButtonE1->buttonMask  : 0)
		| ((values & mapButtonE2->pinMask)  ? mapButtonE2->buttonMask  : 0)
		| ((values & mapButtonE3->pinMask)  ? mapButtonE3->buttonMask  : 0)
		| ((values & mapButtonE4->pinMask)  ? mapButtonE4->buttonMask  : 0)
		| ((values & mapButtonE5->pinMask)  ? mapButtonE5->buttonMask  : 0)
		| ((values & mapButtonE6->pinMask)  ? mapButtonE6->buttonMask  : 0)
		| ((values & mapButtonE7->pinMask)  ? mapButtonE7->buttonMask  : 0)
		| ((values & mapButtonE8->pinMask)  ? mapButtonE8->buttonMask  : 0)
		| ((values & mapButtonE9->pinMask)  ? mapButtonE9->buttonMask  : 0)
		| ((values & mapButtonE10->pinMask) ? mapButtonE10->buttonMask : 0)
		| ((values & mapButtonE11->pinMask) ? mapButtonE11->buttonMask : 0)
		| ((values & mapButtonE12->pinMask) ? mapButtonE12->buttonMask : 0)
	;

	// hold current dpad state regardless of input mode -> output, which is determined in process()
	state.dpadOriginal = state.dpad;

	// set the effective dpad mode based on settings + overrides
	if (values & mapButtonDP->pinMask)	activeDpadMode = DpadMode::DPAD_MODE_DIGITAL;
	else if (values & mapButtonLS->pinMask)	activeDpadMode = DpadMode::DPAD_MODE_LEFT_ANALOG;
	else if (values & mapButtonRS->pinMask)	activeDpadMode = DpadMode::DPAD_MODE_RIGHT_ANALOG;
	else					activeDpadMode = options.dpadMode;

	SOCDMode socdMode = resolvedStoredSOCDMode;
	if (values & socdModeAnyPinMask) {
		for (uint8_t mode = 0; mode <= SOCD_MODE_ADVANCED_4; mode++) {
			if (values & socdModePinMasks[mode]) {
				socdMode = resolveSOCDMode(options, (SOCDMode)mode);
				break;
			}
		}
	}
	activeSOCDMode = socdMode;

	map48WayModeToggle = (values & map48WayMode->pinMask);

	if (values & mapAnalogLSXNeg->pinMask) {
		state.lx = GAMEPAD_JOYSTICK_MIN;
	} else if (values & mapAnalogLSXPos->pinMask) {
		state.lx = GAMEPAD_JOYSTICK_MAX;
	} else {
		state.lx = joystickMid;
	}
	if (values & mapAnalogLSYNeg->pinMask) {
		state.ly = GAMEPAD_JOYSTICK_MIN;
	} else if (values & mapAnalogLSYPos->pinMask) {
		state.ly = GAMEPAD_JOYSTICK_MAX;
	} else {
		state.ly = joystickMid;
	}

	if (values & mapAnalogRSXNeg->pinMask) {
		state.rx = GAMEPAD_JOYSTICK_MIN;
	} else if (values & mapAnalogRSXPos->pinMask) {
		state.rx = GAMEPAD_JOYSTICK_MAX;
	} else {
		state.rx = joystickMid;
	}
	if (values & mapAnalogRSYNeg->pinMask) {
		state.ry = GAMEPAD_JOYSTICK_MIN;
	} else if (values & mapAnalogRSYPos->pinMask) {
		state.ry = GAMEPAD_JOYSTICK_MAX;
	} else {
		state.ry = joystickMid;
	}

	state.lt = 0;
	state.rt = 0;
}

void __not_in_flash_func(Gamepad::hotkey)() {
	pendingLedHotkeyAction = HOTKEY_LEDS_NONE;

	if (options.lockHotkeys) {
		ledHotkeyAction = pendingLedHotkeyAction;
		return;
	}

	uint32_t hotkeyButtons = state.buttons | processedButtons;
	if ((hotkeyButtons & commonHotkeyButtons) != commonHotkeyButtons) {
		lastAction = HOTKEY_NONE;
		ledHotkeyAction = pendingLedHotkeyAction;
		return;
	}

	// Look for a hot-key
	bool hasHotkey = false;
	uint8_t usedDpad = 0;
	for(int i = 0; i < 16; i++) {
		const HotkeyEntry &hotkey = hotkeys[i];
		if (hotkey.action != 0 && (hotkeyButtons & hotkey.buttonsMask) == hotkey.buttonsMask &&
				pressedDpadPhysical(hotkey.dpadMask) && pressedAux(hotkey.auxMask)) {
			usedDpad |= hotkey.dpadMask;
			hotkeyButtons &= ~hotkey.buttonsMask;
			processHotkeyAction(selectHotkey(hotkey));
			hasHotkey = true;
		}
	}
	if (hasHotkey == false ) {
		lastAction = HOTKEY_NONE;
	}
	ledHotkeyAction = pendingLedHotkeyAction;

	const uint8_t stickDpad = analogDpad & ~invertDpadAxes(usedDpad & GAMEPAD_MASK_DPAD);
	if (stickDpad != analogDpad) {
		if (activeDpadMode == DpadMode::DPAD_MODE_LEFT_ANALOG) {
			state.lx = dpadToAnalogX(stickDpad);
			state.ly = dpadToAnalogY(stickDpad);
		} else if (activeDpadMode == DpadMode::DPAD_MODE_RIGHT_ANALOG) {
			state.rx = dpadToAnalogX(stickDpad);
			state.ry = dpadToAnalogY(stickDpad);
		}
	}
}

void Gamepad::clearState() {
	state.dpad = 0;
	state.buttons = 0;
	state.aux = 0;
	state.lx = GAMEPAD_JOYSTICK_MID;
	state.ly = GAMEPAD_JOYSTICK_MID;
	state.rx = GAMEPAD_JOYSTICK_MID;
	state.ry = GAMEPAD_JOYSTICK_MID;
	state.lt = 0;
	state.rt = 0;
}

void Gamepad::clearRumbleState() {
	auxState.haptics.leftActuator.active = false;
	auxState.haptics.leftActuator.intensity = 0;
	auxState.haptics.rightActuator.active = false;
	auxState.haptics.rightActuator.intensity = 0;
	auxState.haptics.leftTrigger.active = false;
	auxState.haptics.leftTrigger.intensity = 0;
	auxState.haptics.rightTrigger.active = false;
	auxState.haptics.rightTrigger.intensity = 0;
}

SOCDMode Gamepad::getStoredSOCDMode() const {
	const GpioMappings& profile = Storage::getInstance().getActiveProfileMappings();
	return profile.socdModeOverride ? profile.socdMode : options.socdMode;
}

void Gamepad::setSOCDMode(SOCDMode socdMode) {
	GpioMappings& profile = Storage::getInstance().getActiveProfileMappings();
	if (profile.socdModeOverride) {
		profile.socdMode = socdMode;
	} else {
		options.socdMode = socdMode;
	}
	updateStoredSOCDMode();
}

void Gamepad::setInputMode(InputMode inputMode) {
	options.inputMode = inputMode;
	updateStoredSOCDMode();
}

void Gamepad::updateStoredSOCDMode() {
	resolvedStoredSOCDMode = resolveSOCDMode(options, getStoredSOCDMode());
}

uint8_t Gamepad::runConfiguredSOCDCleaner(uint8_t dpad) {
	const SOCDMode mode = activeSOCDMode;
	if (!isAdvancedSOCDMode(mode)) {
		return runSOCDCleaner(mode, dpad);
	}

	const uint8_t slotIndex = mode - SOCD_MODE_ADVANCED_1;
	SOCDAxisMode upDownMode = options.advancedSOCDSlots[slotIndex].upDownMode;
	SOCDAxisMode leftRightMode = options.advancedSOCDSlots[slotIndex].leftRightMode;

	if (socdRequiresCleaning(options)) {
		if (upDownMode == SOCD_AXIS_MODE_OFF) upDownMode = SOCD_AXIS_MODE_NEUTRAL;
		if (leftRightMode == SOCD_AXIS_MODE_OFF) leftRightMode = SOCD_AXIS_MODE_NEUTRAL;
	}

	return runSOCDCleanerPerAxis(upDownMode, leftRightMode, dpad);
}

/**
 * @brief Take a hotkey action if it hasn't already been taken, modifying state/options appropriately.
 */
void Gamepad::processHotkeyAction(GamepadHotkey action) {
	bool reqSave = false;
	switch (action) {
		case HOTKEY_DPAD_DIGITAL:
			if (action != lastAction) {
				options.dpadMode = DPAD_MODE_DIGITAL;
				reqSave = true;
			}
			break;
		case HOTKEY_DPAD_LEFT_ANALOG:
			if (action != lastAction) {
				options.dpadMode = DPAD_MODE_LEFT_ANALOG;
				reqSave = true;
			}
			break;
		case HOTKEY_DPAD_RIGHT_ANALOG:
			if (action != lastAction) {
				options.dpadMode = DPAD_MODE_RIGHT_ANALOG;
				reqSave = true;
			}
			break;
		case HOTKEY_HOME_BUTTON:
			state.buttons |= GAMEPAD_MASK_A1;
			break;
		case HOTKEY_L3_BUTTON:
			state.buttons |= GAMEPAD_MASK_L3;
			break;
		case HOTKEY_R3_BUTTON:
			state.buttons |= GAMEPAD_MASK_R3;
			break;
		case HOTKEY_B1_BUTTON:
			state.buttons |= GAMEPAD_MASK_B1;
			break;
		case HOTKEY_B2_BUTTON:
			state.buttons |= GAMEPAD_MASK_B2;
			break;
		case HOTKEY_B3_BUTTON:
			state.buttons |= GAMEPAD_MASK_B3;
			break;
		case HOTKEY_B4_BUTTON:
			state.buttons |= GAMEPAD_MASK_B4;
			break;
		case HOTKEY_L1_BUTTON:
			state.buttons |= GAMEPAD_MASK_L1;
			break;
		case HOTKEY_R1_BUTTON:
			state.buttons |= GAMEPAD_MASK_R1;
			break;
		case HOTKEY_L2_BUTTON:
			state.buttons |= GAMEPAD_MASK_L2;
			break;
		case HOTKEY_R2_BUTTON:
			state.buttons |= GAMEPAD_MASK_R2;
			break;
		case HOTKEY_S1_BUTTON:
			state.buttons |= GAMEPAD_MASK_S1;
			break;
		case HOTKEY_S2_BUTTON:
			state.buttons |= GAMEPAD_MASK_S2;
			break;
		case HOTKEY_A1_BUTTON:
			state.buttons |= GAMEPAD_MASK_A1;
			break;
		case HOTKEY_A2_BUTTON:
			state.buttons |= GAMEPAD_MASK_A2;
			break;
		case HOTKEY_A3_BUTTON:
			state.buttons |= GAMEPAD_MASK_A3;
			break;
		case HOTKEY_A4_BUTTON:
			state.buttons |= GAMEPAD_MASK_A4;
			break;
		case HOTKEY_DPAD_UP:
			state.dpad |= GAMEPAD_MASK_UP;
			break;
		case HOTKEY_DPAD_DOWN:
			state.dpad |= GAMEPAD_MASK_DOWN;
			break;
		case HOTKEY_DPAD_LEFT:
			state.dpad |= GAMEPAD_MASK_LEFT;
			break;
		case HOTKEY_DPAD_RIGHT:
			state.dpad |= GAMEPAD_MASK_RIGHT;
			break;
		case HOTKEY_SOCD_UP_PRIORITY:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_UP_PRIORITY);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_NEUTRAL:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_NEUTRAL);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_LAST_INPUT:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_SECOND_INPUT_PRIORITY);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_FIRST_INPUT:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_FIRST_INPUT_PRIORITY);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_BYPASS:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_BYPASS);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_ADVANCED_1:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_ADVANCED_1);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_ADVANCED_2:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_ADVANCED_2);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_ADVANCED_3:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_ADVANCED_3);
				reqSave = true;
			}
			break;
		case HOTKEY_SOCD_ADVANCED_4:
			if (action != lastAction) {
				setSOCDMode(SOCD_MODE_ADVANCED_4);
				reqSave = true;
			}
			break;
		case HOTKEY_REBOOT_DEFAULT:
			if (action != lastAction) {
				EventManager::getInstance().triggerEvent(new GPRestartEvent((System::BootMode)System::BootMode::DEFAULT));
			}
			break;
		case HOTKEY_REBOOT_WEBCONFIG:
			if (action != lastAction) {
				EventManager::getInstance().triggerEvent(new GPRestartEvent((System::BootMode)System::BootMode::WEBCONFIG));
			}
			break;
		case HOTKEY_REBOOT_USB:
			if (action != lastAction) {
				EventManager::getInstance().triggerEvent(new GPRestartEvent((System::BootMode)System::BootMode::USB));
			}
			break;
		case HOTKEY_SAVE_CONFIG:
			if (action != lastAction) {
				Storage::getInstance().save(true);
			}
			break;
		case HOTKEY_CAPTURE_BUTTON:
			state.buttons |= GAMEPAD_MASK_A2;
			break;
		case HOTKEY_TOUCHPAD_BUTTON:
			state.buttons |= GAMEPAD_MASK_A2;
			break;
		case HOTKEY_INVERT_X_AXIS:
			if (action != lastAction) {
				options.invertXAxis = !options.invertXAxis;
				reqSave = true;
			}
			break;
		case HOTKEY_INVERT_Y_AXIS:
			if (action != lastAction) {
				options.invertYAxis = !options.invertYAxis;
				reqSave = true;
			}
			break;
		case HOTKEY_TOGGLE_4_WAY_MODE:
			if (action != lastAction) {
				options.fourWayMode = !options.fourWayMode;
				reqSave = true;
			}
			break;
		case HOTKEY_ENABLE_4_WAY_MODE:
			if (action != lastAction) {
				options.fourWayMode = true;
				reqSave = true;
			}
			break;
		case HOTKEY_DISABLE_4_WAY_MODE:
			if (action != lastAction) {
				options.fourWayMode = false;
				reqSave = true;
			}
			break;
		case HOTKEY_TOGGLE_DDI_4_WAY_MODE:
			if (action != lastAction) {
				DualDirectionalOptions& ddiOpt = Storage::getInstance().getAddonOptions().dualDirectionalOptions;
				ddiOpt.fourWayMode = !ddiOpt.fourWayMode;
				reqSave = true;
			}
			break;
		case HOTKEY_LOAD_PROFILE_1:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(1)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_LOAD_PROFILE_2:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(2)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_LOAD_PROFILE_3:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(3)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_LOAD_PROFILE_4:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(4)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_LOAD_PROFILE_5:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(5)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_LOAD_PROFILE_6:
			if (action != lastAction) {
				if (Storage::getInstance().setProfile(6)) {
					reqSave = true;
				}
			}
			break;
		case HOTKEY_NEXT_PROFILE:
			if (action != lastAction) {
				Storage::getInstance().nextProfile();
				reqSave = true;
			}
			break;
		case HOTKEY_PREVIOUS_PROFILE:
			if (action != lastAction) {
				Storage::getInstance().previousProfile();
				reqSave = true;
			}
			break;
		case HOTKEY_TURBO_COUNT_UP:
			if (action != lastAction) {
				TurboOptions &turboOptions = Storage::getInstance().getAddonOptions().turboOptions;
				turboOptions.shotCount++;
			}
			break;
		case HOTKEY_TURBO_COUNT_DOWN:
			if (action != lastAction) {
				TurboOptions &turboOptions = Storage::getInstance().getAddonOptions().turboOptions;
				turboOptions.shotCount--;
			}
			break;
		case HOTKEY_MENU_NAV_UP:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_UP));
            }
			break;
		case HOTKEY_MENU_NAV_DOWN:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_DOWN));
            }
			break;
		case HOTKEY_MENU_NAV_LEFT:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_LEFT));
            }
			break;
		case HOTKEY_MENU_NAV_RIGHT:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_RIGHT));
            }
			break;
		case HOTKEY_MENU_NAV_SELECT:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_SELECT));
            }
			break;
		case HOTKEY_MENU_NAV_BACK:
			if (action != lastAction) {
                EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_BACK));
            }
			break;
		case HOTKEY_MENU_NAV_TOGGLE:
			if (action != lastAction) {
				EventManager::getInstance().triggerEvent(new GPMenuNavigateEvent(GpioAction::MENU_NAVIGATION_TOGGLE));
			}
			break;
		case HOTKEY_FOCUS_MODE_TOGGLE:
		{
			auto &focusModeOptions = Storage::getInstance().getAddonOptions().focusModeOptions;

			if( !focusModeOptions.overrideEnabled )
			{
				if (action != lastAction)
				{
					focusModeOptions.overrideEnabled = true;
					reqSave = true;
				}
			}
			else // override is already enabled, hold action to disable
			{
				//start timer if last action was not HOTKEY_FOCUS_MODE_TOGGLE (i.e.. it has not been held), or
				//if the timer has not yet been started
				if( lastAction != action || is_nil_time(disableFocusModeTimeout))
				{
					constexpr uint32_t focusModeToggleHoldMs = 2000;
					disableFocusModeTimeout = make_timeout_time_ms(focusModeToggleHoldMs);
				}

				if( time_reached( disableFocusModeTimeout ) )
				{
					disableFocusModeTimeout = nil_time;
					focusModeOptions.overrideEnabled = false;
					reqSave = true;
				}
			}
		}
			break;
		case HOTKEY_LS_UP:
			state.ly = GAMEPAD_JOYSTICK_MIN;
			break;
		case HOTKEY_LS_DOWN:
			state.ly = GAMEPAD_JOYSTICK_MAX;
			break;
		case HOTKEY_LS_LEFT:
			state.lx = GAMEPAD_JOYSTICK_MIN;
			break;
		case HOTKEY_LS_RIGHT:
			state.lx = GAMEPAD_JOYSTICK_MAX;
			break;
		case HOTKEY_RS_UP:
			state.ry = GAMEPAD_JOYSTICK_MIN;
			break;
		case HOTKEY_RS_DOWN:
			state.ry = GAMEPAD_JOYSTICK_MAX;
			break;
		case HOTKEY_RS_LEFT:
			state.rx = GAMEPAD_JOYSTICK_MIN;
			break;
		case HOTKEY_RS_RIGHT:
			state.rx = GAMEPAD_JOYSTICK_MAX;
			break;
		case HOTKEY_ABSOLUTE_ANALOG_1:
			applyAbsoluteAnalogValue(state, 0);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_2:
			applyAbsoluteAnalogValue(state, 1);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_3:
			applyAbsoluteAnalogValue(state, 2);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_4:
			applyAbsoluteAnalogValue(state, 3);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_5:
			applyAbsoluteAnalogValue(state, 4);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_6:
			applyAbsoluteAnalogValue(state, 5);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_7:
			applyAbsoluteAnalogValue(state, 6);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_8:
			applyAbsoluteAnalogValue(state, 7);
			break;
		case HOTKEY_ABSOLUTE_ANALOG_9:
			applyAbsoluteAnalogValue(state, 8);
			break;

		case HOTKEY_LEDS_PROFILE_UP:
		case HOTKEY_LEDS_PROFILE_DOWN:
		case HOTKEY_LEDS_PRESS_PARAMETER_CYCLE:
		case HOTKEY_LEDS_CASE_PARAMETER_CYCLE:
		case HOTKEY_LEDS_PARAMETER_CYCLE:
		case HOTKEY_LEDS_PARAMETER_UNUSED:
		case HOTKEY_LEDS_BRIGHTNESS_UP:
		case HOTKEY_LEDS_BRIGHTNESS_DOWN:
		case HOTKEY_LEDS_PROFILE_1:
		case HOTKEY_LEDS_PROFILE_2:
		case HOTKEY_LEDS_PROFILE_3:
		case HOTKEY_LEDS_PROFILE_4:
		case HOTKEY_LEDS_OFF:
			pendingLedHotkeyAction = action;
			break;

		default: // Unknown action
			break;
	}

	// only save if requested
	if (reqSave) {
		EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
	}

	lastAction = action;
}
