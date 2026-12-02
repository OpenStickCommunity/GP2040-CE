#include "addons/dualdirectional.h"
#include <algorithm>
#include <array>
#include "storagemanager.h"
#include "helper.h"
#include "config.pb.h"
#include "types.h"

bool DualDirectionalInput::available() {
    return Storage::getInstance().getAddonOptions().dualDirectionalOptions.enabled;
}

void DualDirectionalInput::setup() {
    mapDpadUp    = new GamepadButtonMapping(GAMEPAD_MASK_UP);
    mapDpadDown  = new GamepadButtonMapping(GAMEPAD_MASK_DOWN);
    mapDpadLeft  = new GamepadButtonMapping(GAMEPAD_MASK_LEFT);
    mapDpadRight = new GamepadButtonMapping(GAMEPAD_MASK_RIGHT);

    GpioMappingInfo* pinMappings = Storage::getInstance().getProfilePinMappings();
    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++)
    {
        switch (pinMappings[pin].action) {
            case GpioAction::BUTTON_PRESS_DDI_UP:    mapDpadUp->pinMask |= Mask_t{1} << pin; break;
            case GpioAction::BUTTON_PRESS_DDI_DOWN:  mapDpadDown->pinMask |= Mask_t{1} << pin; break;
            case GpioAction::BUTTON_PRESS_DDI_LEFT:  mapDpadLeft->pinMask |= Mask_t{1} << pin; break;
            case GpioAction::BUTTON_PRESS_DDI_RIGHT: mapDpadRight->pinMask |= Mask_t{1} << pin; break;
            default:                                 break;
        }
    }

    dualState = 0;

    lastGPUD = DIRECTION_NONE;
    lastGPLR = DIRECTION_NONE;

    lastDualUD = DIRECTION_NONE;
    lastDualLR = DIRECTION_NONE;
}

/**
 * Reinitialize masks and DDI states.
 */
void DualDirectionalInput::reinit()
{
    delete mapDpadUp;
    delete mapDpadDown;
    delete mapDpadLeft;
    delete mapDpadRight;
    this->setup();
}


uint8_t DualDirectionalInput::updateDpadDDI(uint8_t dpad, DpadDirection direction)
{
	static bool inList[] = {false, false, false, false, false}; // correspond to DpadDirection: none, up, down, left, right
	static std::array<DpadDirection, 4> dpadList{};
	static uint8_t dpadCount = 0;

	if(dpad & getMaskFromDirection(direction))
	{
		if(!inList[direction])
		{
			dpadList[dpadCount++] = direction;
			inList[direction] = true;
		}
	}
	else
	{
		if(inList[direction])
		{
			dpadCount = std::remove(dpadList.begin(), dpadList.begin() + dpadCount, direction) - dpadList.begin();
			inList[direction] = false;
		}
	}

	if(dpadCount == 0) {
		return 0;
	}
	else {
		return getMaskFromDirection(dpadList[dpadCount - 1]);
	}
}

/**
 * @brief Filter diagonals out of the dpad, making the device work as a 4-way lever.
 *
 * The most recent cardinal direction wins.
 *
 * @param dpad The GameState.dpad value.
 * @return uint8_t The new dpad value.
 */
uint8_t DualDirectionalInput::filterToFourWayModeDDI(uint8_t dpad)
{
	updateDpadDDI(dpad, DIRECTION_UP);
	updateDpadDDI(dpad, DIRECTION_DOWN);
	updateDpadDDI(dpad, DIRECTION_LEFT);
	return updateDpadDDI(dpad, DIRECTION_RIGHT);
}


void DualDirectionalInput::preprocess()
{
    const DualDirectionalOptions& options = Storage::getInstance().getAddonOptions().dualDirectionalOptions;
    Gamepad * gamepad = Storage::getInstance().GetGamepad();
    Mask_t values = gamepad->debouncedGpio;

    dualState = 0
            | ((values & mapDpadUp->pinMask)    ? mapDpadUp->buttonMask : 0)
            | ((values & mapDpadDown->pinMask)  ? mapDpadDown->buttonMask : 0)
            | ((values & mapDpadLeft->pinMask)  ? mapDpadLeft->buttonMask : 0)
            | ((values & mapDpadRight->pinMask) ? mapDpadRight->buttonMask : 0);

    SOCDMode udMode, lrMode;
    getSOCDModes(gamepad, udMode, lrMode);

    // 4-way before SOCD, might have better history without losing any coherent functionality
    if (options.fourWayMode) {
        dualState = filterToFourWayModeDDI(dualState);
    }

    // SOCD clean the dual inputs based on the mode in the gamepad config
    SOCDDualClean(udMode, lrMode);
}

