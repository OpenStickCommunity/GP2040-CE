# noisy_rtttl

A minimal, dependency-free RTTTL ("Ring Tone Text Transfer Language") parser
and optional square-wave PCM synthesizer in portable C++ (C++11 or newer).

- No heap allocation, no logging, no platform dependencies — only
  `<cstddef>` / `<cstdint>` (plus `<cctype>` / `<cstring>` in the `.cpp`).
- The parser yields `(frequency, duration)` notes, so it can drive anything:
  a PWM buzzer, a DAC, an I2S codec, etc.
- The PCM synthesis helpers are optional — only needed if you want ready-made
  16-bit mono samples.

MIT licensed. See `LICENSE`.

## Files

| File | Purpose |
|------|---------|
| `noisy_rtttl.h`   | Public API — the `noisy::NoisyRTTTL` class and `noisy::Note`. |
| `noisy_rtttl.cpp` | Implementation. |
| `CMakeLists.txt`  | Standalone static-library build (optional). |
| `LICENSE`         | MIT license. |

## Adding it to a project

Just compile `noisy_rtttl.cpp` into your target and put its directory on the
include path. There's nothing else to link.

With the bundled CMake:

```cmake
add_subdirectory(Noisy)
target_link_libraries(your_target PRIVATE Noisy)
```

Projects with their own build system (e.g. the Pico SDK) can skip the CMake
file entirely and add the single `.cpp` to an existing target.

## The API at a glance

There are two layers. You only need the first unless you want audio samples.

1. **Streaming parser** — a `NoisyRTTTL` instance that hands you one `Note`
   at a time. This is all a buzzer needs.
2. **Static PCM helpers** — turn a tune into 16-bit mono square-wave samples,
   for a DAC / codec / I2S path.

The one data type:

```cpp
struct Note {
    uint16_t frequency_hz;  // 0 == rest/pause
    uint32_t duration_ms;
};
```

## Layer 1 — streaming parser (instance)

```cpp
explicit NoisyRTTTL(const char *rtttl) noexcept;  // does not copy the string
bool next(Note &out) noexcept;                    // false when exhausted/invalid
bool valid() const noexcept;                      // false if no ':' at all
```

The constructor parses only the header (name + `d`/`o`/`b` control section)
and leaves a cursor at the first note. Each `next()` call parses one more note
and advances. Nothing is allocated, and the whole tune is never held in memory
at once. **The string you pass must outlive the object** — it is borrowed, not
copied.

The canonical buzzer loop:

```cpp
noisy::NoisyRTTTL parser(tune);
noisy::Note note;
while (parser.next(note)) {
    buzzer_tone(note.frequency_hz);   // your platform's tone call; 0 == silence
    sleep_ms(note.duration_ms);
}
buzzer_tone(0);                        // stop
```

`valid()` is optional — a string with no colon makes `next()` return false
immediately, so the loop above is already safe against garbage input.

## Layer 1 — static conveniences

```cpp
static size_t parse(const char *rtttl, Note *out, size_t max_notes) noexcept;
static bool   is_playable(const char *rtttl) noexcept;
```

`parse()` fills a caller-supplied array and returns how many notes it wrote
(never more than `max_notes`). Use it when you'd rather have the whole tune up
front in a fixed buffer than stream it:

```cpp
noisy::Note notes[64];
size_t n = noisy::NoisyRTTTL::parse(tune, notes, 64);
```

`is_playable()` returns true if the tune yields at least one real note. It
stops after the first, so it's cheap. This is the "can I actually play this, or
should I fall back?" check — deliberately separate from playback so a full
output buffer or a bad path can't be confused with an unparseable tune:

```cpp
const char *chosen = noisy::NoisyRTTTL::is_playable(node_tune) ? node_tune
                                                              : failover_tune;
noisy::NoisyRTTTL parser(chosen);
// ... play as above
```

## Layer 2 — PCM synthesis (static)

```cpp
static size_t samples_for_ms(uint32_t duration_ms, uint32_t sample_rate) noexcept;
static void   synthesize_square(int16_t *out, size_t sample_count,
                                uint16_t frequency_hz, uint32_t sample_rate,
                                int16_t amplitude = 10000, uint32_t fade_ms = 3) noexcept;
static size_t pcm_length(const char *rtttl, uint32_t sample_rate) noexcept;
static size_t render(const char *rtttl, uint32_t sample_rate,
                     int16_t *out, size_t max_samples,
                     int16_t amplitude = 10000, uint32_t fade_ms = 3) noexcept;
```

`synthesize_square()` writes one note's worth of samples — a square wave via an
integer phase accumulator (no trig, no table), with a short linear fade in/out
to suppress the click at each note boundary. `amplitude` defaults to 10000
(well under int16's 32767, leaving headroom for a downstream volume control);
`fade_ms` defaults to 3. A rest writes silence.

`pcm_length()` and `render()` are the two-pass whole-tune path: ask how large
the buffer must be, allocate it however your platform prefers, then fill it.
The library produces samples; you own the buffer and the output:

```cpp
uint32_t rate  = 32000;
size_t   total = noisy::NoisyRTTTL::pcm_length(tune, rate);

int16_t *pcm = /* your allocator */;              // total * sizeof(int16_t) bytes
size_t   got = noisy::NoisyRTTTL::render(tune, rate, pcm, total);

play_pcm(pcm, got, rate, /*channels=*/1, /*bits=*/16);  // your output path
// free pcm when playback is done
```

`render()` clamps to `max_samples`, so passing the `pcm_length()` value gives
an exact fit; a smaller buffer truncates safely.

## RTTTL format

```
<rtttl>   := <name> ":" [<control>] ":" <tone-commands>
<control> := ("o" | "d" | "b") ["="] <value> ["," ...]   ; octave / duration / bpm
<note>    := [<duration>] ("P" | "A".."G") ["#" | "s"] [<octave>] ["."]
```

Example (the Nokia tune):

```
24:d=4,o=5,b=180:8e6,8d6,f#,g#,8c#6,8b,d,e,8b,8a,c#,e,2a
```

### Defaults and timing

When the control section omits them: **duration 4, octave 6, bpm 63**. The
whole-note length is `240000 / bpm` ms; each note's length is that divided by
its duration divisor, times 1.5 if dotted.

### Parsing behavior

The parser is deliberately permissive:

- The `=` in control pairs is optional; whitespace is tolerated anywhere.
- Unknown control names are ignored (per spec).
- A single unrecognized note token is skipped rather than aborting the tune.
- Sharps accept either `#` or `s` / `S`.
- The octave digit may appear before or after the dot.
- Octaves are clamped to 3–8; `B#` wraps to `C` within the same octave.

Supported range is octaves 3–8, with A4 = 440 Hz (each octave doubles).

## Choosing a sample rate (PCM path only)

The sample rate affects pitch accuracy, not just Nyquist. Because
`half_period_samples` is an integer division, high octaves quantize onto a
sparse set of achievable frequencies. At 16 kHz, for example, C#7 lands roughly
20% sharp; at 32 kHz the same note's error drops to a few percent. If you use
the PCM path with high-octave content, prefer **32 kHz or higher**. The buzzer
path is unaffected, since the frequency goes straight to your tone generator.
