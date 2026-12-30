/**
 * GP2040-CE Configurator Development Server
 *
 * Mocks the web config API that src/webconfig.cpp serves on a board.
 */
import { OpenAPIHono, type z } from '@hono/zod-openapi';
import { cors } from 'hono/cors';
import boards from '../src/Data/Boards.json';
import { DEFAULT_KEYBOARD_MAPPING } from '../src/Data/Keyboard.js';
import { GpioAction } from '@proto/enums';
import { createApi } from './api';
import {
	addonsOptions,
	macroAddonOptions,
	reactiveLEDs,
	wiiControls,
} from './data/addons';
import { animationOptions } from './data/animations';
import {
	buttonLayoutDefs,
	buttonLayouts,
	displayOptions,
} from './data/display';
import { gamepadOptions } from './data/gamepad';
import {
	heTriggerCalibrations,
	readHETriggerVoltages,
} from './data/heTriggers';
import { ledOptions, lightsDataOptions, lightsPresets } from './data/lights';
import { bootModeOptions, expansionPins, peripheralOptions } from './data/pins';
import { docsPage, rapidoc } from './docs';
import * as S from './schemas';

export const app = new OpenAPIHono();

app.use(cors());
app.use(async (c, next) => {
	console.log('Request:', c.req.method, c.req.path);
	await next();
});

const api = createApi(app);

const UNASSIGNED = GpioAction.NONE;

// Boards.json marks unassigned pins with -1, which is not a GpioAction
const boardDefinition = S.BoardDefinition.parse({
	pico: {
		...boards.pico,
		usedPins: Object.fromEntries(
			Object.entries(boards.pico.usedPins).map(([pin, action]) => [
				pin,
				action === -1 ? UNASSIGNED : action,
			]),
		),
	},
});
const { usedPins, analogPins } = boardDefinition.pico;

const createPinMappings = (profileLabel: string, enabled = true) =>
	S.PinMappings.parse({
		profileLabel,
		enabled,
		pinInversionEnabled: false,
		invertedPins: [],
		socdModeOverride: false,
		socdMode: 1,
		...Object.fromEntries(
			Object.entries(usedPins).map(([pin, action]) => [
				pin,
				{ action, customButtonMask: 0, customDpadMask: 0 },
			]),
		),
	});

const keyMappings = {
	...DEFAULT_KEYBOARD_MAPPING,
	keyboardButtonMask: 0xfff00000,
};

const readJoystick = (
	pinX: number,
	pinY: number,
): z.input<typeof S.JoystickCenter> => {
	const angle = (Date.now() / 2000) * 2 * Math.PI;
	return {
		success: true,
		pinX,
		pinY,
		x: Math.round(2048 + Math.cos(angle) * 1900),
		y: Math.round(2048 + Math.sin(angle) * 1900),
	};
};

api.get('/api/getBoardDefinition', {
	summary: 'Pins that the board has, and their actions',
	response: S.BoardDefinition,
	reply: () => boardDefinition,
});
api.get('/api/getUsedPins', {
	summary: 'Pins that are in use',
	response: S.UsedPins,
	reply: () => ({
		usedPins: Object.entries(usedPins)
			.filter(([, action]) => action !== UNASSIGNED)
			.map(([pin]) => Number(pin.slice('pin'.length))),
	}),
});
api.get('/api/getFirmwareVersion', {
	summary: 'Firmware version and board config',
	response: S.FirmwareVersion,
	reply: () => ({
		version: 'local-dev-server',
		boardArchitecture: 'rp2350',
		boardBuild: 'local-dev-server',
		boardBuildType: 'Debug',
		boardConfigLabel: 'Pico',
		boardConfigFileName: 'GP2040_local-dev-server_Pico',
		boardConfig: 'Pico',
	}),
});
api.get('/api/getMemoryReport', {
	summary: 'Flash and heap use, in bytes',
	response: S.MemoryReport,
	reply: () => ({
		totalFlash: 2048 * 1024,
		usedFlash: 1048 * 1024,
		physicalFlash: 2048 * 1024,
		staticAllocs: 200,
		totalHeap: 2048 * 1024,
		usedHeap: 1048 * 1024,
	}),
});
api.get('/api/getHeldPins', {
	summary: 'Waits for pins to be held, and returns them',
	response: S.HeldPins,
	reply: async () => {
		await new Promise((resolve) => setTimeout(resolve, 2000));
		return { heldPins: [7] };
	},
});
api.get('/api/abortGetHeldPins', {
	summary: 'Stops a pending getHeldPins',
	reply: () => {},
});
api.get('/api/resetSettings', {
	summary: 'Restores the default settings',
	response: S.Success,
	reply: () => ({ success: true }),
});
api.post('/api/reboot', {
	summary: 'Restarts the board',
	body: S.RebootRequest,
	response: S.Success,
	strict: true,
	reply: (body) => ({ ...body, success: true }),
});

api.post('/api/echo', {
	summary: 'Sends the body back. Only in debug builds of the firmware.',
	body: S.EchoRequest,
});

const config = { boardVersion: 'local-dev-server', boardConfig: 'Pico' };

