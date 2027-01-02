/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef _HOSTLIGHTING_H_
#define _HOSTLIGHTING_H_

#include <stdint.h>

#include "tusb.h"
#include "enums.pb.h"
#include "config.pb.h"
#include "gpusbfunction.h"
#include "BoardConfig.h"
#include "version.h"
#include "pixel.h"
#include "animationstation.h"
#include "inputmodes.h"

// Host Lighting Protocol (HLP) 1.0, a vendor HID interface through which a
// host drives the board's RGB LEDs and reactive LEDs and reads its layout and
// state. Exposed beside the input interface in XInput, Keyboard, Generic and
// SInput modes when HostLightingOptions enables it, as a USB function
// (GPUSBFunction). See docs/host-lighting.md.

// Default for HostLightingOptions.enabled; overridable per board config.
// While disabled, every mode presents its stock USB descriptors.
#ifndef HOST_LIGHTING_ENABLED
#define HOST_LIGHTING_ENABLED 0
#endif

// Default XInput lighting mode, 1 for AUTO and 0 for OFF (Always On is chosen
// in the web configurator). In XInput the interface needs the composite
// identity (own VID:PID, MS OS descriptors), which omits the console-only
// interfaces and is therefore PC-only.
#ifndef HOST_LIGHTING_XINPUT
#define HOST_LIGHTING_XINPUT 1
#endif

// Default for HostLightingOptions.allowKeyboardMappingChanges. While off,
// HELLO omits SET_KEYBOARD_MAPPING and the board answers it as unsupported.
#ifndef HOST_LIGHTING_ALLOW_KEYBOARD_MAPPING_CHANGES
#define HOST_LIGHTING_ALLOW_KEYBOARD_MAPPING_CHANGES 0
#endif

class HostLighting : public GPUSBFunction {
public:
	HostLighting(HostLighting const&) = delete;
	void operator=(HostLighting const&) = delete;
	static HostLighting& getInstance() // Thread-safe storage ensures cross-thread talk
	{
		static HostLighting instance;
		return instance;
	}

	// Core 0, from GP2040::setup() after the add-ons load and before USB
	// starts. Counts the add-on inputs.
	// expanderInputs is true when the PCF8575 add-on is loaded, so page 10
	// lists its input pins.
	void setup(bool expanderInputs);

	// ON in the modes that always carry the lighting interface. In XInput it
	// follows the XInput lighting setting. OFF while HostLightingOptions is
	// off.
	USBFunctionSetting setting(InputMode mode) override;

	// LED add-on (core 1). Publishes the light layout and the render rate.
	// The layout must not change while the lighting interface exists.
	void registerLights(const Lights& layout, uint16_t rateHz);

	// LED add-on (core 1), each render tick before the frame is shown.
	// Applies host animation, speed and brightness requests, then the
	// lighting report's values and a live host frame.
	void render(AnimationStation& station, uint32_t* frame, int format);

	// Reactive LED add-on (core 1), from its setup, before core 0 starts USB.
	// Publishes the first count LEDs of ReactiveLEDOptions, of which page 14
	// lists those with a pin.
	void registerReactiveLEDs(uint16_t count);

	// Reactive LED add-on (core 1), each pass. For each of the first count
	// LEDs of ReactiveLEDOptions that a host sets, writes its level and makes
	// setByHost true. A live host frame's staged levels come before the
	// lighting report's.
	void reactiveLevels(uint8_t* levels, bool* setByHost, uint16_t count);

	// The lights for the lighting report (core 0), after registerLights(). A
	// light's name is its control's button, numbered when several controls
	// share the button, else its kind (Turbo, Case n, Player n) or Light n, as
	// for a control's later lights.
	uint16_t getLightCount() { return lightCount(); }
	void getLightName(uint16_t light, char* name, size_t size);

	// The reactive LEDs for the lighting report (core 0), in page 14's order,
	// after registerReactiveLEDs(). An LED is named after its button, such as
	// B1 LED, numbered when several LEDs follow the button. One with no named
	// button is LED #n, its number in the web configurator.
	uint16_t getReactiveLEDCount() { return reactiveLEDTotal(); }
	void getReactiveLEDName(uint16_t ordinal, char* name, size_t size);

	const uint8_t* getReportDescriptor() override;
	uint16_t getReportDescriptorLength() override;
	bool hasOutEndpoint() override { return true; }
	uint16_t getReport(uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen) override;
	void setReport(uint8_t report_id, hid_report_type_t report_type, const uint8_t* buffer, uint16_t bufsize) override;

	// USB session hooks (core 0, except usbEvent)
	void reportComplete() override;
	void usbEvent(uint32_t eventId) override; // Sets flags only, in interrupt context
	void usbUnmounted() override;
	void usbSuspended() override;

