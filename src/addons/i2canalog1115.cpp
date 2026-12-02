#include "addons/i2canalog1115.h"
#include "ADS1115.h"
#include "GamepadState.h"
#include "addons/analog.h"
#include "config.pb.h"
#include "gamepad.h"
#include "helper.h"
#include "storagemanager.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <math.h>

// (2^16) / (((2^15) - 1) * 3.3V / 4.096V) // This is the only way to
// remap the output data since the ads1115 can only use its internal reference
// voltage
#ifndef ADS1115_3_3V_REMAP_FACTOR
#define ADS1115_3_3V_REMAP_FACTOR 2.482462122f
#endif

#define ADS1115_CHANNEL_FLAG_START 0b1000

bool I2CAnalog1115Input::available() {
  const AnalogADS1115Options &options =
      Storage::getInstance().getAddonOptions().analogADS1115Options;
  if (options.enabled) {
    ads = new ADS1115Device();
    PeripheralI2CScanResult result =
        PeripheralManager::getInstance().scanForI2CDevice(
            ads->getDeviceAddresses());
    if (result.address > -1) {
      ads->setAddress(result.address);
      ads->setI2C(PeripheralManager::getInstance().getI2C(result.block));
      return true;
    } else {
      delete ads;
    }
  }
  return false;
}

void I2CAnalog1115Input::setup() {
  const AnalogADS1115Options &options =
      Storage::getInstance().getAddonOptions().analogADS1115Options;

  channelHop = 0;

  uIntervalMS = 8;
  lastPoll = getMillis() - uIntervalMS;

  // Init our ADS1115 library
  ads->resetConfig();
  ads->setChannel(0);                                // Start on Channel 0
  ads->setConversionMode(ads1115Mode_t::CONTINUOUS); // Read analog continuously
  ads->setGain(ads1115Gain_t::ONE);                  // Set gain to 1
  ads->setDataRate(ANALOG1115_MAX_DATA_RATE);
  ads->start(); // start command (no effect when in continuous mode)
                //

  // Setup options
  instance.channel_enable = options.channel_enabled;
  instance.inner_deadzone_enable = options.channel_inner_deadzone_enabled;
  instance.outer_deadzone_enable = options.channel_outer_deadzone_enabled;

  instance.invert = options.invert_enabled;
  instance.autoCalibrate = options.autoCalibrate;
  // channels index pins[4], fall back to the default order if one is out of range
  instance.lxChannel = options.lxChannel < ADS1115_CHANNEL_COUNT ? options.lxChannel : ANALOG1115_LX_CHANNEL;
  instance.lyChannel = options.lyChannel < ADS1115_CHANNEL_COUNT ? options.lyChannel : ANALOG1115_LY_CHANNEL;
  instance.rxChannel = options.rxChannel < ADS1115_CHANNEL_COUNT ? options.rxChannel : ANALOG1115_RX_CHANNEL;
  instance.ryChannel = options.ryChannel < ADS1115_CHANNEL_COUNT ? options.ryChannel : ANALOG1115_RY_CHANNEL;

  instance.inner_deadzone[0] = options.channel0InnerDeadzone * (1 << 16) / 100;
  instance.outer_deadzone[0] = options.channel0OuterDeadzone * (1 << 16) / 100;
  instance.inner_deadzone[1] = options.channel1InnerDeadzone * (1 << 16) / 100;
  instance.outer_deadzone[1] = options.channel1OuterDeadzone * (1 << 16) / 100;
  instance.inner_deadzone[2] = options.channel2InnerDeadzone * (1 << 16) / 100;
  instance.outer_deadzone[2] = options.channel2OuterDeadzone * (1 << 16) / 100;
  instance.inner_deadzone[3] = options.channel3InnerDeadzone * (1 << 16) / 100;
  instance.outer_deadzone[3] = options.channel3OuterDeadzone * (1 << 16) / 100;

  instance.LStickDeadzoneEnable = options.left_stick_deadzone_enabled;
  instance.RStickDeadzoneEnable = options.right_stick_deadzone_enabled;
  instance.l_stick_deadzone = options.leftStickDeadzone * (1 << 16) / 100;
  instance.r_stick_deadzone = options.rightStickDeadzone * (1 << 16) / 100;

  // initialize default
  for (int i = 0; i < ADS1115_CHANNEL_COUNT; i++) {
    instance.pins[i] = GAMEPAD_JOYSTICK_MID;
  }
}

