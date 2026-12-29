// The output report is adapted from SDL and altered, see src/hosts/LICENSE-SDL.txt

#include "hosts/DualsensePS5Host.h"

#include "drivermanager.h"
#include "storagemanager.h"

static constexpr uint16_t SONY_VENDOR_ID = 0x054C;
static constexpr uint16_t DUALSENSE_EDGE_PRODUCT_ID = 0x0DF2;
static constexpr uint8_t DUALSENSE_OUTPUT_REPORT_ID = 0x02;

void DualsensePS5Host::initialize(uint8_t dev_addr, uint8_t instance, uint16_t vendor_id, uint16_t product_id, uint8_t const* desc_report, uint16_t desc_len) {
    // Setup our vars
    _dev_addr = dev_addr;
    _instance = instance;
    _vendor_id = vendor_id;
    _product_id = product_id;

    _controller_host_state.buttons = 0;
    _controller_host_state.dpad = 0;
    _controller_host_state.lx = GAMEPAD_JOYSTICK_MID;
    _controller_host_state.ly = GAMEPAD_JOYSTICK_MID;
    _controller_host_state.rx = GAMEPAD_JOYSTICK_MID;
    _controller_host_state.ry = GAMEPAD_JOYSTICK_MID;

    memset(lastOutput, 0, sizeof(lastOutput));
}

void DualsensePS5Host::update() {
    // Licensed controllers have neither motors nor a light bar
    if (_vendor_id != SONY_VENDOR_ID) return;

    Gamepad * gamepad = Storage::getInstance().GetProcessedGamepad();
    gamepad->auxState.haptics.leftActuator.enabled = true;
    gamepad->auxState.haptics.rightActuator.enabled = true;

    uint8_t output[OUTPUT_STATE_SIZE] = { 0 };
    output[0] = 0x01 | 0x02;    // use the motors for rumble instead of audio
    output[1] = 0x04;           // set the light bar color
    output[2] = gamepad->auxState.haptics.rightActuator.active ? gamepad->auxState.haptics.rightActuator.intensity : 0;
    output[3] = gamepad->auxState.haptics.leftActuator.active ? gamepad->auxState.haptics.leftActuator.intensity : 0;
    output[38] = 0x04;          // the same rumble switch for newer firmware

    switch (DriverManager::getInstance().getInputMode()) {
        case INPUT_MODE_PS4:
        case INPUT_MODE_PS5:
            output[44] = gamepad->auxState.sensors.statusLight.color.red;
            output[45] = gamepad->auxState.sensors.statusLight.color.green;
            output[46] = gamepad->auxState.sensors.statusLight.color.blue;
            break;
        case INPUT_MODE_XINPUT:
        case INPUT_MODE_XBONE:
        case INPUT_MODE_XBOXORIGINAL:
            output[45] = UINT8_MAX/2;
            break;
        case INPUT_MODE_SWITCH:
        case INPUT_MODE_SWITCH_PRO:
        case INPUT_MODE_SWITCH2_PRO:
            output[44] = UINT8_MAX/2;
            break;
        default:
            break;
    }

    if (memcmp(output, lastOutput, sizeof(output)) != 0 &&
        tuh_hid_send_report(_dev_addr, _instance, DUALSENSE_OUTPUT_REPORT_ID, output, sizeof(output))) {
        memcpy(lastOutput, output, sizeof(output));
    }
}

