/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "hosts/HIDReportLayout.h"

namespace {

constexpr uint16_t PAGE_DESKTOP = 0x01;
constexpr uint16_t PAGE_SIMULATION = 0x02;
constexpr uint16_t PAGE_BUTTON = 0x09;
constexpr uint16_t PAGE_CONSUMER = 0x0C;
constexpr uint16_t PAGE_VENDOR_FIRST = 0xFF00;

constexpr uint16_t USAGE_JOYSTICK = 0x04;
constexpr uint16_t USAGE_GAMEPAD = 0x05;
constexpr uint16_t USAGE_MULTI_AXIS = 0x08;
constexpr uint16_t USAGE_HAT = 0x39;

// Item prefixes with the two size bits removed
enum : uint8_t {
    ITEM_INPUT = 0x80, ITEM_COLLECTION = 0xA0, ITEM_END_COLLECTION = 0xC0,
    ITEM_USAGE_PAGE = 0x04, ITEM_LOGICAL_MIN = 0x14, ITEM_LOGICAL_MAX = 0x24,
    ITEM_REPORT_SIZE = 0x74, ITEM_REPORT_ID = 0x84, ITEM_REPORT_COUNT = 0x94,
    ITEM_PUSH = 0xA4, ITEM_POP = 0xB4,
    ITEM_USAGE = 0x08, ITEM_USAGE_MIN = 0x18, ITEM_USAGE_MAX = 0x28,
    ITEM_LONG = 0xFC,
};

struct Item {
    uint8_t tag;
    uint8_t size;
    uint32_t data;

    int32_t asSigned() const {
        switch ( size ) {
            case 1: return static_cast<int8_t>(data);
            case 2: return static_cast<int16_t>(data);
            default: return static_cast<int32_t>(data);
        }
    }
};

bool nextItem(const uint8_t * descriptor, uint16_t length, uint16_t & pos, Item & item) {
    while ( pos < length ) {
        const uint8_t prefix = descriptor[pos++];
        if ( (prefix & 0xFC) == ITEM_LONG ) {
            if ( pos >= length ) return false;
            pos += 2 + descriptor[pos];
            continue;
        }
        item.tag = prefix & 0xFC;
        item.size = (prefix & 3) == 3 ? 4 : (prefix & 3);
        item.data = 0;
        if ( item.size > length - pos ) return false;
        for (uint8_t i = 0; i < item.size; i++) {
            item.data |= static_cast<uint32_t>(descriptor[pos++]) << (8 * i);
        }
        return true;
    }
    return false;
}

struct Globals {
    uint16_t usagePage = 0;
    int32_t logicalMin = 0;
    int32_t logicalMax = 0;
    uint32_t logicalMaxUnsigned = 0;
    uint32_t reportSize = 0;
    uint32_t reportCount = 0;
    uint8_t reportId = 0;
};

// A usage together with its page, as (page << 16) | usage
constexpr uint32_t fullUsage(const Item & item, uint16_t page) {
    return item.size == 4 ? item.data : (static_cast<uint32_t>(page) << 16) | item.data;
}

constexpr bool isGamepadUsage(uint32_t usage) {
    return usage == ((PAGE_DESKTOP << 16) | USAGE_JOYSTICK) ||
        usage == ((PAGE_DESKTOP << 16) | USAGE_GAMEPAD) ||
        usage == ((PAGE_DESKTOP << 16) | USAGE_MULTI_AXIS);
}

bool isAxis(uint16_t page, uint16_t usage) {
    if ( page == PAGE_DESKTOP ) {
        return usage >= HIDReportLayout::AXIS_X && usage <= HIDReportLayout::AXIS_WHEEL;
    }
    return page == PAGE_SIMULATION &&
        (usage == HIDReportLayout::AXIS_RUDDER || usage == HIDReportLayout::AXIS_THROTTLE ||
         usage == HIDReportLayout::AXIS_ACCELERATOR || usage == HIDReportLayout::AXIS_BRAKE);
}

bool isButton(uint16_t page, uint16_t usage) {
    if ( page == PAGE_BUTTON || page == PAGE_CONSUMER ) return usage != 0;
    return page == PAGE_DESKTOP &&
        (usage == 0x3D || usage == 0x3E ||          // Start, Select
         usage == 0x85 ||                           // System Main Menu
         (usage >= 0x90 && usage <= 0x93));         // D-pad directions
}

uint32_t readBits(const uint8_t * data, uint32_t bitOffset, uint8_t bitSize) {
    uint64_t value = 0;
    const uint32_t first = bitOffset / 8;
    const uint32_t last = (bitOffset + bitSize - 1) / 8;
    for (uint32_t i = first; i <= last; i++) {
        value |= static_cast<uint64_t>(data[i]) << (8 * (i - first));
    }
    value >>= bitOffset % 8;
    return bitSize >= 32 ? static_cast<uint32_t>(value) : static_cast<uint32_t>(value & ((1ULL << bitSize) - 1));
}

} // namespace

