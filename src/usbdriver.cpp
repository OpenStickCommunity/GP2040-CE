/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 Open Stick Community (gp2040-ce.info)
 */

#ifndef _USBDRIVER_CPP_
#define _USBDRIVER_CPP_

#include "tusb.h"
#include "drivermanager.h"
#include "usbfunctionmanager.h"

#include "pico/time.h"
#include "pico/stdlib.h"

static volatile bool usb_mounted;
static volatile bool usb_suspended;
static volatile bool usb_unmount_requested;
static volatile bool usb_shutdown_complete;

bool get_usb_mounted(void) {
	return usb_mounted;
}

bool get_usb_suspended(void) {
	return usb_suspended;
}

bool get_usb_unmount_requested(void) {
	return usb_unmount_requested;
}

bool get_usb_shutdown_complete(void) {
	return usb_shutdown_complete;
}

void set_usb_shutdown_complete(void) {
	usb_shutdown_complete = true;
}

void request_usb_disconnect(void) {
	if (usb_unmount_requested) {
		return;
	}

	usb_mounted = false;
	usb_suspended = false;
	usb_unmount_requested = true;
	USBFunctionManager::getInstance().usbUnmounted();
}

const usbd_class_driver_t *usbd_app_driver_get_cb(uint8_t *driver_count) {
	*driver_count = 1;
	return DriverManager::getInstance().getDriver()->get_class_driver();
}

uint16_t tud_hid_get_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen) {
	GPUSBFunction* function = USBFunctionManager::getInstance().getFunctionForHIDInstance(itf);
	if (function != nullptr)
		return function->getReport(report_id, report_type, buffer, reqlen);
	return DriverManager::getInstance().getDriver()->get_report(report_id, report_type, buffer, reqlen);
}

// Invoked when received SET_REPORT control request or
// received data on OUT endpoint ( Report ID = 0, Type = 0 )
void tud_hid_set_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize) {
	GPUSBFunction* function = USBFunctionManager::getInstance().getFunctionForHIDInstance(itf);
	if (function != nullptr) {
		function->setReport(report_id, report_type, buffer, bufsize);
		return;
	}
	DriverManager::getInstance().getDriver()->set_report_n(itf, report_id, report_type, buffer, bufsize);
}

// Invoked when device is mounted
void tud_mount_cb(void)
{
	usb_mounted = true;
	usb_suspended = false;
}

// Invoked when device is unmounted
void tud_umount_cb(void)
{
	request_usb_disconnect();
}

// Invoked when usb bus is suspended
// remote_wakeup_en : if host allow us  to perform remote wakeup
// Within 7ms, device must draw an average of current less than 2.5 mA from bus
void tud_suspend_cb(bool remote_wakeup_en) {
	(void)remote_wakeup_en;
	usb_suspended = true;
	USBFunctionManager::getInstance().usbSuspended();
}

// Invoked when usb bus is resumed
void tud_resume_cb(void) {
	usb_suspended = false;
}

// Invoked when an IN report has been sent. TinyUSB weak callback, defined
// only here.
void tud_hid_report_complete_cb(uint8_t instance, uint8_t const *report, uint16_t len) {
	(void)report;
	(void)len;
	GPUSBFunction* function = USBFunctionManager::getInstance().getFunctionForHIDInstance(instance);
	if (function != nullptr)
		function->reportComplete();
}

// Invoked for every USB device event, in interrupt context. Sets flags
// only, read while a USB function exists or XInput AUTO decides the
// identity. TinyUSB weak callback, defined only here.
void tud_event_hook_cb(uint8_t rhport, uint32_t eventid, bool in_isr) {
	(void)rhport;
	(void)in_isr;
	USBFunctionManager& usbFunctions = USBFunctionManager::getInstance();
	if (usbFunctions.hasActiveFunctions() || usbFunctions.isXInputAutoDetect())
		usbFunctions.usbEvent(eventid);
}

// Vendor Controlled XFER occured
bool tud_vendor_control_xfer_cb(uint8_t rhport, uint8_t stage,
                                tusb_control_request_t const *request) {
	return DriverManager::getInstance().getDriver()->vendor_control_xfer_cb(rhport, stage, request);
}


// Invoked when received GET STRING DESCRIPTOR request
// Application return pointer to descriptor, whose contents must exist long enough for transfer to complete
uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
	const uint16_t* string = USBFunctionManager::getInstance().getString(index);
	if (string != nullptr)
		return string;
	return DriverManager::getInstance().getDriver()->get_descriptor_string_cb(index, langid);
}

// Invoked when received GET DEVICE DESCRIPTOR
// Application return pointer to descriptor
uint8_t const *tud_descriptor_device_cb() {
	return DriverManager::getInstance().getDriver()->get_descriptor_device_cb();
}

// Invoked when received GET HID REPORT DESCRIPTOR
// Application return pointer to descriptor
// Descriptor contents must exist long enough for transfer to complete
uint8_t const *tud_hid_descriptor_report_cb(uint8_t itf) {
	GPUSBFunction* function = USBFunctionManager::getInstance().getFunctionForHIDInstance(itf);
	if (function != nullptr)
		return function->getReportDescriptor();
	return DriverManager::getInstance().getDriver()->get_hid_descriptor_report_cb(itf);
}

// Invoked when received GET CONFIGURATION DESCRIPTOR
// Application return pointer to descriptor
// Descriptor contents must exist long enough for transfer to complete
uint8_t const *tud_descriptor_configuration_cb(uint8_t index) {
	return DriverManager::getInstance().getDriver()->get_descriptor_configuration_cb(index);
}

uint8_t const* tud_descriptor_device_qualifier_cb() {
	return DriverManager::getInstance().getDriver()->get_descriptor_device_qualifier_cb();
}

// Invoked when received GET OTHER SPEED CONFIGURATION DESCRIPTOR request
uint8_t const* tud_descriptor_other_speed_configuration_cb(uint8_t index) {
	return DriverManager::getInstance().getDriver()->get_descriptor_other_speed_configuration_cb(index);
}

#endif
