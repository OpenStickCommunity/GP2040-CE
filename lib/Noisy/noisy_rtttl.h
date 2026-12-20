// noisy_rtttl.h
// SPDX-License-Identifier: MIT
//
// Minimal, dependency-free RTTTL ("Ring Tone Text Transfer Language")
// parser and optional square-wave PCM synthesizer. No heap allocation, no
// logging, no platform dependencies -- just <cstddef>/<cstdint>. C++11+.
//
// The parser turns an RTTTL string into a stream of (frequency, duration)
// notes, so it can drive anything: a PWM buzzer, a DAC, an I2S codec, etc.
// The synthesis helpers are optional and only needed when you want
// ready-made 16-bit mono PCM.
//
// RTTTL grammar (permissive; unknown control-names are ignored per spec):
//   <rtttl>   := <name> ":" [<control>] ":" <tone-commands>
//   <control> := ("o"|"d"|"b") ["="] <value> ["," ...]   ; octave/dur/bpm
//   <note>    := [<duration>] ("P" | "A".."G") ["#"|"s"] [<octave>] ["."]
// Defaults when a control-pair is omitted: duration=4, octave=6, bpm=63.
// Octaves 3-8 are supported (A4 = 440 Hz; each octave doubles).
//
// Typical buzzer use (no PCM, no allocation):
//   noisy::NoisyRTTTL parser(tune);
//   noisy::Note note;
//   while (parser.next(note)) {
//       buzzer_tone(note.frequency_hz);   // your platform; 0 == silence
//       sleep_ms(note.duration_ms);
//   }
//   buzzer_tone(0);

#pragma once

#include <cstddef>
#include <cstdint>

namespace noisy {

// A single parsed note. frequency_hz == 0 means a rest/pause.
struct Note {
    uint16_t frequency_hz;
    uint32_t duration_ms;
};

// Streaming RTTTL parser plus static parsing/synthesis helpers. All
// behaviour lives on this class; nothing is a free function.
//
// Construct an instance with a tune string and pull notes one at a time
// with next() -- the string is not copied, so it must outlive the object.
// The static methods are stateless conveniences built on the same engine.
class NoisyRTTTL {
public:
    explicit NoisyRTTTL(const char *rtttl) noexcept;

    // Writes the next note into `out` and returns true, or returns false
    // when the tune is exhausted (or the string was null/unparseable).
    bool next(Note &out) noexcept;

    // False if the string had no ':' at all (not valid RTTTL).
    bool valid() const noexcept { return p_ != nullptr; }

    // Parse up to max_notes into `out`, returning the count.
    static size_t parse(const char *rtttl, Note *out, size_t max_notes) noexcept;

    // True if `rtttl` yields at least one playable note; false for null,
    // empty, or unparseable input. Cheap -- stops after the first note.
    static bool is_playable(const char *rtttl) noexcept;

    // ---- Optional 16-bit square-wave PCM synthesis ---------------------

    // Samples needed to hold `duration_ms` at `sample_rate` (mono).
    static size_t samples_for_ms(uint32_t duration_ms, uint32_t sample_rate) noexcept {
        return (static_cast<size_t>(duration_ms) * sample_rate) / 1000u;
    }

    // Render one note as mono 16-bit PCM into `out` (sample_count samples).
    // A rest (frequency_hz == 0) is silence. Uses a plain integer phase
    // accumulator -- no trig, no lookup table -- with a short linear fade
    // in/out to suppress the click at a square wave's discontinuity.
    static void synthesize_square(int16_t *out, size_t sample_count,
                                  uint16_t frequency_hz, uint32_t sample_rate,
                                  int16_t amplitude = 10000,
                                  uint32_t fade_ms = 3) noexcept;

    // Total sample count for the whole tune at `sample_rate`, for sizing a
    // buffer before render().
    static size_t pcm_length(const char *rtttl, uint32_t sample_rate) noexcept;

    // Parse and synthesize the whole tune into `out` (mono 16-bit PCM),
    // writing at most max_samples and returning the number actually
    // written. Pair with pcm_length() to size the buffer exactly.
    static size_t render(const char *rtttl, uint32_t sample_rate,
                         int16_t *out, size_t max_samples,
                         int16_t amplitude = 10000, uint32_t fade_ms = 3) noexcept;

private:
    // Low-level scanning helpers, shared by the instance parser and the
    // static conveniences.
    static void skip_ws(const char **p) noexcept;
    static uint32_t parse_uint(const char **p) noexcept;
    static int note_letter_to_index(char c) noexcept;
    static uint16_t frequency(uint32_t octave, int note_index) noexcept;

    const char *p_;             // cursor into the tune; nullptr == invalid
    uint32_t default_duration_;
    uint32_t default_octave_;
    double whole_note_ms_;
};

} // namespace rtttl
