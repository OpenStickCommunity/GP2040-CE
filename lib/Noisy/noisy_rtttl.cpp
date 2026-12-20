// noisy_rtttl.cpp
// SPDX-License-Identifier: MIT
//
// See noisy_rtttl.h for the grammar, defaults, and usage.

#include "noisy_rtttl.h"

#include <cctype>
#include <cstring>

namespace noisy {

void NoisyRTTTL::skip_ws(const char **p) noexcept {
    while (**p == ' ' || **p == '\t' || **p == '\r' || **p == '\n') {
        (*p)++;
    }
}

// Parses consecutive decimal digits at *p, advancing past them. Returns 0
// (and leaves *p unmoved) if no digit is present.
uint32_t NoisyRTTTL::parse_uint(const char **p) noexcept {
    uint32_t value = 0;
    while (**p >= '0' && **p <= '9') {
        value = (value * 10) + static_cast<uint32_t>(**p - '0');
        (*p)++;
    }
    return value;
}

// Maps a note letter (A-G, case-insensitive) to its 0-11 column index
// (0 = C). Returns -1 for an unrecognized letter.
int NoisyRTTTL::note_letter_to_index(char c) noexcept {
    switch (tolower(static_cast<unsigned char>(c))) {
        case 'c': return 0;
        case 'd': return 2;
        case 'e': return 4;
        case 'f': return 5;
        case 'g': return 7;
        case 'a': return 9;
        case 'b': return 11;
        default:  return -1;
    }
}

// Equal-tempered frequencies, octaves 3-8, 12 notes each
// (C, C#, D, D#, E, F, F#, G, G#, A, A#, B). A4 = 440 Hz; each octave
// doubles the one below it. `octave` must be 3-8 and `note_index` 0-11.
uint16_t NoisyRTTTL::frequency(uint32_t octave, int note_index) noexcept {
    static constexpr uint16_t table[6][12] = {
        {131, 139, 147, 156, 165, 175, 185, 196, 208, 220, 233, 247},               // octave 3
        {262, 277, 294, 311, 330, 349, 370, 392, 415, 440, 466, 494},               // octave 4
        {523, 554, 587, 622, 659, 698, 740, 784, 831, 880, 932, 988},               // octave 5
        {1047, 1109, 1175, 1245, 1319, 1397, 1480, 1568, 1661, 1760, 1865, 1976},   // octave 6
        {2093, 2217, 2349, 2489, 2637, 2794, 2960, 3136, 3322, 3520, 3729, 3951},   // octave 7
        {4186, 4435, 4699, 4978, 5274, 5588, 5920, 6272, 6645, 7040, 7459, 7902},   // octave 8
    };
    return table[octave - 3][note_index];
}

NoisyRTTTL::NoisyRTTTL(const char *rtttl) noexcept
    : p_(nullptr), default_duration_(4), default_octave_(6), whole_note_ms_(0.0) {
    if (rtttl == nullptr) {
        return;
    }

    // The first ':' ends the tune's name, which playback never needs.
    const char *first_colon = strchr(rtttl, ':');
    if (first_colon == nullptr) {
        return; // not a valid RTTTL string
    }
    const char *p = first_colon + 1;

    uint32_t bpm = 63;

    // Control section -- absent when this is already the second ':' (an
    // empty control section, "Name::notes", is valid).
    skip_ws(&p);
    while (*p != ':' && *p != '\0') {
        char control_name = static_cast<char>(tolower(static_cast<unsigned char>(*p)));
        p++;
        skip_ws(&p);
        if (*p == '=') {
            p++;
            skip_ws(&p);
        }
        uint32_t value = parse_uint(&p);
        if (control_name == 'd' && value > 0) {
            default_duration_ = value;
        } else if (control_name == 'o' && value > 0) {
            default_octave_ = value;
        } else if (control_name == 'b' && value > 0) {
            bpm = value;
        }
        // Unknown control-names are ignored, per the spec.
        skip_ws(&p);
        if (*p == ',') {
            p++;
            skip_ws(&p);
        }
    }
    if (*p == ':') {
        p++;
    }

    whole_note_ms_ = 60000.0 * 4.0 / static_cast<double>(bpm);
    p_ = p;
}

bool NoisyRTTTL::next(Note &out) noexcept {
    if (p_ == nullptr) {
        return false;
    }
    const char *p = p_;

    for (;;) {
        skip_ws(&p);
        if (*p == '\0') {
            p_ = p;
            return false;
        }

        uint32_t duration_divisor = parse_uint(&p);
        if (duration_divisor == 0) {
            duration_divisor = default_duration_;
        }

        skip_ws(&p);
        int note_index = note_letter_to_index(*p);
        bool is_rest = (tolower(static_cast<unsigned char>(*p)) == 'p');
        if (note_index == -1 && !is_rest) {
            // Not a recognized note letter: skip to the next comma and try
            // again rather than aborting the whole tune over one bad token.
            while (*p != ',' && *p != '\0') {
                p++;
            }
            if (*p == ',') {
                p++;
            }
            continue;
        }
        p++;

        // Sharp modifier -- '#' or 's'/'S' (a common alternate notation).
        if (!is_rest && (*p == '#' || tolower(static_cast<unsigned char>(*p)) == 's')) {
            note_index++;
            if (note_index >= 12) {
                note_index = 0; // B# wraps to C
            }
            p++;
        }

        // Octave digit -- optional, accepted either before or after the
        // optional dot, since content in the wild isn't consistent.
        bool dotted = false;
        uint32_t octave = default_octave_;
        if (*p == '.') {
            dotted = true;
            p++;
        }
        if (*p >= '0' && *p <= '9') {
            octave = parse_uint(&p);
        }
        if (*p == '.') {
            dotted = true;
            p++;
        }

        if (octave < 3) {
            octave = 3;
        } else if (octave > 8) {
            octave = 8;
        }

        double note_ms = whole_note_ms_ / static_cast<double>(duration_divisor);
        if (dotted) {
            note_ms *= 1.5;
        }

        out.frequency_hz = is_rest ? 0 : frequency(octave, note_index);
        out.duration_ms = static_cast<uint32_t>(note_ms);

        skip_ws(&p);
        if (*p == ',') {
            p++;
        }

        p_ = p;
        return true;
    }
}

size_t NoisyRTTTL::parse(const char *rtttl, Note *out, size_t max_notes) noexcept {
    NoisyRTTTL parser(rtttl);
    size_t count = 0;
    while (count < max_notes && parser.next(out[count])) {
        count++;
    }
    return count;
}

bool NoisyRTTTL::is_playable(const char *rtttl) noexcept {
    NoisyRTTTL parser(rtttl);
    Note note;
    return parser.next(note);
}

void NoisyRTTTL::synthesize_square(int16_t *out, size_t sample_count,
                                   uint16_t frequency_hz, uint32_t sample_rate,
                                   int16_t amplitude, uint32_t fade_ms) noexcept {
    if (frequency_hz == 0 || sample_count == 0) {
        memset(out, 0, sample_count * sizeof(int16_t));
        return;
    }

    // Integer phase accumulator. The integer division quantizes the
    // achievable frequencies -- the error grows in the top octaves and
    // shrinks with a higher sample_rate -- which is fine for a buzzer-style
    // alert tone. A lookup table or float phase would remove it at a cost
    // this approach deliberately avoids.
    uint32_t half_period_samples = sample_rate / (static_cast<uint32_t>(frequency_hz) * 2u);
    if (half_period_samples == 0) {
        half_period_samples = 1;
    }

    size_t fade_samples = static_cast<size_t>(
        (static_cast<uint64_t>(sample_rate) * fade_ms) / 1000u);
    if (fade_samples * 2 > sample_count) {
        fade_samples = sample_count / 2;
    }

    uint32_t half_period_counter = half_period_samples;
    bool high = true;
    for (size_t i = 0; i < sample_count; i++) {
        int16_t value = high ? amplitude : static_cast<int16_t>(-amplitude);

        if (fade_samples > 0) {
            if (i < fade_samples) {
                value = static_cast<int16_t>(
                    (static_cast<int32_t>(value) * static_cast<int32_t>(i)) /
                    static_cast<int32_t>(fade_samples));
            } else if (i >= sample_count - fade_samples) {
                int32_t from_end = static_cast<int32_t>(sample_count - i);
                value = static_cast<int16_t>(
                    (static_cast<int32_t>(value) * from_end) /
                    static_cast<int32_t>(fade_samples));
            }
        }

        out[i] = value;

        if (--half_period_counter == 0) {
            half_period_counter = half_period_samples;
            high = !high;
        }
    }
}

size_t NoisyRTTTL::pcm_length(const char *rtttl, uint32_t sample_rate) noexcept {
    NoisyRTTTL parser(rtttl);
    Note note;
    size_t total = 0;
    while (parser.next(note)) {
        total += samples_for_ms(note.duration_ms, sample_rate);
    }
    return total;
}

size_t NoisyRTTTL::render(const char *rtttl, uint32_t sample_rate,
                          int16_t *out, size_t max_samples,
                          int16_t amplitude, uint32_t fade_ms) noexcept {
    NoisyRTTTL parser(rtttl);
    Note note;
    size_t offset = 0;
    while (parser.next(note)) {
        if (offset >= max_samples) {
            break;
        }
        size_t sample_count = samples_for_ms(note.duration_ms, sample_rate);
        if (offset + sample_count > max_samples) {
            sample_count = max_samples - offset;
        }
        if (sample_count == 0) {
            continue;
        }
        synthesize_square(out + offset, sample_count, note.frequency_hz,
                          sample_rate, amplitude, fade_ms);
        offset += sample_count;
    }
    return offset;
}

} // namespace rtttl
