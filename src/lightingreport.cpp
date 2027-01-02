/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2026 OpenStickCommunity (gp2040-ce.info)
 */

#include "lightingreport.h"

#include <stdlib.h>
#include <string.h>

#include "pico/platform.h"
#include "device/dcd.h"

#include "hostlighting.h"
#include "inputmodes.h"
#include "storagemanager.h"

// Report 1 starts with one constant input byte, for hosts that need an input.
// Each value then takes an Ordinal usage, its name's string index and an
// 8-bit output.
#define DESCRIPTOR_HEAD \
	0x05, 0x01,        /* USAGE_PAGE (Generic Desktop)   */ \
	0x09, 0x00,        /* USAGE (Undefined)              */ \
	0xA1, 0x01,        /* COLLECTION (Application)       */ \
	0x15, 0x00,        /*   LOGICAL_MINIMUM (0)          */ \
	0x26, 0xFF, 0x00,  /*   LOGICAL_MAXIMUM (255)        */ \
	0x75, 0x08,        /*   REPORT_SIZE (8)              */ \
	0x95, 0x01,        /*   REPORT_COUNT (1)             */ \
	0x05, 0x0A,        /*   USAGE_PAGE (Ordinal)         */ \
	0x85, 0x01,        /*   REPORT_ID (1)                */ \
	0x09, 0x01,        /*   USAGE (Instance 1)           */ \
	0x81, 0x03         /*   INPUT (Cnst,Var,Abs)         */
#define DESCRIPTOR_END \
	0xC0               /* END_COLLECTION                 */

static const uint8_t descriptorHead[] = { DESCRIPTOR_HEAD };
static const uint8_t descriptorNoValues[] = { DESCRIPTOR_HEAD, DESCRIPTOR_END };

// Sizes of a report ID item, a value's usage and output items, and a string
// index item
#define ITEM_REPORT_ID_SIZE  2
#define ITEM_VALUE_SIZE      5
#define ITEM_STRING_SIZE     2

static_assert((sizeof(ReactiveLEDOptions::leds) / sizeof(ReactiveLEDInfo)) < CFG_TUD_HID_EP_BUFSIZE,
	"one report holds every reactive LED's level");

USBFunctionSetting LightingReport::setting(InputMode mode) {
	const LightingReportOptions& options = Storage::getInstance().getAddonOptions().lightingReportOptions;
	const InputModeAttributes* attributes = inputModeAttributes(mode);
	if (!options.enabled || (attributes == nullptr) || !(attributes->capabilities & INPUT_MODE_USB_FUNCTIONS))
		return USBFunctionSetting::OFF;
	// XInput takes the XInput setting, as its composite identity is PC only
	if (mode != INPUT_MODE_XINPUT)
		return USBFunctionSetting::ON;
	switch (options.xinputMode) {
		case LIGHTING_REPORT_XINPUT_MODE_ON:
			return USBFunctionSetting::ON;
		case LIGHTING_REPORT_XINPUT_MODE_AUTO:
			return USBFunctionSetting::AUTO;
		default:
			return USBFunctionSetting::OFF;
	}
}

// The ID of the report with a value. The reactive LED report follows the
// light reports.
uint8_t LightingReport::valueReport(uint16_t value) {
	if (value >= (lightCount * CHANNELS))
		return (uint8_t)(1 + ((lightCount + LIGHTS_PER_REPORT - 1) / LIGHTS_PER_REPORT));
	return (uint8_t)(1 + (value / VALUES_PER_REPORT));
}

// The string index of a value's name, 0 past the named values
uint8_t LightingReport::valueString(uint16_t value) {
	const uint16_t named = (value < (lightCount * CHANNELS)) ? (NAMED_LIGHTS * CHANNELS) : NAMED_VALUES;
	if (value >= named)
		return 0;
	uint32_t index = STRING_FIRST + value;
	if (index >= STRING_MS_OS)
		index++;
	return (uint8_t)index;
}

void LightingReport::build() {
	lightCount = HostLighting::getInstance().getLightCount();
	reactiveLEDCount = HostLighting::getInstance().getReactiveLEDCount();
	const uint16_t valueCount = lightCount * CHANNELS + reactiveLEDCount;
	if (valueCount == 0) {
		descriptor = (uint8_t*)descriptorNoValues;
		descriptorLength = sizeof(descriptorNoValues);
		return;
	}

	uint16_t length = sizeof(descriptorHead) + 1;
	length += (valueReport(valueCount - 1) - 1) * ITEM_REPORT_ID_SIZE;
	for (uint16_t v = 0; v < valueCount; v++)
		length += ITEM_VALUE_SIZE + ((valueString(v) != 0) ? ITEM_STRING_SIZE : 0);

	// The SDK's malloc and calloc panic when they fail
	uint8_t* built = (uint8_t*)malloc(length);
	values = (uint8_t*)calloc(valueCount, 1);
	uint16_t at = sizeof(descriptorHead);
	memcpy(built, descriptorHead, at);
	uint8_t report = 1;
	for (uint16_t v = 0; v < valueCount; v++) {
		if (valueReport(v) != report) {
			report = valueReport(v);
			built[at++] = 0x85;                                   // REPORT_ID
			built[at++] = report;
		}
		built[at++] = 0x0A;                                       // USAGE (Instance v + 1)
		built[at++] = (uint8_t)((v + 1) & 0xFF);
		built[at++] = (uint8_t)((v + 1) >> 8);
		const uint8_t string = valueString(v);
		if (string != 0) {
			built[at++] = 0x79;                                   // STRING_INDEX
			built[at++] = string;
		}
		built[at++] = 0x91;                                       // OUTPUT (Data,Var,Abs)
		built[at++] = 0x02;
	}
	built[at++] = 0xC0;                                           // END_COLLECTION

	descriptorLength = at;
	descriptor = built;
}

