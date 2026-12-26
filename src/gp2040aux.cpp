// GP2040 includes
#include "gp2040aux.h"
#include "gamepad.h"

#include "drivermanager.h"
#include "storagemanager.h"
#include "usbhostmanager.h"
#include "usbdriver.h"
#include "eventmanager.h"

#include "pico/stdlib.h"

#include "addons/board_led.h"  // Add-Ons
#include "addons/buzzerspeaker.h"
#include "addons/display.h"
#include "addons/pleds.h"
#include "addons/neopicoleds.h"
#include "addons/reactiveleds.h"
#include "addons/drv8833_rumble.h"

#include <iterator>

GP2040Aux::GP2040Aux() : inputDriver(nullptr), isReady(false) {
}

GP2040Aux::~GP2040Aux() {
}

// GP2040Aux will always come after GP2040 setup(), so we can rely on the
// GP2040 setup function for certain setup functions.
void GP2040Aux::setup() {
	// Initialize our input driver's auxilliary functions
	inputDriver = DriverManager::getInstance().getDriver();
	if ( inputDriver != nullptr ) {
		inputDriver->initializeAux();

		// Check if we have a USB listener
		USBListener * listener = inputDriver->get_usb_auth_listener();
		if (listener != nullptr) {
			USBHostManager::getInstance().pushListener(listener);
		}
	}

	// Setup Add-ons
	addons.LoadAddon(new DisplayAddon());
	addons.LoadAddon(new NeoPicoLEDAddon());
	addons.LoadAddon(new PlayerLEDAddon());
	addons.LoadAddon(new BoardLedAddon());
	addons.LoadAddon(new BuzzerSpeakerAddon());
	addons.LoadAddon(new DRV8833RumbleAddon());
	addons.LoadAddon(new ReactiveLEDAddon());

	// Ready to sync Core0 and Core1
	isReady = true;
}

void GP2040Aux::run() {
	while (!get_usb_unmount_requested()) {
		// Pre, Process, and Post
		addons.PreprocessAddons();
		addons.ProcessAddons();

		// Run auxiliary functions for input driver on Core1
		if ( inputDriver != nullptr ) {
			inputDriver->processAux();
		}
	}

	// Core 0 requests disconnect on unmount or timeout. Dispatch the event here
	// so display handlers run on the core that owns them.
	EventManager::getInstance().triggerEvent(new GPUSBDeviceDisconnectEvent());

	GPAddon* display = addons.GetAddon(DisplayName);
	if (display != nullptr) {
		const uint32_t disconnectBannerStart = getMillis();
		while ((getMillis() - disconnectBannerStart) < 2000) {
			display->process();
		}
	}

	addons.Shutdown();
	set_usb_shutdown_complete();

	// Permanently Sleep Core 1 (low power)
	while (1) {
		__wfi();
	}
}
