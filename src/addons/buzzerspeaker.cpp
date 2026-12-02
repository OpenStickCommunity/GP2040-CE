#include "hardware/clocks.h"
#include "hardware/pwm.h"
#include "addons/buzzerspeaker.h"
#include "songs.h"
#include "drivermanager.h"
#include "storagemanager.h"
#include "usbdriver.h"
#include "math.h"
#include "helper.h"
#include "config.pb.h"

bool BuzzerSpeakerAddon::available() {
    const BuzzerOptions& options = Storage::getInstance().getAddonOptions().buzzerOptions;
	return options.enabled && isValidPin(options.pin);
}

void BuzzerSpeakerAddon::setup() {
	const BuzzerOptions& options = Storage::getInstance().getAddonOptions().buzzerOptions;
	buzzerPin = options.pin;
    songPattern = options.songPattern;
	gpio_set_function(buzzerPin, GPIO_FUNC_PWM);
	buzzerPinSlice = pwm_gpio_to_slice_num (buzzerPin);
	buzzerPinChannel = pwm_gpio_to_channel (buzzerPin);

    // enable pin is optional so not required to toggle addon
    if (isValidPin(options.enablePin)) {
        isSpeakerOn = true;
        buzzerEnablePin = options.enablePin;
        gpio_init(buzzerEnablePin);
        gpio_set_dir(buzzerEnablePin, GPIO_OUT);
        gpio_put(buzzerEnablePin, isSpeakerOn);
    }

	buzzerVolume = options.volume;
	introPlayed = false;
}

void BuzzerSpeakerAddon::process() {
	if (!introPlayed) {
		playIntro();
	}

	processRtttl();
	processBuzzer();
}

void BuzzerSpeakerAddon::playIntro() {
	if (getMillis() < 1000) {
		return;
	}

	bool isConfigMode = DriverManager::getInstance().isConfigMode();

    stdio_init_all();
    printf("%d - %d\n", isConfigMode, get_usb_mounted());

	if (isConfigMode) {
		play(&configModeSong);
	} else {
		if (noisy::NoisyRTTTL::is_playable(songPattern.c_str())) {
			playRtttl(songPattern.c_str());
		} else {
			play(&introSong);
		}
	}
	introPlayed = true;
}

void BuzzerSpeakerAddon::processBuzzer() {
	if (currentSong == NULL) {
		return;
	}

	uint32_t currentTimeSong = getMillis() - startedSongMils;
	uint32_t totalTimeSong = currentSong->song.size() * currentSong->toneDuration;
	uint16_t currentTonePosition = floor((currentTimeSong * currentSong->song.size()) / totalTimeSong);

	if (currentTonePosition >= currentSong->song.size()) {
		stop();
		return;
	}

	Tone currentTone = currentSong->song[currentTonePosition];

	if (currentTone == PAUSE) {
		pwm_set_enabled (buzzerPinSlice, false);
		return;
	}

	pwmSetFreqDuty(buzzerPinSlice, buzzerPinChannel, currentTone, 0.03 * ((float) buzzerVolume));
	pwm_set_enabled (buzzerPinSlice, true);
}

void BuzzerSpeakerAddon::play(Song *song) {
	startedSongMils = getMillis();
	currentSong = song;
}

void BuzzerSpeakerAddon::stop() {
	pwm_set_enabled (buzzerPinSlice, false);
	currentSong = NULL;
}

uint32_t BuzzerSpeakerAddon::pwmSetFreqDuty(uint slice, uint channel, uint32_t frequency, float duty) {
	uint32_t clock = clock_get_hz(clk_sys);
	uint32_t divider16 = clock / frequency / 4096 +
							(clock % (frequency * 4096) != 0);
	if (divider16 / 16 == 0)
	divider16 = 16;
	uint32_t wrap = clock * 16 / divider16 / frequency - 1;
	pwm_set_clkdiv_int_frac(slice, divider16/16,
										divider16 & 0xF);
	pwm_set_wrap(slice, wrap);
	pwm_set_chan_level(slice, channel, wrap * duty / 100);
	return wrap;
}

void BuzzerSpeakerAddon::playRtttl(const char *tune) {
    if (!noisy::NoisyRTTTL::is_playable(tune)) {
        return;                 // unplayable: leave whatever's current alone
    }
    currentSong = NULL;         // park the Song path so only one drives the PWM
    rtttlString = tune;         // copy into our own storage...
    rtttlParser = noisy::NoisyRTTTL(rtttlString.c_str());  // ...parser points into it
    noteEndMils = 0;            // fire the first note on the next process()
    rtttlActive = true;
}

void BuzzerSpeakerAddon::processRtttl() {
    if (!rtttlActive) {
        return;
    }
    uint32_t now = getMillis();

    // Articulation gap: silence the tail of the current note so repeated
    // notes don't run together. The Tab5/PCM build got this free from the
    // per-note fade; the buzzer needs it explicit.
    if (toneActive && now >= toneOffMils) {
        pwm_set_enabled(buzzerPinSlice, false);
        toneActive = false;
    }

    if (now < noteEndMils) {
        return;                         // current slot not done
    }

    noisy::Note note;
    if (!rtttlParser.next(note)) {      // tune finished
        pwm_set_enabled(buzzerPinSlice, false);
        toneActive = false;
        rtttlActive = false;
        return;
    }

    // ~10 ms gap, but never more than a quarter of a very short note.
    const uint32_t gap = (note.duration_ms > 40) ? 10 : (note.duration_ms / 4);

    if (note.frequency_hz == 0) {       // rest: whole slot already silent
        pwm_set_enabled(buzzerPinSlice, false);
        toneActive = false;
    } else {
        pwmSetFreqDuty(buzzerPinSlice, buzzerPinChannel,
                       note.frequency_hz, 0.03f * (float) buzzerVolume);
        pwm_set_enabled(buzzerPinSlice, true);
        toneActive = true;
        toneOffMils = now + (note.duration_ms - gap);
    }
    noteEndMils = now + note.duration_ms;   // tempo unchanged
}