void DualDirectionalInput::process()
{
    const DualDirectionalOptions& options = Storage::getInstance().getAddonOptions().dualDirectionalOptions;
    Gamepad * gamepad = Storage::getInstance().GetGamepad();
    uint8_t dualOut = dualState;
    SOCDMode udMode, lrMode;
    getSOCDModes(gamepad, udMode, lrMode);
    uint8_t gamepadDpad = gpadToBinary(gamepad->getActiveDpadMode(), gamepad->state);

    // in mixed mode, we need to combine/re-clean the gamepad and DDI outputs to create a coherent behavior
    // reminder that combination mode none with the DDI output set to the same thing as the gamepad
    // output is, in practice, the same behavior as mixed mode, so it also is addressed here
    if (options.combineMode == DualDirectionalCombinationMode::MIXED_MODE ||
            (options.combineMode == DualDirectionalCombinationMode::NONE_MODE &&
             gamepad->getActiveDpadMode() == options.dpadMode)) {
        // each axis is mixed on its own, since Advanced SOCD can give the two axes different modes
        const uint8_t bypassOut = dualOut | gamepadDpad;
        // neutral/up priority SOCD cleaning are pretty simple, they just need to be re-neutralized
        const uint8_t combineOut = SOCDCombine(udMode, lrMode, gamepadDpad);
        // first/last input wins SOCD need a complicated re-clean
        const uint8_t cleanOut = SOCDGamepadClean(bypassOut,
            udMode == SOCD_MODE_SECOND_INPUT_PRIORITY, lrMode == SOCD_MODE_SECOND_INPUT_PRIORITY);
        auto axisOut = [&](SOCDMode mode, uint8_t axisMask) -> uint8_t {
            if (mode == SOCD_MODE_UP_PRIORITY || mode == SOCD_MODE_NEUTRAL) return combineOut & axisMask;
            if (mode == SOCD_MODE_BYPASS) return bypassOut & axisMask;
            return cleanOut & axisMask;
        };
        dualOut = axisOut(udMode, GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN) |
                  axisOut(lrMode, GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT);
        OverrideGamepad(gamepad, gamepad->getActiveDpadMode(), dualOut);
    } else if (options.combineMode != DualDirectionalCombinationMode::NONE_MODE) {
        // this is either of the override modes, which we will treat the same way --- they replace
        // the gamepad entirely in certain conditions: DDI Override if it has any data,
        // Gamepad Override if gamepad doesn't have any data
        if ((options.combineMode == DualDirectionalCombinationMode::DUAL_MODE && dualOut != 0) ||
                (options.combineMode == DualDirectionalCombinationMode::GAMEPAD_MODE && gamepadDpad == 0)) {
            OverrideGamepad(gamepad, gamepad->getActiveDpadMode(), dualOut);
        }
    } else {
        // the DDI and gamepad outputs don't need to be mixed, so just apply DDI output to the gamepad
        OverrideGamepad(gamepad, options.dpadMode, dualOut);
    }
}

void DualDirectionalInput::OverrideGamepad(Gamepad * gamepad, DpadMode mode, uint8_t dpad) {
    switch (mode) {
        case DPAD_MODE_LEFT_ANALOG:
            gamepad->state.lx = dpadToAnalogX(dpad);
            gamepad->state.ly = dpadToAnalogY(dpad);
            break;
        case DPAD_MODE_RIGHT_ANALOG:
            gamepad->state.rx = dpadToAnalogX(dpad);
            gamepad->state.ry = dpadToAnalogY(dpad);
            break;
        case DPAD_MODE_DIGITAL:
            gamepad->state.dpad = dpad;
            break;
    }
}