api.get('/api/getConfig', {
	summary: 'The whole config, as in config.proto',
	response: S.Config,
	reply: () => config,
});
api.post('/api/setConfig', {
	summary: 'Replaces the whole config',
	body: S.Config,
	response: S.Config,
	reply: (body) => ({ ...config, ...body }),
});

api.get('/api/getDisplayOptions', {
	summary: 'Display options',
	response: S.DisplayOptions,
	reply: () => displayOptions,
});
api.post('/api/setDisplayOptions', {
	summary: 'Saves the display options',
	body: S.DisplayOptions.partial(),
	strict: true,
});
api.post('/api/setPreviewDisplayOptions', {
	summary: 'Shows display options without saving them',
	body: S.DisplayOptions.partial(),
	strict: true,
});
api.get('/api/getSplashImage', {
	summary: 'Splash image, as an array of bytes',
	response: S.SplashImage,
	reply: () => ({ splashImage: Array(16 * 64).fill(255) }),
});
api.post('/api/setSplashImage', {
	summary: 'Saves the splash image, sent as base64',
	body: S.SplashImageRequest,
	strict: true,
});
api.get('/api/getButtonLayouts', {
	summary: 'Elements of the current button layouts',
	response: S.ButtonLayouts,
	reply: () => buttonLayouts,
});
api.get('/api/getButtonLayoutDefs', {
	summary: 'Button layouts to choose from',
	response: S.ButtonLayoutDefs,
	reply: () => buttonLayoutDefs,
});


api.get('/api/getGamepadOptions', {
	summary: 'Gamepad options and hotkeys',
	response: S.GamepadOptions,
	reply: () => gamepadOptions,
});
api.post('/api/setGamepadOptions', {
	summary: 'Saves the gamepad options and hotkeys',
	body: S.GamepadOptions.partial(),
	strict: true,
});
api.post('/api/setPS4Options', {
	summary: 'Saves the PS4 keys',
	body: S.PS4Options.partial(),
	response: S.Success,
	strict: true,
	reply: () => ({ success: true }),
});

api.get('/api/getPinMappings', {
	summary: 'Pin mappings of the base profile',
	response: S.PinMappings,
	reply: () => createPinMappings('Profile 1'),
});
api.post('/api/setPinMappings', {
	summary: 'Saves the pin mappings of the base profile',
	body: S.PinMappings.partial(),
	strict: true,
});
api.get('/api/getProfileOptions', {
	summary: 'Pin mappings of the other profiles',
	response: S.ProfileOptions,
	reply: () => ({
		alternativePinMappings: [
			createPinMappings('Profile 2'),
			createPinMappings('Profile 3', false),
		],
	}),
});
api.post('/api/setProfileOptions', {
	summary: 'Saves the pin mappings of the other profiles',
	body: S.ProfileOptions,
	strict: true,
});
api.get('/api/getKeyMappings', {
	summary: 'Keyboard mapping of the base profile',
	response: S.KeyMappings,
	reply: () => keyMappings,
});
api.post('/api/setKeyMappings', {
	summary: 'Saves the keyboard mapping of the base profile',
	body: S.KeyMappings.partial(),
	strict: true,
});
api.get('/api/getProfileKeyMappings', {
	summary: 'Keyboard mappings of the other profiles',
	response: S.ProfileKeyMappings,
	reply: () => ({ profiles: [keyMappings, keyMappings] }),
});
api.post('/api/setProfileKeyMappings', {
	summary: 'Saves the keyboard mappings of the other profiles',
	body: S.ProfileKeyMappings,
	strict: true,
});
api.get('/api/getBootModeOptions', {
	summary: 'Pins that choose a mode at boot',
	response: S.BootModeOptions,
	reply: () => bootModeOptions,
});
api.post('/api/setBootModeOptions', {
	summary: 'Saves the pins that choose a mode at boot',
	body: S.BootModeOptions.partial(),
	strict: true,
});
api.get('/api/getPeripheralOptions', {
	summary: 'I2C, SPI and USB pins',
	response: S.PeripheralOptions,
	reply: () => peripheralOptions,
});
api.post('/api/setPeripheralOptions', {
	summary: 'Saves the I2C, SPI and USB pins',
	body: S.PeripheralOptions,
});
api.get('/api/getI2CPeripheralMap', {
	summary: 'Scans the I2C blocks for devices',
	response: S.I2CPeripheralMap,
	reply: () => ({ i2c0: { 60: true } }),
});
api.get('/api/getExpansionPins', {
	summary: 'PCF8575 pin mappings',
	response: S.ExpansionPins,
	reply: () => expansionPins,
});
api.post('/api/setExpansionPins', {
	summary: 'Saves the PCF8575 pin mappings',
	body: S.ExpansionPins,
	strict: true,
});