	// Core 0 main loop, after tud_task(), for expiry, events and the reply drain
	void process() override;

private:
	// Every member has a constant initialiser, so the object is built at
	// compile time and getInstance() needs no first-use guard. Core 1 calls
	// it.
	HostLighting() = default;

	// Wire values that size or start the members below (docs/host-lighting.md)
	static constexpr uint8_t REPORT_SIZE = 64;
	// Replies are queued until the IN endpoint takes them. The depth is on the
	// wire (HELLO [17]), and hosts rely on it.
	static constexpr uint8_t REPLY_QUEUE_SLOTS = 16;
	static constexpr uint8_t CLAIM_NAME_SIZE = 16;
	static constexpr uint8_t TAKEOVER_WHOLE_FRAME = 0;
	static constexpr uint16_t TIMEOUT_DEFAULT_MS = 2000;
	// Configuration pages 8 to 15, with one change counter each in the Summary
	static constexpr uint8_t CONFIGURATION_PAGES = 8;
	// Addressable LED limit (Summary +2..3), the render pipeline's frame
	// (FRAME_MAX). Every frame buffer here is sized from it.
	static constexpr uint16_t LED_LIMIT = 100;
	static constexpr uint16_t LED_BITS_SIZE = (LED_LIMIT + 31) / 32; // a bit per LED
	// The reactive LEDs the config saves (ReactiveLEDOptions.leds max_count).
	// Every reactive LED array here is sized from it.
	static constexpr uint16_t REACTIVE_LED_LIMIT = sizeof(ReactiveLEDOptions::leds) / sizeof(ReactiveLEDInfo);
	static constexpr uint16_t REACTIVE_LED_BITS_SIZE = (REACTIVE_LED_LIMIT + 31) / 32;
	// MAX_ANIMATION_PROFILES, the profiles with speeds the token follows
	static constexpr uint8_t ANIMATION_PROFILES = 4;

	// Lights and frames
	uint16_t lightCount();
	bool lightLeds(const Light& light, uint16_t& first, uint16_t& end);
	void stageLed(uint16_t led, const uint32_t* pixel);
	bool stageLight(uint16_t ordinal, const uint32_t* pixel);
	bool stageReactiveLED(uint16_t ordinal, const uint32_t* pixel);
	void clearStaged();
	void renderReport(AnimationStation& station, uint32_t* frame, int format);

	// Session takeover, keepalive, claim and subscription
	void raiseEvent();
	void endTakeover();
	void publish();
	void putHolder(uint8_t* at);
	void resetControl();
	void setHolder(uint32_t token, const uint8_t* name, uint8_t flags);
	void checkExpiry();

	// Host requests to core 1
	uint16_t animationTotal();
	uint8_t brightnessSteps();
	uint8_t brightnessMaximum();
	uint8_t speedSteps();
	int8_t currentAnimation();
	uint8_t pendingSave();
	uint8_t savedBrightness();
	uint8_t shownBrightness();
	void postBrightness(uint8_t save, uint8_t show);
	bool brightnessUnsaved();
	void restoreBrightness();
	bool animationsIdle();
	uint16_t animationIndex();

	// Pages
	struct Writer;
	struct ControlCounts;
	typedef uint16_t (HostLighting::*TotalFn)();
	typedef void (HostLighting::*RecordFn)(uint16_t index, uint16_t groups, Writer& w);
	struct PageDef {
		uint8_t number;
		const uint8_t* widths;
		uint8_t groupCount;
		TotalFn total;
		RecordFn record;
	};
	std::vector<PageDef> pages;
	void setupPages();
	const PageDef* findPage(uint8_t number);
	bool isScannedTriggerKey(uint16_t key);
	int ownerKey(const Light& light);
	uint16_t nextKey(uint16_t key);
	void controlInstance(uint16_t key, GpioAction action, uint16_t& instance, uint16_t& instances);
	bool controlKey(uint16_t index, uint16_t& key);
	ControlCounts controlCounts();
	uint16_t oneRecord();
	uint8_t identityWidth(uint8_t group);
	void stateRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t inputModeTotal();
	void inputModeRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t nameTotal();
	void nameRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t bootHoldTotal();
	void bootHoldRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t profileTotal();
	void controlRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t controlTotal();
	uint16_t keyboardMappingTotal();
	void keyboardMappingRecord(uint16_t index, uint16_t groups, Writer& w);
	void lightRecord(uint16_t index, uint16_t groups, Writer& w);
	void summaryRecord(uint16_t index, uint16_t groups, Writer& w);
	void profileRecord(uint16_t index, uint16_t groups, Writer& w);
	void animationRecord(uint16_t index, uint16_t groups, Writer& w);
	uint16_t reactiveLEDTotal();
	void reactiveLEDRecord(uint16_t index, uint16_t groups, Writer& w);
	bool speedsChanged();
	uint32_t currentToken();
	void buildPage(uint8_t* reply, uint8_t number, uint16_t start, uint16_t mask);
	uint8_t selectedAuthType(const InputModeAttributes& m);

