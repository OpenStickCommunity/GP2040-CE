#ifndef _DualDirectional_H
#define _DualDirectional_H

#include "gpaddon.h"

#include "GamepadEnums.h"

#ifndef DUAL_DIRECTIONAL_ENABLED
#define DUAL_DIRECTIONAL_ENABLED 0
#endif

#ifndef DUAL_DIRECTIONAL_STICK_MODE
#define DUAL_DIRECTIONAL_STICK_MODE DPAD_MODE_DIGITAL
#endif

// Dual Directional Module Name
#define DualDirectionalName "DualDirectional"

class DualDirectionalInput : public GPAddon {
public:
    virtual bool available();
    virtual void setup();       // Dual Directional Setup
    virtual void process();     // Dual Directional Process
    virtual void postprocess(bool sent) {}
    virtual void reinit();
    virtual void preprocess();  // Dual Directional Pre-Process (Cheat)
    virtual std::string name() { return DualDirectionalName; }
private:
    uint8_t gpadToBinary(DpadMode, GamepadState);
    uint8_t updateDpadDDI(uint8_t dpad, DpadDirection direction);
    uint8_t filterToFourWayModeDDI(uint8_t dpad);
    void SOCDDualClean(SOCDMode udMode, SOCDMode lrMode);
    uint8_t SOCDCombine(SOCDMode udMode, SOCDMode lrMode, uint8_t);
    uint8_t SOCDGamepadClean(uint8_t, bool udLastWin, bool lrLastWin);
    void OverrideGamepad(Gamepad *, DpadMode, uint8_t);
    // Per-axis SOCD modes, so Advanced SOCD slots work here too
    void getSOCDModes(Gamepad *, SOCDMode& udMode, SOCDMode& lrMode);
    uint8_t dualState;          // Dual Directional State
    DpadDirection lastGPUD; // Gamepad Last Up-Down
    DpadDirection lastGPLR; // Gamepad Last Left-Right
    DpadDirection lastDualUD; // Dual Last Up-Down
    DpadDirection lastDualLR; // Gamepad Last Left-Right
    GamepadButtonMapping *mapDpadUp;
    GamepadButtonMapping *mapDpadDown;
    GamepadButtonMapping *mapDpadLeft;
    GamepadButtonMapping *mapDpadRight;
};

#endif  // _DualDirectional_H