const uint8_t* LightingReport::getReportDescriptor() {
	if (descriptor == nullptr)
		build();
	return descriptor;
}

uint16_t LightingReport::getReportDescriptorLength() {
	if (descriptor == nullptr)
		build();
	return descriptorLength;
}

uint16_t LightingReport::getReport(uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen) {
	// The constant input byte, the only input report
	if ((report_type != HID_REPORT_TYPE_INPUT) || (report_id != 1) || (reqlen == 0))
		return 0;
	buffer[0] = 0;
	return 1;
}

void LightingReport::setReport(uint8_t report_id, hid_report_type_t report_type, const uint8_t* buffer, uint16_t bufsize) {
	// From the OUT endpoint the report ID leads the values. SET_REPORT passes
	// it apart.
	if (report_id == 0) {
		if (bufsize == 0)
			return;
		report_id = buffer[0];
		buffer++;
		bufsize--;
	}
	if ((report_type != HID_REPORT_TYPE_OUTPUT) || (report_id == 0))
		return;
	const uint16_t lightValues = lightCount * CHANNELS;
	const bool isReactiveLEDReport = (report_id == valueReport(lightValues));
	const uint32_t first = isReactiveLEDReport ? lightValues : ((uint32_t)(report_id - 1) * VALUES_PER_REPORT);
	const uint32_t end = isReactiveLEDReport ? (lightValues + reactiveLEDCount) : lightValues;
	if (first >= end)
		return;
	const uint16_t count = (uint16_t)(((end - first) < VALUES_PER_REPORT) ? (end - first) : VALUES_PER_REPORT);
	if (bufsize < count)
		return;

	sequence = sequence + 1;
	__mem_fence_release();
	// A report after the values were hidden starts from every light off. The
	// reactive LED report sets every level.
	if (!isReactiveLEDReport && !showing)
		memset(values, 0, lightValues);
	memcpy(&values[first], buffer, count);
	__mem_fence_release();
	sequence = sequence + 1;
	if (isReactiveLEDReport)
		showingReactiveLEDs = true;
	else
		showing = true;
}

// A value's name, from Host Lighting. A light's name is followed by the
// channel.
const uint16_t* LightingReport::getString(uint8_t index) {
	if ((index < STRING_FIRST) || (index == STRING_MS_OS))
		return nullptr;
	const uint16_t value = (uint16_t)(index - STRING_FIRST - ((index > STRING_MS_OS) ? 1 : 0));
	const uint16_t lightValues = lightCount * CHANNELS;
	if ((value >= (lightValues + reactiveLEDCount)) || (valueString(value) == 0))
		return nullptr;

	static const char channels[CHANNELS] = { 'R', 'G', 'B' };
	char text[sizeof(name) / sizeof(name[0])];
	size_t length;
	if (value < lightValues) {
		HostLighting::getInstance().getLightName(value / CHANNELS, text, sizeof(text) - 2);
		length = strlen(text);
		text[length++] = ' ';
		text[length++] = channels[value % CHANNELS];
	} else {
		HostLighting::getInstance().getReactiveLEDName(value - lightValues, text, sizeof(text));
		length = strlen(text);
	}
	for (size_t i = 0; i < length; i++)
		name[1 + i] = (uint8_t)text[i];
	name[0] = (uint16_t)((TUSB_DESC_STRING << 8) | (2 * length + 2));
	return name;
}

// Interrupt context, so before tud_task() has applied the reports queued
// ahead of the reset. process() hides the values after them.
void LightingReport::usbEvent(uint32_t eventId) {
	if (eventId == DCD_EVENT_BUS_RESET)
		busReset = true;
}

// Called every pass after tud_task(). A bus reset hides the values, as an
// unmount does.
void __not_in_flash_func(LightingReport::process)() {
	if (!busReset)
		return;
	busReset = false;
	hide();
}

void LightingReport::usbUnmounted() {
	hide();
}

void LightingReport::usbSuspended() {
	hide();
}

// The animations show again, and the reactive LEDs follow their buttons
void LightingReport::hide() {
	showing = false;
	showingReactiveLEDs = false;
}