void I2CAnalog1115Input::process() {
  if (getMillis() - lastPoll > uIntervalMS) {
    // if (ads->getConfig() & 0x8000) { // This definitely would not work
    float result;
    uint16_t readValue;

    // TODO add ALERT/RDY Pin functionality
    readValue = ads->readConversionResult();
    result = (int16_t)readValue * ADS1115_3_3V_REMAP_FACTOR;
    // result = (result > 0xFFFF) ? 0xFFFF : result;
    result = (float)std::clamp((uint32_t)result, (uint32_t)GAMEPAD_JOYSTICK_MIN, (uint32_t)GAMEPAD_JOYSTICK_MAX);

    instance.pins[channelHop] = (uint16_t)result;

    channelHop = (channelHop + 1) % 4; // Loop 0-3
    // Skip disabled channels, centring each one we skip
    for (int skipped = 0; skipped < 3 &&
         !((ADS1115_CHANNEL_FLAG_START >> channelHop) & instance.channel_enable); skipped++) {
      instance.pins[channelHop] = (uint16_t)GAMEPAD_JOYSTICK_MID;
      channelHop = (channelHop + 1) % 4; // Loop 0-3
    }
    ads->setChannel(channelHop);
    lastPoll =
        getMillis(); // interval for read (we can't be too fast)
                                   // }
    // }
  }

  // Keep cached samples unchanged between ADC conversions.
  uint16_t pins[ADS1115_CHANNEL_COUNT];
  std::copy_n(instance.pins, ADS1115_CHANNEL_COUNT, pins);

  // apply option modifiers
  for (int i = 0; i < ADS1115_CHANNEL_COUNT; i++) {
    // Clamp value
    pins[i] =
        std::clamp(pins[i], (uint16_t)GAMEPAD_JOYSTICK_MIN,
                   (uint16_t)GAMEPAD_JOYSTICK_MAX);

    int32_t offsetPin = pins[i] - GAMEPAD_JOYSTICK_MID;

    // Apply By-Channel Deadzone
    if (instance.inner_deadzone_enable & (ADS1115_CHANNEL_FLAG_START >> i)) {
      if (abs(offsetPin) < instance.inner_deadzone[i]) {
        pins[i] = GAMEPAD_JOYSTICK_MID;
      }
    }
    if (instance.outer_deadzone_enable & (ADS1115_CHANNEL_FLAG_START >> i)) {
      if (offsetPin > instance.outer_deadzone[i]) {
        pins[i] = (uint16_t)(GAMEPAD_JOYSTICK_MAX);
      } else if (offsetPin < -instance.outer_deadzone[i]) {
        pins[i] = 0;
      }
    }

    // Apply Invert
    if (instance.invert & (ADS1115_CHANNEL_FLAG_START >> i)) {
      pins[i] = GAMEPAD_JOYSTICK_MAX - pins[i];
    }

    // TODO apply auto calibration
    if (instance.autoCalibrate & (ADS1115_CHANNEL_FLAG_START >> i)) {
    }
  }

  // Apply By-Stick Deadzoning (I have no idea how to do this intelligently to
  // be compatible with by-channel deadzones)
  if (instance.LStickDeadzoneEnable) {
    uint16_t magnitude = CalculateMagnitudeXY(
        pins[instance.lxChannel], pins[instance.lyChannel]);
    if (magnitude < instance.l_stick_deadzone) {
      pins[instance.lxChannel] = GAMEPAD_JOYSTICK_MID;
      pins[instance.lyChannel] = GAMEPAD_JOYSTICK_MID;
    }
  }
  if (instance.RStickDeadzoneEnable) {
    uint16_t magnitude = CalculateMagnitudeXY(
        pins[instance.rxChannel], pins[instance.ryChannel]);
    if (magnitude < instance.r_stick_deadzone) {
      pins[instance.rxChannel] = GAMEPAD_JOYSTICK_MID;
      pins[instance.ryChannel] = GAMEPAD_JOYSTICK_MID;
    }
  }

  Gamepad *gamepad = Storage::getInstance().GetGamepad();
  gamepad->state.lx = (uint16_t)(pins[instance.lxChannel]);
  gamepad->state.ly = (uint16_t)(pins[instance.lyChannel]);
  gamepad->state.rx = (uint16_t)(pins[instance.rxChannel]);
  gamepad->state.ry = (uint16_t)(pins[instance.ryChannel]);
}

int16_t I2CAnalog1115Input::CalculateMagnitudeXY(uint16_t &channelX,
                                                 uint16_t &channelY) {
  int16_t xOffset = channelX - GAMEPAD_JOYSTICK_MID;
  int16_t yOffset = channelY - GAMEPAD_JOYSTICK_MID;
  uint16_t magnitude =
      (uint16_t)sqrt((xOffset * xOffset) + (yOffset * yOffset));
  return magnitude;
}