	// Replies and events
	void clearQueue();
	void endSession();
	bool noteState();
	void drain();

	// Commands
	typedef uint8_t (HostLighting::*CommandFn)(const uint8_t* req, uint8_t* reply);
	struct Command {
		uint8_t id;
		CommandFn run;
	};

	struct ControlCounts {
		uint16_t total = 0;
		uint16_t lit = 0;
		

	};

	std::vector<Command> commands;
	void setupCommands();
	const Command* findCommand(uint8_t id);
	bool commandImplemented(uint8_t command);
	uint8_t cmdHello(const uint8_t* req, uint8_t* reply);
	uint8_t cmdGetPage(const uint8_t* req, uint8_t* reply);
	uint8_t cmdClaim(const uint8_t* req, uint8_t* reply);
	uint8_t cmdConfigure(const uint8_t* req, uint8_t* reply);
	void watchState();
	uint8_t cmdSubscribe(const uint8_t* req, uint8_t* reply);
	uint8_t stageCommand(const uint8_t* req, uint8_t* reply, bool unstage);
	uint8_t cmdStage(const uint8_t* req, uint8_t* reply);
	uint8_t cmdUnstage(const uint8_t* req, uint8_t* reply);
	uint8_t cmdFill(const uint8_t* req, uint8_t* reply);
	uint8_t cmdClear(const uint8_t* req, uint8_t* reply);
	uint8_t cmdCommit(const uint8_t* req, uint8_t* reply);
	uint8_t cmdRelease(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetProfile(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetAnimation(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetAnimationSpeed(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetBrightness(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetKeyboardMapping(const uint8_t* req, uint8_t* reply);
	uint8_t cmdSetInputMode(const uint8_t* req, uint8_t* reply);
	uint8_t cmdReboot(const uint8_t* req, uint8_t* reply);
	bool busResetSeen();
	void upkeep();

	// The LED add-on's layout. Written on core 1 in LED setup, which finishes
	// before core 0 calls tud_init(), and again only on an LED restart, which
	// only the web configurator requests (config mode, no lighting interface).
	// It is therefore fixed while the interface exists and read without a lock.
	const Lights* lights = nullptr;
	uint16_t ledExtent = 0;
	uint16_t gridWidth = 0;
	uint16_t gridHeight = 0;
	uint64_t litPins = 0;
	uint32_t litTriggers = 0;
	uint16_t renderRateHz = 0;

	// Add-on inputs this boot, found in setup(). Their options change only in
	// the web configurator, which reboots
	uint32_t scannedTriggers = 0;
	uint8_t expanderKeys = 0;

	// The reactive LEDs with a pin, by page 14 ordinal: each one's index in
	// ReactiveLEDOptions.leds (reactiveLEDInfo) and whether an earlier one is
	// on the same PWM output. Written by registerReactiveLEDs() before core 0
	// starts USB, so fixed while the interface exists and read without a lock.
	const ReactiveLEDInfo* reactiveLEDInfo = nullptr;
	uint8_t reactiveLEDs[REACTIVE_LED_LIMIT] = {};
	uint16_t reactiveLEDCount = 0;
	uint32_t reactiveLEDSharedBits[REACTIVE_LED_BITS_SIZE] = {};

	// Stored pixels are 0xWWRRGGBB. The staged frame is core 0 only. Reactive
	// LED levels are by ReactiveLEDOptions index.
	uint32_t stagedPixels[LED_LIMIT] = {};
	uint32_t stagedBits[LED_BITS_SIZE] = {};
	uint8_t stagedLevels[REACTIVE_LED_LIMIT] = {};
	uint32_t stagedLevelBits[REACTIVE_LED_BITS_SIZE] = {};

	// Live frame for core 1, under a sequence lock. Core 0 makes liveSeq odd,
	// writes, then makes it even. Core 1 waits for an even value and retries
	// its copy until it reads the same value after it.
	volatile uint32_t liveSeq = 0;
	uint32_t livePixels[LED_LIMIT] = {};
	uint32_t liveBits[LED_BITS_SIZE] = {};
	uint8_t liveLevels[REACTIVE_LED_LIMIT] = {};
	uint32_t liveLevelBits[REACTIVE_LED_BITS_SIZE] = {};
	volatile bool liveActive = false;
	volatile uint8_t takeoverMode = TAKEOVER_WHOLE_FRAME;
	volatile bool applyBrightness = true;

	// Session takeover, keepalive, claim and subscription (core 0)
	uint16_t timeoutMs = TIMEOUT_DEFAULT_MS;
	uint8_t takeoverNumber = 0;
	uint64_t keepaliveUs = 0;   // last keepalive refresh
	uint64_t leaseUs = 0;       // last claim renewal
	uint64_t unsavedUs = 0;     // last unsaved brightness keepalive refresh
	uint64_t clockUs = 0;       // last clock check
	bool clockRunning = false;  // a takeover, claim or unsaved step was live then
	bool unsavedStep = false;   // an unsaved SET_BRIGHTNESS ran, until no unsaved step is shown or pending
	uint32_t claimToken = 0;
	uint8_t claimName[CLAIM_NAME_SIZE] = {};
	uint8_t claimFlags = 0;
	uint8_t claimGeneration = 1;
	uint16_t subscription = 0;
	bool eventPending = false;
	uint64_t watchedUs = 0;     // last comparison of page 1, while subscribed

	// Host requests to core 1, which owns the animations. A request is pending
	// while its count differs from the applied count; the value is the last
	// one written.
	volatile int8_t animationRequest = 0;
	volatile uint32_t animationRequests = 0;
	volatile uint32_t animationApplied = 0;
	// A brightness request packs a step to save (BRIGHTNESS_SAVED for none) in
	// the high byte and a step to show (BRIGHTNESS_SAVED for the saved one) in the
	// low byte, so one store carries both. Core 1 resolves the saved step against
	// its own, so a hotkey between request and render is not undone.
	volatile uint16_t brightnessRequest = 0;
	volatile uint32_t brightnessRequests = 0;
	volatile uint32_t brightnessApplied = 0;
	volatile bool ledsActive = false;
	// Speeds changed on core 0 by SET_ANIMATION_SPEED; core 1 re-reads the
	// running animations' speeds when the count moves
	volatile uint32_t speedRequests = 0;
	uint32_t speedApplied = 0;

	// Core 1's render state, the brightness scale table and the converted frame
	uint8_t scale[256] = {};
	uint32_t scaleBits = 0xFFFFFFFF;
	uint32_t converted[LED_LIMIT] = {};
	uint32_t convertedBits[LED_BITS_SIZE] = {};
	uint32_t convertedSeq = 0xFFFFFFFF;
	int convertedFormat = -1;

	// State token and change counters (currentToken())
	uint32_t stateToken = 1;
	bool tokenStale = true;
	// The profile with the pin map and keyboard mapping last hashed, as the
	// reinit applied it (GP2040::getReinitGamepad, core 0)
	uint32_t hashedProfile = 0;
	// The buttons the keyboard interface sent as keys when last hashed, from
	// the mask, the codes and the D-pad mode
	uint32_t hashedSentButtons = 0;
	uint32_t pageHashes[CONFIGURATION_PAGES] = {};
	bool pagesHashed = false;
	uint8_t pageChanges[CONFIGURATION_PAGES] = {};
	// The animation speeds last hashed (speedsChanged())
	int32_t hashedSpeeds[ANIMATION_PROFILES][3] = {};

	// Replies waiting for the IN endpoint
	uint8_t replyQueue[REPLY_QUEUE_SLOTS][REPORT_SIZE] = {};
	uint8_t queueHead = 0;
	uint8_t queueCount = 0;

	// Page 1 fields that change outside the request path (profile, player,
	// animation, brightness steps, the idle flag, the D-pad mode) and the
	// token, as page 1 last showed them
	uint8_t seenProfile = 0;
	uint8_t seenPlayer = 0;
	uint16_t seenAnimation = 0;
	uint8_t seenBrightness = 0;
	uint8_t seenSaved = 0;
	bool seenIdle = false;
	uint8_t seenDpadMode = 0;
	uint32_t seenToken = 0;

	// USB bus events, recorded in interrupt context
	volatile bool busResetPending = false;

	// Local helper functions
	uint8_t gridCoord(int v);
	bool whiteChain();
	uint32_t decodePixel(const uint8_t* p, uint8_t format, bool white);\
	uint32_t packPixel(uint32_t r, uint32_t g, uint32_t b, uint32_t w, int format);
	uint8_t speedByte(int32_t speed);
	uint8_t activeProfile(uint32_t number);
	uint8_t playerNumber();
	bool listedInputMode(const InputModeAttributes& mode);
	bool acceptedInputMode(const InputModeAttributes& mode);
	uint32_t triggersScanned();
	uint8_t expanderTotal(bool loaded);
	GpioAction keyAction(uint16_t key);
	bool isControl(GpioAction action);
	const char* buttonLabel(GpioAction action);
	void writeName(char* name, size_t size, const char* text, uint16_t number);

	// Command helpers
	uint8_t invalid(uint8_t* reply, uint8_t offset);
	uint8_t magicMismatch(const uint8_t* req, const char* magic);
};

#endif
