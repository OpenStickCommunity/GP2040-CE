#ifndef CONFIG_UTILS_H
#define CONFIG_UTILS_H

#include "config.pb.h"
#include "types.h"
#include <string>

namespace ConfigUtils {
    void load(Config& config);
    bool save(Config& config);
    
    void initUnsetPropertiesWithDefaults(Config& config);

    // The JSON of the whole config is close to the size of the free memory of an RP2040, so measure it first
    size_t measureJSON(const Config& config);
    std::string toJSON(const Config& config, size_t reservedSize);
    bool fromJSON(Config& config, const char* data, size_t dataLen);
    bool fromLegacyStorage(Config& config);

    bool isPinInverted(const GpioMappings& mappings, uint32_t pin);
    void setPinInverted(GpioMappings& mappings, uint32_t pin, bool inverted);
    void clearInvertedPins(GpioMappings& mappings);

    Mask_t getAddonPinMask(const Config& config);
}

#endif
