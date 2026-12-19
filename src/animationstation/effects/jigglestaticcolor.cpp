#include "jigglestaticcolor.h"
#include "staticcolor.h"
#include "storagemanager.h"

#define JIGGLE_CYCLE_MAX         50
#define JIGGLE_CYCLE_MIN         6

#define JIGGLE_SPEED_MIN         0.5f
#define JIGGLE_SPEED_MAX         1.5f

JiggleStaticColor::JiggleStaticColor(Lights& InRGBLights, EButtonCaseEffectType InButtonCaseEffectType) : StaticColor(InRGBLights, InButtonCaseEffectType)
{
  RandomizeJitter();
  CycleParameterChange();
}

JiggleStaticColor::JiggleStaticColor(Lights& InRGBLights, std::vector<int32_t> &InPressedPins) : StaticColor(InRGBLights, InPressedPins)
{
  RandomizeJitter();
  CycleParameterChange();
}

static float RandomJiggleSpeed()
{
  return JIGGLE_SPEED_MIN + ((float)(rand() % 101) / 100.0f) * (JIGGLE_SPEED_MAX - JIGGLE_SPEED_MIN);
}

void JiggleStaticColor::RandomizeJitter()
{
  for(int index = 0; index < FRAME_MAX; ++index)
  {
    JitterVal[index] = (float)(rand() % 101);
    JitterReverse[index] = (rand() % 2) == 0;
    JitterSpeed[index] = RandomJiggleSpeed();
  }
}

RGB JiggleStaticColor::AdjustColor(int ledIndex, RGB InColor, LightType lightType)
{
  //Generate a colour thats it 50% of the in color
  RGB outColor{};
  outColor.r = (int)(((float)InColor.r) * 0.50f);
  outColor.g = (int)(((float)InColor.g) * 0.50f);
  outColor.b = (int)(((float)InColor.b) * 0.50f);

  return AdvanceColor(ledIndex, outColor, InColor);
}

RGB JiggleStaticColor::AdvanceColor(int ledIndex, RGB InColor, RGB DestColor)
{
  int SafeLightIndex = ledIndex % FRAME_MAX;

  //Advance Jitter values
  if(!JitterReverse[SafeLightIndex])
  {
    JitterVal[SafeLightIndex] += ((((float)(rand() % 100)) * cycleTime * JitterSpeed[SafeLightIndex]) / 100.0f);
    if(JitterVal[SafeLightIndex] > 100)
    {
      JitterVal[SafeLightIndex] = 100;
      JitterReverse[SafeLightIndex] = true;
      JitterSpeed[SafeLightIndex] = RandomJiggleSpeed();
    }
  }
  else
  {
    JitterVal[SafeLightIndex] -= ((((float)(rand() % 100)) * cycleTime * JitterSpeed[SafeLightIndex]) / 100.0f);
    if(JitterVal[SafeLightIndex] < 0)
    {
      JitterVal[SafeLightIndex] = 0;
      JitterReverse[SafeLightIndex] = false;
      JitterSpeed[SafeLightIndex] = RandomJiggleSpeed();
    }
  }

  RGB outColor{};
  float colDiff = (int)DestColor.r - (int)InColor.r;
  int newR = InColor.r + (colDiff * (JitterVal[SafeLightIndex] / 100.0f));
  if(newR > 255)
    newR = 255;
  outColor.r = newR;

  colDiff = (int)DestColor.g - (int)InColor.g;
  int newG = InColor.g + (colDiff * (JitterVal[SafeLightIndex] / 100.0f));
  if(newG > 255)
    newG = 255;
  outColor.g = newG;

  colDiff = (int)DestColor.b - (int)InColor.b;
  int newB = InColor.b + (colDiff * (JitterVal[SafeLightIndex] / 100.0f));
  if(newB > 255)
    newB = 255;
  outColor.b = newB;

  return outColor;
}

void JiggleStaticColor::CycleParameterChange()
{
    AnimationOptions & options = Storage::getInstance().getAnimationOptions();

    int16_t cycleStep;
    if(isButtonAnimation)
      cycleStep = options.profiles[options.baseProfileIndex].basePressedCycleTime;
    else if(ButtonCaseEffectType == EButtonCaseEffectType::BUTTONCASELIGHTTYPE_CASE_ONLY)
      cycleStep = options.profiles[options.baseProfileIndex].baseCaseCycleTime;
    else
      cycleStep = options.profiles[options.baseProfileIndex].baseCycleTime;

    cycleTime = JIGGLE_CYCLE_MIN + (((JIGGLE_CYCLE_MAX - JIGGLE_CYCLE_MIN) / CYCLE_STEPS) * cycleStep);
}