uint8_t DualDirectionalInput::SOCDGamepadClean(uint8_t gamepadState, bool udLastWin, bool lrLastWin) {
    // Gamepad SOCD Last-Win OR First-Win Clean
    switch (gamepadState & (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN)) {
        case (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN): // If last state was Up or Down, exclude it from our gamepad
            if (lastGPUD == DIRECTION_NONE) gamepadState ^= (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN);
            else if (udLastWin) gamepadState ^= (lastGPUD == DIRECTION_UP) ? GAMEPAD_MASK_UP : GAMEPAD_MASK_DOWN;
            else gamepadState ^= (lastGPUD == DIRECTION_UP) ? GAMEPAD_MASK_DOWN : GAMEPAD_MASK_UP;
            break;
        case GAMEPAD_MASK_UP:
            gamepadState |= GAMEPAD_MASK_UP;
            lastGPUD = DIRECTION_UP;
            break;
        case GAMEPAD_MASK_DOWN:
            gamepadState |= GAMEPAD_MASK_DOWN;
            lastGPUD = DIRECTION_DOWN;
            break;
        default:
            lastGPUD = DIRECTION_NONE;
            break;
    }
    switch (gamepadState & (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT)) {
        case (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT):
            if (lastGPLR != DIRECTION_NONE)
                if (lrLastWin) gamepadState ^= (lastGPLR == DIRECTION_LEFT) ? GAMEPAD_MASK_LEFT : GAMEPAD_MASK_RIGHT;
                else gamepadState ^= (lastGPLR == DIRECTION_LEFT) ? GAMEPAD_MASK_RIGHT : GAMEPAD_MASK_LEFT;
            else
                gamepadState ^= (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT);
            break;
        case GAMEPAD_MASK_LEFT:
            gamepadState |= GAMEPAD_MASK_LEFT;
            lastGPLR = DIRECTION_LEFT;
            break;
        case GAMEPAD_MASK_RIGHT:
            gamepadState |= GAMEPAD_MASK_RIGHT;
            lastGPLR = DIRECTION_RIGHT;
            break;
        default:
            lastGPLR = DIRECTION_NONE;
            break;
    }
    return gamepadState;
}


uint8_t DualDirectionalInput::SOCDCombine(SOCDMode udMode, SOCDMode lrMode, uint8_t gamepadState) {
    uint8_t outState = dualState | gamepadState;

    switch (outState & (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN)) {
        case (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN): // If last state was Up or Down, exclude it from our gamepad
            if ( udMode == SOCD_MODE_NEUTRAL )
                outState ^= (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN);
            else if ( udMode == SOCD_MODE_UP_PRIORITY )
                outState ^= GAMEPAD_MASK_DOWN; // keep Up and any Left/Right
            break;
        default:
            break;
    }
    switch (outState & (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT)) {
        case (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT):
            if ( lrMode != SOCD_MODE_BYPASS )
                outState ^= (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT);
            break;
        default:
            break;
    }

    return outState;
}

void DualDirectionalInput::SOCDDualClean(SOCDMode udMode, SOCDMode lrMode) {
    // Dual SOCD Last-Win Clean
    SOCDMode socdMode = udMode;
    if (socdMode != SOCD_MODE_BYPASS)
    switch (dualState & (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN)) {
        case (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN): // If last state was Up or Down, exclude it from our gamepad
            if ( socdMode == SOCD_MODE_UP_PRIORITY ) {
                dualState ^= GAMEPAD_MASK_DOWN; // Remove Down
                lastDualUD = DIRECTION_UP; // We're in UP mode
            } else if ( socdMode == SOCD_MODE_SECOND_INPUT_PRIORITY && lastDualUD != DIRECTION_NONE ) {
                dualState ^= (lastDualUD == DIRECTION_UP) ? GAMEPAD_MASK_UP : GAMEPAD_MASK_DOWN;
            } else if ( socdMode == SOCD_MODE_FIRST_INPUT_PRIORITY && lastDualUD != DIRECTION_NONE ) {
                dualState ^= (lastDualUD == DIRECTION_UP) ? GAMEPAD_MASK_DOWN : GAMEPAD_MASK_UP;
            } else {
                dualState ^= (GAMEPAD_MASK_UP | GAMEPAD_MASK_DOWN); // Remove UP and Down in Neutral
                lastDualUD = DIRECTION_NONE;
            }
            break;
        case GAMEPAD_MASK_UP:
            lastDualUD = DIRECTION_UP;
            break;
        case GAMEPAD_MASK_DOWN:
            lastDualUD = DIRECTION_DOWN;
            break;
        default:
            lastDualUD = DIRECTION_NONE;
            break;
    }
    socdMode = lrMode;
    if (socdMode != SOCD_MODE_BYPASS)
    switch (dualState & (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT)) {
        case (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT):
            if ( socdMode == SOCD_MODE_UP_PRIORITY || socdMode == SOCD_MODE_NEUTRAL ) {
                dualState ^= (GAMEPAD_MASK_LEFT | GAMEPAD_MASK_RIGHT); // Remove L + R to Neutral
                lastDualLR = DIRECTION_NONE;
            } else if ( socdMode == SOCD_MODE_SECOND_INPUT_PRIORITY || socdMode == SOCD_MODE_FIRST_INPUT_PRIORITY ) {
                if (lastDualLR != DIRECTION_NONE)
                    if (socdMode == SOCD_MODE_SECOND_INPUT_PRIORITY) dualState ^= (lastDualLR == DIRECTION_LEFT) ? GAMEPAD_MASK_LEFT : GAMEPAD_MASK_RIGHT; // Last Win
                    else dualState ^= (lastDualLR == DIRECTION_LEFT) ? GAMEPAD_MASK_RIGHT : GAMEPAD_MASK_LEFT; // First Win
                else
                    lastDualLR = DIRECTION_NONE;
            }
            break;
        case GAMEPAD_MASK_LEFT:
            lastDualLR = DIRECTION_LEFT;
            break;
        case GAMEPAD_MASK_RIGHT:
            lastDualLR = DIRECTION_RIGHT;
            break;
        default:
            lastDualLR = DIRECTION_NONE;
            break;
    }
}

