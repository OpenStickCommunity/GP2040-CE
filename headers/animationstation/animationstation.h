#ifndef _ANIMATION_STATION_H_
#define _ANIMATION_STATION_H_

#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <string>
#include "hardware/clocks.h"

#include "NeoPico.h"
#include "animation.h"

#include "config.pb.h"

#define MAX_ANIMATION_PROFILES 4
#define MAX_ANIMATION_PROFILES_INCLUDING_TEST (MAX_ANIMATION_PROFILES+1)
#define MAX_NON_BUTTON_LIGHT_COLOR_INDEXES _u(32)          //Total of color indexs in animation.h + Max custom colours (then increased to be a multiple of 4)

#define CYCLE_STEPS 10

typedef enum
{
  AnimationStation_TestModeDisableTestMode = 0,
  AnimationStation_TestModeOff,
	AnimationStation_TestModeButtons,
	AnimationStation_TestModeLayout,
	AnimationStation_TestModeProfilePreview
} AnimationStationTestMode;

class AnimationStation
{
public:
	AnimationStation(AnimationStation const&) = delete;
	void operator=(AnimationStation const&)  = delete;
	static AnimationStation& getInstance() // Thread-safe storage ensures cross-thread talk
	{
		static AnimationStation instance;
		return instance;
	}

  void Animate();
  void HandleEvent(GamepadHotkey action);
  void Clear();
  void ApplyBrightness(uint32_t *frameValue);

  //Change profiles
  void ChangeProfile(int changeSize);
  uint16_t AdjustIndex(int changeSize);

  //What buttons (physical gpio pins) are pressed this frame
  void HandlePressedPins(const std::vector<int32_t>& pressedPins);

  //What buttons (logical ones) are pressed this frame
  void HandlePressedButtons(uint32_t pressedButtons);

  int8_t GetMode();
  void SetMode(int8_t mode);
  // Profile chosen by the user; test modes switch profiles without changing it
  int8_t GetSavedMode() { return savedProfileIndex; }
  void SetSavedMode(int32_t mode);
  bool IsTestModeActive() { return TestMode != AnimationStationTestMode::AnimationStation_TestModeDisableTestMode; }
  void SetLights(Lights InRGBLights);

  //Brightness settings
  void SetMaxBrightness(uint8_t max);
  float GetNormalisedBrightness();
  uint8_t GetBrightnessStepValue();
  uint8_t GetMaxBrightness() { return brightnessMax; }
  void SetBrightnessStepValue(uint8_t brightness);
  void ApplyBrightnessStepValue();
  void DecreaseBrightnessByStep();
  void IncreaseBrightnessByStep();
  void DimBrightnessTo0();

  // The running animations re-read their profile's speeds
  void CycleParameterChange() {
    if (baseAnimation != nullptr)
      baseAnimation->CycleParameterChange();
    if (caseAnimation != nullptr)
      caseAnimation->CycleParameterChange();
    if (buttonAnimation != nullptr)
      buttonAnimation->CycleParameterChange();
  }

  // A change to the animation options made outside HandleEvent() is saved
  // as a hotkey's is
  void OptionsChanged() { bChangeDetected = true; }

  // An animation picked outside HandleEvent() wakes the animations from the
  // idle timeout, as a button press does. Call before SetMode(), which
  // then builds them awake.
  void WakeFromIdle() {
    timeLastButtonPressed = get_absolute_time();
    bIsInIdleTimeout = false;
  }

  void CheckForOptionsUpdate();
 
  //Testing/webconfig
  void SetTestMode(AnimationStationTestMode TestType, const AnimationProfile* TestProfile, uint8_t overrideBrightness, uint8_t overrideMaxBrightness);
  void SetTestPinState(int PinOrNonButtonIndex, bool IsNonButtonLight, LightInputSource InputSource = LightInputSource::LightInputSource_GPIO);
  void SetTestCustomColor(uint32_t CustomColorIndex, RGB Color);
  LightCluster* GetTestLights();
  void SetTestLights(uint32_t LightCount, LEDFormat Format);
  void ClearTestMode();
  void CopyTestProfile(const AnimationProfile* Profile);
  void SetTestModeLayout();
  void SetTestModeButton();

  uint8_t getBrightnessSteps() { return brightnessSteps; }
  bool IsInIdleTimeout() { return bIsInIdleTimeout; }
  uint8_t getTestMode() { return TestMode; }
  bool getTestModeLightIsNonButton() { return TestModeLightIsNonButton; }
  int getTestModePinOrNonButtonIndex() { return TestModePinOrNonButtonIndex; }
  bool IsTestLightsActive() { return bTestLightsActive; }
  uint32_t GetTestLightCount() { return testLightCount; }
  LEDFormat GetTestFormat() { return testFormat; }

  bool getRestartLeds() { return bRestartLeds; }
  void setRestartLeds(bool restartLeds) { bRestartLeds = restartLeds; }

  void AssignLedPreset(const unsigned char* data, int32_t dataSize);
  uint8_t getBrightnessStepSize() { return (brightnessMax / brightnessSteps); }
  Animation* GetNonPressedEffectForEffectType(AnimationNonPressedEffects EffectType, EButtonCaseEffectType InButtonCaseEffectType);

  //webconfig test mode
  void UpdateTestMode();
  void UpdateTimeout();

  void InitSettings();

  void SetFormat(LEDFormat newFormat) { format = newFormat; }


  RGB GetColorForIndex(uint32_t ColorIndex);
  RGB StaticGetNonPressedColorForLight(Lights* AllLights, uint32_t LightIndex);

  //nullptr if out of range. Bounded by capacity, not .size, because the test profile is never sized.
  static uint8_t* ButtonColorSlot(AnimationProfile& Profile, LightInputSource InputSource, uint32_t InputIndex, bool Pressed);

private:
	AnimationStation();

  bool IncreaseProfile();
  bool DecreaseProfile();
  bool SelectProfile(int8_t profileIndex);

  uint8_t brightnessMax; //0-255
  uint8_t brightnessStepValue; //0-10
  float normalisedBrightness; //0-1

  //Light data
  Lights RGBLights;

  //options/save
  absolute_time_t timeAnimationSaveSet;
  bool bAnimConfigSaveNeeded = false;

  //idletimeout
  absolute_time_t timeLastButtonPressed;
  bool bIsInIdleTimeout = false;

  //Running non-pressed animation
  Animation* baseAnimation;

  //Running case animation
  Animation* caseAnimation;

  //Running pressed animation
  Animation* buttonAnimation;

  //Buttons pressed (physical gpio pins) last frame, used when changing button theme so starts initialised
  std::vector<int32_t> lastPressed;

  //Color of all lights this frame
  RGB frame[FRAME_MAX];

  uint8_t brightnessSteps; 

  //Testing/webconfig
  AnimationStationTestMode TestMode;
  int8_t savedProfileIndex;
  bool bTestModeChangeRequested;
  int TestModePinOrNonButtonIndex;
  bool TestModeLightIsNonButton;
  LightInputSource TestModeInputSource;

  //Unsaved lights and color format for the preview
  bool bTestLightsActive = false;
  LightCluster* testLights = nullptr;
  uint32_t testLightCount = 0;
  LEDFormat testFormat = LED_FORMAT_GRB;

	//Webconfig/testing
	bool bRestartLeds;

  bool bChangeDetected;

  LEDFormat format;

  GamepadHotkey lastAction;
};

#endif
