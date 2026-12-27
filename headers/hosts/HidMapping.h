/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

// Button/axis mapping for HID gamepads.
//
// Mappings are written in the SDL game controller format, for example:
//
//     "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,dpup:h0.1,leftx:a0,lefttrigger:a3"
//
// The text is parsed by the compiler, so a typo fails the build and only the
// packed bindings (3 bytes each) end up in flash.

#ifndef _HIDMAPPING_H_
#define _HIDMAPPING_H_

#include <cstddef>
#include <cstdint>

enum class HidOutput : uint8_t {
    DpadUp, DpadDown, DpadLeft, DpadRight,
    B1, B2, B3, B4, L1, R1, L2, R2, S1, S2, L3, R3, A1, A2, A3, A4,
    E1, E2, E3, E4,
    LeftX, LeftY, RightX, RightY,
};

enum class HidInput : uint8_t { Button = 0, Axis = 1, Hat = 2 };

struct HidBinding {
    static constexpr uint8_t INPUT_MASK  = 0x03;    // HidInput
    static constexpr uint8_t INPUT_POS   = 0x04;    // "+a0": upper half of the axis only
    static constexpr uint8_t INPUT_NEG   = 0x08;    // "-a0": lower half of the axis only
    static constexpr uint8_t INPUT_INV   = 0x10;    // "a0~": inverted axis
    static constexpr uint8_t OUTPUT_POS  = 0x20;    // "+leftx": push the stick right/down only
    static constexpr uint8_t OUTPUT_NEG  = 0x40;    // "-leftx": push the stick left/up only

    HidOutput output = HidOutput::DpadUp;
    uint8_t flags = 0;
    uint8_t index = 0;          // button or axis number; for hats (hat << 4) | direction mask

    constexpr HidInput input() const { return static_cast<HidInput>(flags & INPUT_MASK); }
    constexpr bool operator==(const HidBinding & o) const {
        return output == o.output && flags == o.flags && index == o.index;
    }
};

static_assert(sizeof(HidBinding) == 3);

// Reaching one of these while the compiler reads a mapping stops the build.
// The name in the error message says what is wrong with the text.
void MAPPING_ERROR_unknown_output_name();
void MAPPING_ERROR_expected_colon();
void MAPPING_ERROR_expected_button_axis_or_hat();
void MAPPING_ERROR_expected_number();
void MAPPING_ERROR_too_many_bindings();

struct HidMapping {
    static constexpr size_t MAX_BINDINGS = 32;

    HidBinding bindings[MAX_BINDINGS] {};
    uint8_t count = 0;

    constexpr HidMapping() {}

    constexpr HidMapping(const char * text) {
        size_t pos = 0;
        while ( text[pos] != '\0' ) {
            if ( text[pos] == ',' || text[pos] == ' ' ) {
                pos++;
                continue;
            }

            HidBinding binding;
            if ( text[pos] == '+' ) {
                binding.flags |= HidBinding::OUTPUT_POS;
                pos++;
            } else if ( text[pos] == '-' ) {
                binding.flags |= HidBinding::OUTPUT_NEG;
                pos++;
            }

            const size_t nameStart = pos;
            while ( text[pos] != ':' ) {
                if ( text[pos] == '\0' || text[pos] == ',' ) MAPPING_ERROR_expected_colon();
                pos++;
            }
            binding.output = parseOutput(&text[nameStart], pos - nameStart);
            pos++;

            if ( text[pos] == '+' ) {
                binding.flags |= HidBinding::INPUT_POS;
                pos++;
            } else if ( text[pos] == '-' ) {
                binding.flags |= HidBinding::INPUT_NEG;
                pos++;
            }

            const char kind = text[pos++];
            const unsigned number = parseNumber(text, pos);
            if ( kind == 'b' ) {
                binding.flags |= static_cast<uint8_t>(HidInput::Button);
                binding.index = static_cast<uint8_t>(number);
            } else if ( kind == 'a' ) {
                binding.flags |= static_cast<uint8_t>(HidInput::Axis);
                binding.index = static_cast<uint8_t>(number);
                if ( text[pos] == '~' ) {
                    binding.flags |= HidBinding::INPUT_INV;
                    pos++;
                }
            } else if ( kind == 'h' && text[pos] == '.' ) {
                pos++;
                binding.flags |= static_cast<uint8_t>(HidInput::Hat);
                binding.index = static_cast<uint8_t>((number << 4) | (parseNumber(text, pos) & 0x0F));
            } else {
                MAPPING_ERROR_expected_button_axis_or_hat();
            }

            if ( count >= MAX_BINDINGS ) MAPPING_ERROR_too_many_bindings();
            bindings[count++] = binding;
        }
    }

    constexpr bool operator==(const HidMapping & o) const {
        if ( count != o.count ) return false;
        for (size_t i = 0; i < count; i++) {
            if ( !(bindings[i] == o.bindings[i]) ) return false;
        }
        return true;
    }

private:
    struct OutputName {
        const char * name;
        HidOutput output;
    };

    // a/b/x/y are positions, not labels: a = bottom, b = right, x = left, y = top
    static constexpr OutputName OUTPUT_NAMES[] = {
        { "a", HidOutput::B1 },             { "b", HidOutput::B2 },
        { "x", HidOutput::B3 },             { "y", HidOutput::B4 },
        { "leftshoulder", HidOutput::L1 },  { "rightshoulder", HidOutput::R1 },
        { "lefttrigger", HidOutput::L2 },   { "righttrigger", HidOutput::R2 },
        { "back", HidOutput::S1 },          { "start", HidOutput::S2 },
        { "leftstick", HidOutput::L3 },     { "rightstick", HidOutput::R3 },
        { "guide", HidOutput::A1 },         { "misc1", HidOutput::A2 },
        { "touchpad", HidOutput::A2 },      { "misc2", HidOutput::A3 },
        { "misc3", HidOutput::A4 },
        { "paddle1", HidOutput::E1 },       { "paddle2", HidOutput::E2 },
        { "paddle3", HidOutput::E3 },       { "paddle4", HidOutput::E4 },
        { "dpup", HidOutput::DpadUp },      { "dpdown", HidOutput::DpadDown },
        { "dpleft", HidOutput::DpadLeft },  { "dpright", HidOutput::DpadRight },
        { "leftx", HidOutput::LeftX },      { "lefty", HidOutput::LeftY },
        { "rightx", HidOutput::RightX },    { "righty", HidOutput::RightY },
    };

    static constexpr HidOutput parseOutput(const char * text, size_t length) {
        for (const OutputName & entry : OUTPUT_NAMES) {
            size_t i = 0;
            while ( i < length && entry.name[i] != '\0' && entry.name[i] == text[i] ) i++;
            if ( i == length && entry.name[i] == '\0' ) return entry.output;
        }
        MAPPING_ERROR_unknown_output_name();
        return HidOutput::B1;
    }

    static constexpr unsigned parseNumber(const char * text, size_t & pos) {
        if ( text[pos] < '0' || text[pos] > '9' ) MAPPING_ERROR_expected_number();
        unsigned value = 0;
        while ( text[pos] >= '0' && text[pos] <= '9' ) {
            value = value * 10 + (text[pos] - '0');
            pos++;
        }
        return value;
    }
};

#endif // _HIDMAPPING_H_