uint8_t DualDirectionalInput::gpadToBinary(DpadMode dpadMode, GamepadState state) {
    uint8_t out = 0;
    switch(dpadMode) { // Convert gamepad to dual if we're in mixed
        case DPAD_MODE_DIGITAL:
            out = state.dpad;
            break;
        case DPAD_MODE_LEFT_ANALOG:
            if ( state.lx == GAMEPAD_JOYSTICK_MIN) {
                out = out | GAMEPAD_MASK_LEFT;
            } else if ( state.lx == GAMEPAD_JOYSTICK_MAX) {
                out = out | GAMEPAD_MASK_RIGHT;
            }
            if ( state.ly == GAMEPAD_JOYSTICK_MIN) {
                out = out | GAMEPAD_MASK_UP;
            } else if ( state.ly == GAMEPAD_JOYSTICK_MAX) {
                out = out | GAMEPAD_MASK_DOWN;
            }
            break;
        case DPAD_MODE_RIGHT_ANALOG:
            if ( state.rx == GAMEPAD_JOYSTICK_MIN) {
                out = out | GAMEPAD_MASK_LEFT;
            } else if ( state.rx == GAMEPAD_JOYSTICK_MAX) {
                out = out | GAMEPAD_MASK_RIGHT;
            }
            if ( state.ry == GAMEPAD_JOYSTICK_MIN) {
                out = out | GAMEPAD_MASK_UP;
            } else if ( state.ry == GAMEPAD_JOYSTICK_MAX) {
                out = out | GAMEPAD_MASK_DOWN;
            }
            break;
    }

    return out;
}

static SOCDMode axisToSOCDMode(SOCDAxisMode mode, bool requiresCleaning) {
    switch (mode) {
        case SOCD_AXIS_MODE_LAST_WIN:    return SOCD_MODE_SECOND_INPUT_PRIORITY;
        case SOCD_AXIS_MODE_FIRST_WIN:   return SOCD_MODE_FIRST_INPUT_PRIORITY;
        case SOCD_AXIS_MODE_UP_PRIORITY: return SOCD_MODE_UP_PRIORITY;
        case SOCD_AXIS_MODE_OFF:         return requiresCleaning ? SOCD_MODE_NEUTRAL : SOCD_MODE_BYPASS;
        case SOCD_AXIS_MODE_NEUTRAL:
        default:                         return SOCD_MODE_NEUTRAL;
    }
}

void DualDirectionalInput::getSOCDModes(Gamepad * gamepad, SOCDMode& udMode, SOCDMode& lrMode) {
    const SOCDMode mode = gamepad->getActiveSOCDMode();
    if (!Gamepad::isAdvancedSOCDMode(mode)) {
        udMode = lrMode = mode;
        return;
    }

    // Same per-axis modes the gamepad's own cleaner uses (Gamepad::runConfiguredSOCDCleaner)
    const GamepadOptions& options = gamepad->getOptions();
    const AdvancedSOCDSlot& slot = options.advancedSOCDSlots[mode - SOCD_MODE_ADVANCED_1];
    const bool requiresCleaning = Gamepad::socdRequiresCleaning(options);
    udMode = axisToSOCDMode(slot.upDownMode, requiresCleaning);
    lrMode = axisToSOCDMode(slot.leftRightMode, requiresCleaning);
}