HIDDescriptorInfo HIDReportLayout::inspect(const uint8_t * descriptor, uint16_t length) {
    HIDDescriptorInfo info;
    if ( descriptor == nullptr ) return info;

    uint16_t pos = 0;
    uint16_t usagePage = 0;
    uint32_t usage = 0;
    uint8_t depth = 0;
    uint8_t reportId = 0;
    bool inGamepad = false;
    Item item;
    while ( nextItem(descriptor, length, pos, item) ) {
        switch ( item.tag ) {
            case ITEM_USAGE_PAGE: usagePage = item.data; break;
            case ITEM_USAGE: usage = fullUsage(item, usagePage); break;
            case ITEM_REPORT_ID: reportId = item.data; break;
            case ITEM_COLLECTION:
                if ( depth++ == 0 ) {
                    inGamepad = isGamepadUsage(usage);
                    if ( (usage >> 16) >= PAGE_VENDOR_FIRST ) info.isVendorDefined = true;
                }
                if ( inGamepad ) info.isGamepad = true;
                break;
            case ITEM_END_COLLECTION:
                if ( depth > 0 && --depth == 0 ) inGamepad = false;
                break;
            case ITEM_INPUT:
                if ( inGamepad && reportId == 1 ) info.gamepadHasReport1 = true;
                break;
            default: break;
        }
    }
    return info;
}

bool HIDReportLayout::parse(const uint8_t * descriptor, uint16_t length) {
    constexpr uint8_t MAX_USAGES = 32;
    constexpr uint8_t MAX_REPORTS = 16;
    constexpr uint8_t STACK_DEPTH = 4;

    _buttonValues = 0;
    _buttonCount = _axisCount = _hatCount = 0;
    _usesReportIds = false;
    if ( descriptor == nullptr ) return false;

    Globals globals;
    Globals stack[STACK_DEPTH];
    uint8_t stackSize = 0;

    uint32_t usages[MAX_USAGES];
    uint8_t usageCount = 0;
    uint32_t usageMin = 0, usageMax = 0;
    bool hasUsageRange = false;

    // Input reports with different IDs are laid out independently
    struct { uint8_t id; uint32_t bits; } offsets[MAX_REPORTS] = {};
    uint8_t offsetCount = 1;        // [0] is "no report ID"
    uint8_t currentOffset = 0;

    uint8_t depth = 0;
    bool inGamepad = false;
    bool gamepadDone = false;

    uint16_t pos = 0;
    Item item;
    while ( nextItem(descriptor, length, pos, item) ) {
        switch ( item.tag ) {
            case ITEM_USAGE_PAGE: globals.usagePage = item.data; break;
            case ITEM_LOGICAL_MIN: globals.logicalMin = item.asSigned(); break;
            case ITEM_LOGICAL_MAX:
                globals.logicalMax = item.asSigned();
                globals.logicalMaxUnsigned = item.data;
                break;
            case ITEM_REPORT_SIZE: globals.reportSize = item.data; break;
            case ITEM_REPORT_COUNT: globals.reportCount = item.data; break;
            case ITEM_REPORT_ID: globals.reportId = item.data; _usesReportIds = true; break;
            case ITEM_PUSH: if ( stackSize < STACK_DEPTH ) stack[stackSize++] = globals; break;
            case ITEM_POP: if ( stackSize > 0 ) globals = stack[--stackSize]; break;

            case ITEM_USAGE:
                if ( usageCount < MAX_USAGES ) usages[usageCount++] = fullUsage(item, globals.usagePage);
                break;
            case ITEM_USAGE_MIN: usageMin = fullUsage(item, globals.usagePage); hasUsageRange = true; break;
            case ITEM_USAGE_MAX: usageMax = fullUsage(item, globals.usagePage); hasUsageRange = true; break;

            case ITEM_COLLECTION:
                if ( depth++ == 0 ) inGamepad = !gamepadDone && usageCount > 0 && isGamepadUsage(usages[usageCount - 1]);
                break;
            case ITEM_END_COLLECTION:
                if ( depth > 0 && --depth == 0 ) {
                    // Some devices open with an empty gamepad collection, keep looking after those
                    if ( inGamepad && (_buttonCount + _axisCount + _hatCount) > 0 ) gamepadDone = true;
                    inGamepad = false;
                }
                break;

            case ITEM_INPUT: {
                currentOffset = 0;
                while ( currentOffset < offsetCount && offsets[currentOffset].id != globals.reportId ) currentOffset++;
                if ( currentOffset == offsetCount ) {
                    if ( offsetCount == MAX_REPORTS ) break;
                    offsets[offsetCount++] = { globals.reportId, 0 };
                }
                uint32_t & bits = offsets[currentOffset].bits;

                const bool constant = item.data & 0x01;
                const bool variable = item.data & 0x02;
                int32_t maximum = globals.logicalMax;
                // An unsigned maximum such as 0xFF stored in one byte reads as -1
                if ( maximum < globals.logicalMin ) maximum = static_cast<int32_t>(globals.logicalMaxUnsigned);

                if ( inGamepad && !constant && variable && globals.reportSize >= 1 && globals.reportSize <= 32 ) {
                    for (uint32_t i = 0; i < globals.reportCount && i < 256; i++) {
                        uint32_t usage = 0;
                        if ( hasUsageRange ) {
                            usage = usageMin + i;
                            if ( usage > usageMax ) break;
                        } else if ( usageCount > 0 ) {
                            usage = usages[i < usageCount ? i : usageCount - 1];
                            // Extra copies of a control carry no new information
                            if ( i >= usageCount ) break;
                        } else {
                            break;
                        }
                        addControl(usage >> 16, usage & 0xFFFF, globals.reportId,
                            bits + i * globals.reportSize, globals.reportSize, globals.logicalMin, maximum);
                    }
                }
                bits += globals.reportSize * globals.reportCount;
                break;
            }
            default: break;
        }

        // Main items (type 0) end the scope of the local items
        if ( (item.tag & 0x0C) == 0 ) {
            usageCount = 0;
            hasUsageRange = false;
            usageMin = usageMax = 0;
        }
    }

    return (_buttonCount + _axisCount + _hatCount) > 0;
}