api.get('/api/getLedOptions', {
	summary: 'LED options',
	response: S.LedOptions,
	reply: () => ledOptions,
});
api.post('/api/setLedOptions', {
	summary: 'Saves the LED options',
	body: S.LedOptions.partial(),
	strict: true,
});
api.get('/api/getLightsDataOptions', {
	summary: 'Lights and their positions',
	response: S.LightsDataOptions,
	reply: () => lightsDataOptions,
});
api.post('/api/setLightsDataOptions', {
	summary: 'Saves the lights and their positions',
	body: S.LightsDataOptionsRequest,
	strict: true,
});
api.get('/api/getLightsDataPresets', {
	summary: 'All the light presets of the board',
	response: S.LightsPresets,
	reply: () => lightsPresets,
});
for (let index = 0; index < 8; index++) {
	api.get(`/api/getLightsPresets/${index}`, {
		summary: `Light preset ${index}, or an empty object if the board has none`,
		response: S.LightsPreset.partial(),
		reply: () => lightsPresets[index] ?? {},
	});
}
api.post('/api/setLightsToDefault', {
	summary: 'Replaces the lights with a preset',
	body: S.LightsToDefaultRequest,
	strict: true,
});
api.get('/api/getAnimationProtoOptions', {
	summary: 'LED animation profiles',
	response: S.AnimationOptions,
	reply: () => animationOptions,
});
api.post('/api/setAnimationProtoOptions', {
	summary: 'Saves the LED animation profiles',
	body: S.AnimationOptions,
	strict: true,
});
api.post('/api/setAnimationButtonTestMode', {
	summary: 'Starts an LED preview',
	body: S.AnimationTestModeRequest,
	strict: true,
});
api.post('/api/setAnimationButtonTestState', {
	summary: 'Lights one light in the LED preview',
	body: S.AnimationTestStateRequest,
	strict: true,
});
api.post('/api/setAnimationButtonTestLights', {
	summary: 'Previews lights without saving them',
	body: S.AnimationTestLightsRequest,
	response: S.Success,
	strict: true,
	reply: () => ({ success: true }),
});
api.post('/api/clearAnimationButtonTestMode', {
	summary: 'Ends the LED preview',
	body: S.ClearAnimationTestRequest,
});

api.get('/api/getAddonsOptions', {
	summary: 'Add-on options',
	response: S.AddonsOptions,
	reply: () => addonsOptions,
});
api.post('/api/setAddonsOptions', {
	summary: 'Saves the add-on options',
	body: S.AddonsOptions.partial(),
	strict: true,
});
api.get('/api/getMacroAddonOptions', {
	summary: 'Input macros',
	response: S.MacroAddonOptions,
	reply: () => macroAddonOptions,
});
api.post('/api/setMacroAddonOptions', {
	summary: 'Saves the input macros',
	body: S.MacroAddonOptions,
	strict: true,
});
api.get('/api/getWiiControls', {
	summary: 'Wii extension controls',
	response: S.WiiControls,
	reply: () => wiiControls,
});
api.post('/api/setWiiControls', {
	summary: 'Saves the Wii extension controls',
	body: S.WiiControls.partial(),
	response: S.Success,
	reply: () => ({ success: true }),
});
api.get('/api/getReactiveLEDs', {
	summary: 'Reactive LEDs',
	response: S.ReactiveLEDs,
	reply: () => reactiveLEDs,
});
api.post('/api/setReactiveLEDs', {
	summary: 'Saves the reactive LEDs',
	body: S.ReactiveLEDs,
	strict: true,
});
api.get('/api/getJoystickCenter', {
	summary: 'Reading of the first analog stick',
	response: S.JoystickCenter,
	reply: () => readJoystick(analogPins[0], analogPins[1]),
});
api.get('/api/getJoystickCenter2', {
	summary: 'Reading of the second analog stick',
	response: S.JoystickCenter,
	reply: () => readJoystick(analogPins[2], analogPins[3]),
});

api.get('/api/getHETriggerCalibrations', {
	summary: 'Hall effect trigger calibrations',
	response: S.HETriggerCalibrations,
	reply: () => heTriggerCalibrations,
});
api.post('/api/setHETriggerCalibrations', {
	summary: 'Saves the Hall effect trigger calibrations',
	body: S.HETriggerCalibrationsRequest.partial(),
	strict: true,
});
api.post('/api/setHETriggerOptions', {
	summary: 'Sets the pins to read while calibrating',
	body: S.HETriggerOptions.partial(),
	strict: true,
});
api.post('/api/getHETriggerVoltage', {
	summary: 'Reading of one Hall effect trigger',
	body: S.HETriggerVoltageRequest,
	response: S.HETriggerVoltage,
	strict: true,
	reply: () => ({ voltage: 0, debug: true }),
});
api.get('/api/getHETriggerVoltages', {
	summary: 'Readings of every Hall effect trigger',
	response: S.HETriggerVoltages,
	reply: () => ({ voltages: readHETriggerVoltages(Date.now()) }),
});


app.doc31('/schema', {
	openapi: '3.1.0',
	info: {
		title: 'GP2040-CE web config API',
		version: 'local-dev-server',
		description: 'Served by the mock development server.',
	},
});
app.get('/docs', (c) => c.html(docsPage));
app.get('/rapidoc.js', (c) =>
	c.body(rapidoc, 200, { 'Content-Type': 'text/javascript' }),
);
