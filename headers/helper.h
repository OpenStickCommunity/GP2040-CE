#ifndef _HELPER_H_
#define _HELPER_H_

#include "pico/time.h"
#include <string>

#include "BoardConfig.h"
#include <stdint.h>
#include "animationstation.h"
#include "playerleds.h"
#include "types.h"
#include "hardware/adc.h"

// GP2040-CE Board Config (64 character limit)
#ifndef GP2040_BOARDCONFIG
#define GP2040_BOARDCONFIG "Unknown"
#endif

#define PLED_REPORT_SIZE 32

#ifndef PLED1_PIN
#define PLED1_PIN -1
#endif
#ifndef PLED2_PIN
#define PLED2_PIN -1
#endif
#ifndef PLED3_PIN
#define PLED3_PIN -1
#endif
#ifndef PLED4_PIN
#define PLED4_PIN -1
#endif
#ifndef PLED_TYPE
#define PLED_TYPE PLED_TYPE_NONE
#endif
#ifndef PLED_COLOR
#define PLED_COLOR 1 // ColorWhite index from Animation.h
#endif

// Used by Hall-Effect and Analog
#define ADC_PIN_OFFSET ADC_BASE_PIN
#define ADC_MAX ((1 << 12) - 1) // 4095

// Maximum number of hall-effect triggers and MUX chips supported
#define MAX_HETRIGGER_COUNT 32
#define MAX_HETRIGGER_MUX_COUNT 4 // Multiplexers, one per muxADCPin0-3

static inline bool isValidPin(int32_t pin) {
    int32_t numBank0GPIOS = NUM_BANK0_GPIOS;
    return pin >= 0 && pin < numBank0GPIOS; }

static inline bool isAdcPin(Pin_t pin) {
    return pin >= static_cast<Pin_t>(ADC_PIN_OFFSET) && pin < static_cast<Pin_t>(ADC_PIN_OFFSET + NUM_ADC_CHANNELS - 1);
}

static inline uint16_t readCalibrationSample(Pin_t pin) {
    if (!isAdcPin(pin)) {
        return 0;
    }

    adc_gpio_init(pin);
    adc_select_input(pin - ADC_PIN_OFFSET);
    uint32_t sum = 0;
    
    for (int i = 0; i < 16; i++) {
        sum += adc_read();
    }

    return (sum + 8) / 16;
}

static inline Pin_t getMuxADCPin(const HETriggerOptions & options, uint32_t mux) {
    switch (mux) {
        case 0:
            return options.muxADCPin0;
        case 1:
            return options.muxADCPin1;
        case 2:
            return options.muxADCPin2;
        case 3:
            return options.muxADCPin3;
        default:
            break;
    }
    return -1;
}

static inline bool isValidMuxChannels(int32_t muxChannels) {
    return muxChannels == 1 || muxChannels == 4 || muxChannels == 8 || muxChannels == 16;
}

static inline int getMuxCount(int32_t muxChannels) {
    if (!isValidMuxChannels(muxChannels))
        return 0;
    int count = MAX_HETRIGGER_COUNT / muxChannels;
    return count > MAX_HETRIGGER_MUX_COUNT ? MAX_HETRIGGER_MUX_COUNT : count;
}

static inline bool isTriggerScanned(const HETriggerOptions & options, uint32_t index) {
    uint32_t mux = index / options.muxChannels;
    return mux < (uint32_t)getMuxCount(options.muxChannels) && isAdcPin(getMuxADCPin(options, mux));
}

#endif