void HIDReportLayout::addControl(uint16_t usagePage, uint16_t usage, uint8_t reportId, uint32_t bitOffset, uint8_t bitSize, int32_t minimum, int32_t maximum) {
    // Full-speed reports are at most 64 bytes
    if ( bitOffset + bitSize > 64 * 8 ) return;

    const uint16_t offset = static_cast<uint16_t>(bitOffset);
    if ( isButton(usagePage, usage) ) {
        if ( _buttonCount == MAX_BUTTONS ) return;
        uint8_t slot = _buttonCount++;
        while ( slot > 0 && _buttons[slot - 1].usage > usage ) {
            _buttons[slot] = _buttons[slot - 1];
            slot--;
        }
        _buttons[slot] = { usage, offset, reportId, bitSize };
    } else if ( isAxis(usagePage, usage) ) {
        if ( _axisCount == MAX_AXES || maximum <= minimum ) return;
        uint8_t slot = _axisCount++;
        while ( slot > 0 && _axes[slot - 1].usage > usage ) {
            _axes[slot] = _axes[slot - 1];
            slot--;
        }
        _axes[slot] = { usage, offset, reportId, bitSize, minimum, maximum, 0x7FFF };
    } else if ( usagePage == PAGE_DESKTOP && usage == USAGE_HAT ) {
        if ( _hatCount == MAX_HATS || maximum <= minimum ) return;
        _hats[_hatCount++] = { usage, offset, reportId, bitSize, minimum, maximum, 0 };
    }
}

bool HIDReportLayout::read(const uint8_t * report, uint16_t length) {
    static constexpr uint8_t HAT_DIRECTIONS[8] = {
        HAT_UP, HAT_UP | HAT_RIGHT, HAT_RIGHT, HAT_RIGHT | HAT_DOWN,
        HAT_DOWN, HAT_DOWN | HAT_LEFT, HAT_LEFT, HAT_LEFT | HAT_UP,
    };

    uint8_t reportId = 0;
    if ( _usesReportIds ) {
        if ( length == 0 ) return false;
        reportId = *report++;
        length--;
    }
    const uint32_t availableBits = length * 8;
    bool found = false;

    for (uint8_t i = 0; i < _buttonCount; i++) {
        const Button & button = _buttons[i];
        if ( button.reportId != reportId || button.bitOffset + button.bitSize > availableBits ) continue;
        const uint64_t mask = 1ULL << i;
        if ( readBits(report, button.bitOffset, button.bitSize) != 0 ) {
            _buttonValues |= mask;
        } else {
            _buttonValues &= ~mask;
        }
        found = true;
    }

    for (uint8_t i = 0; i < _axisCount + _hatCount; i++) {
        const bool isHat = i >= _axisCount;
        Field & field = isHat ? _hats[i - _axisCount] : _axes[i];
        if ( field.reportId != reportId || field.bitOffset + field.bitSize > availableBits ) continue;

        const uint32_t raw = readBits(report, field.bitOffset, field.bitSize);
        int64_t value = raw;
        if ( field.minimum < 0 && field.bitSize < 32 && (raw >> (field.bitSize - 1)) ) {
            value -= 1LL << field.bitSize;
        } else if ( field.minimum < 0 && field.bitSize == 32 ) {
            value = static_cast<int32_t>(raw);
        }
        found = true;

        if ( isHat ) {
            // Any value outside the range means "released"
            const int64_t position = value - field.minimum;
            const int32_t positions = field.maximum - field.minimum + 1;
            if ( position < 0 || position >= positions || position >= 8 ) {
                field.value = 0;
            } else {
                field.value = HAT_DIRECTIONS[positions == 4 ? position * 2 : position];
            }
        } else {
            if ( value < field.minimum ) value = field.minimum;
            if ( value > field.maximum ) value = field.maximum;
            field.value = static_cast<uint16_t>((value - field.minimum) * 0xFFFF /
                (static_cast<int64_t>(field.maximum) - field.minimum));
        }
    }
    return found;
}

int8_t HIDReportLayout::findAxis(uint16_t usage) const {
    for (uint8_t i = 0; i < _axisCount; i++) {
        if ( _axes[i].usage == usage ) return i;
    }
    return -1;
}