void DualsensePS5Host::process(uint8_t const* report, uint16_t len) {
    if (len < offsetof(PS5Report, reserved_11) || report[0] != 1) return;

    PS5Report controller_report;
    memset(&controller_report, 0, sizeof(controller_report));
    memcpy(&controller_report, report, len < sizeof(controller_report) ? len : sizeof(controller_report));

    _controller_host_state.lx = map(controller_report.left_stick_x, 0,255,GAMEPAD_JOYSTICK_MIN,GAMEPAD_JOYSTICK_MAX);
    _controller_host_state.ly = map(controller_report.left_stick_y, 0,255,GAMEPAD_JOYSTICK_MIN,GAMEPAD_JOYSTICK_MAX);
    _controller_host_state.rx = map(controller_report.right_stick_x,0,255,GAMEPAD_JOYSTICK_MIN,GAMEPAD_JOYSTICK_MAX);
    _controller_host_state.ry = map(controller_report.right_stick_y,0,255,GAMEPAD_JOYSTICK_MIN,GAMEPAD_JOYSTICK_MAX);
    _controller_host_state.lt = controller_report.left_trigger;
    _controller_host_state.rt = controller_report.right_trigger;

    _controller_host_state.buttons = 0;
    if (controller_report.button_touchpad) _controller_host_state.buttons |= GAMEPAD_MASK_A2;
    if (controller_report.button_select) _controller_host_state.buttons |= GAMEPAD_MASK_S1;
    if (controller_report.button_r3) _controller_host_state.buttons |= GAMEPAD_MASK_R3;
    if (controller_report.button_l3) _controller_host_state.buttons |= GAMEPAD_MASK_L3;
    if (controller_report.button_home) _controller_host_state.buttons |= GAMEPAD_MASK_A1;
    if (controller_report.button_start) _controller_host_state.buttons |= GAMEPAD_MASK_S2;
    if (controller_report.button_r1) _controller_host_state.buttons |= GAMEPAD_MASK_R1;
    if (controller_report.button_l1) _controller_host_state.buttons |= GAMEPAD_MASK_L1;
    if (controller_report.button_north) _controller_host_state.buttons |= GAMEPAD_MASK_B4;
    if (controller_report.button_east) _controller_host_state.buttons |= GAMEPAD_MASK_B2;
    if (controller_report.button_south) _controller_host_state.buttons |= GAMEPAD_MASK_B1;
    if (controller_report.button_west) _controller_host_state.buttons |= GAMEPAD_MASK_B3;
    if (controller_report.button_r2) _controller_host_state.buttons |= GAMEPAD_MASK_R2;
    if (controller_report.button_l2) _controller_host_state.buttons |= GAMEPAD_MASK_L2;

    if (_vendor_id == SONY_VENDOR_ID && _product_id == DUALSENSE_EDGE_PRODUCT_ID) {
        if (report[10] & 0x80) _controller_host_state.buttons |= GAMEPAD_MASK_E1; // right paddle
        if (report[10] & 0x40) _controller_host_state.buttons |= GAMEPAD_MASK_E2; // left paddle
        if (report[10] & 0x20) _controller_host_state.buttons |= GAMEPAD_MASK_E3; // right function button
        if (report[10] & 0x10) _controller_host_state.buttons |= GAMEPAD_MASK_E4; // left function button
    }

    _controller_host_state.dpad = 0;
    if (controller_report.dpad == PS5_HAT_UP) _controller_host_state.dpad |= GAMEPAD_MASK_UP;
    if (controller_report.dpad == PS5_HAT_UPRIGHT) _controller_host_state.dpad |= GAMEPAD_MASK_UP | GAMEPAD_MASK_RIGHT;
    if (controller_report.dpad == PS5_HAT_RIGHT) _controller_host_state.dpad |= GAMEPAD_MASK_RIGHT;
    if (controller_report.dpad == PS5_HAT_DOWNRIGHT) _controller_host_state.dpad |= GAMEPAD_MASK_RIGHT | GAMEPAD_MASK_DOWN;
    if (controller_report.dpad == PS5_HAT_DOWN) _controller_host_state.dpad |= GAMEPAD_MASK_DOWN;
    if (controller_report.dpad == PS5_HAT_DOWNLEFT) _controller_host_state.dpad |= GAMEPAD_MASK_DOWN | GAMEPAD_MASK_LEFT;
    if (controller_report.dpad == PS5_HAT_LEFT) _controller_host_state.dpad |= GAMEPAD_MASK_LEFT;
    if (controller_report.dpad == PS5_HAT_UPLEFT) _controller_host_state.dpad |= GAMEPAD_MASK_LEFT | GAMEPAD_MASK_UP;
}

void DualsensePS5Host::gamepad(Gamepad * gamepad) {
    // Override the Gamepad
    gamepad->hasAnalogTriggers   = true;
    gamepad->hasLeftAnalogStick  = true;
    gamepad->hasRightAnalogStick = true;
    gamepad->state.dpad     |= _controller_host_state.dpad;
    gamepad->state.dpadOriginal |= _controller_host_state.dpad;
    gamepad->state.buttons  |= _controller_host_state.buttons;
    gamepad->state.lx       = _controller_host_state.lx;
    gamepad->state.ly       = _controller_host_state.ly;
    gamepad->state.rx       = _controller_host_state.rx;
    gamepad->state.ry       = _controller_host_state.ry;
    gamepad->state.rt       = _controller_host_state.rt;
    gamepad->state.lt       = _controller_host_state.lt;
}

uint32_t DualsensePS5Host::map(uint32_t x, uint32_t in_min, uint32_t in_max, uint32_t out_min, uint32_t out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
