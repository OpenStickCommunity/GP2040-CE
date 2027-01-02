import { set } from 'lodash';
import Http from './Http';
import { hexToInt, rgbIntToHex } from './Utilities';
import { BUTTON_MASKS_OPTIONS } from '../Data/Buttons';

export const baseUrl =
	process.env.NODE_ENV === 'production'
		? ''
		: import.meta.env.VITE_DEV_BASE_URL;

export const baseBoardDefinitions = {
	pico: {
		minPin: 0,
		maxPin: 29,
		analogPins: [26, 27, 28, 29],
		availablePins: {},
		usedPins: {},
	},
};

export const baseButtonMappings = {
	Up: { pin: -1, key: 0, error: null },
	Down: { pin: -1, key: 0, error: null },
	Left: { pin: -1, key: 0, error: null },
	Right: { pin: -1, key: 0, error: null },
	B1: { pin: -1, key: 0, error: null },
	B2: { pin: -1, key: 0, error: null },
	B3: { pin: -1, key: 0, error: null },
	B4: { pin: -1, key: 0, error: null },
	L1: { pin: -1, key: 0, error: null },
	R1: { pin: -1, key: 0, error: null },
	L2: { pin: -1, key: 0, error: null },
	R2: { pin: -1, key: 0, error: null },
	S1: { pin: -1, key: 0, error: null },
	S2: { pin: -1, key: 0, error: null },
	L3: { pin: -1, key: 0, error: null },
	R3: { pin: -1, key: 0, error: null },
	A1: { pin: -1, key: 0, error: null },
	A2: { pin: -1, key: 0, error: null },
	A3: { pin: -1, key: 0, error: null },
	A4: { pin: -1, key: 0, error: null },
	E1: { pin: -1, key: 0, error: null },
	E2: { pin: -1, key: 0, error: null },
	E3: { pin: -1, key: 0, error: null },
	E4: { pin: -1, key: 0, error: null },
	E5: { pin: -1, key: 0, error: null },
	E6: { pin: -1, key: 0, error: null },
	E7: { pin: -1, key: 0, error: null },
	E8: { pin: -1, key: 0, error: null },
	E9: { pin: -1, key: 0, error: null },
	E10: { pin: -1, key: 0, error: null },
	E11: { pin: -1, key: 0, error: null },
	E12: { pin: -1, key: 0, error: null },
	Fn: { pin: -1, key: 0, error: null },
};

export const baseProfileOptions = {
	alternativePinMappings: [
		{
			Up: { pin: -1, key: 0, error: null },
			Down: { pin: -1, key: 0, error: null },
			Left: { pin: -1, key: 0, error: null },
			Right: { pin: -1, key: 0, error: null },
			B1: { pin: -1, key: 0, error: null },
			B2: { pin: -1, key: 0, error: null },
			B3: { pin: -1, key: 0, error: null },
			B4: { pin: -1, key: 0, error: null },
			L1: { pin: -1, key: 0, error: null },
			R1: { pin: -1, key: 0, error: null },
			L2: { pin: -1, key: 0, error: null },
			R2: { pin: -1, key: 0, error: null },
		},
		{
			Up: { pin: -1, key: 0, error: null },
			Down: { pin: -1, key: 0, error: null },
			Left: { pin: -1, key: 0, error: null },
			Right: { pin: -1, key: 0, error: null },
			B1: { pin: -1, key: 0, error: null },
			B2: { pin: -1, key: 0, error: null },
			B3: { pin: -1, key: 0, error: null },
			B4: { pin: -1, key: 0, error: null },
			L1: { pin: -1, key: 0, error: null },
			R1: { pin: -1, key: 0, error: null },
			L2: { pin: -1, key: 0, error: null },
			R2: { pin: -1, key: 0, error: null },
		},
		{
			Up: { pin: -1, key: 0, error: null },
			Down: { pin: -1, key: 0, error: null },
			Left: { pin: -1, key: 0, error: null },
			Right: { pin: -1, key: 0, error: null },
			B1: { pin: -1, key: 0, error: null },
			B2: { pin: -1, key: 0, error: null },
			B3: { pin: -1, key: 0, error: null },
			B4: { pin: -1, key: 0, error: null },
			L1: { pin: -1, key: 0, error: null },
			R1: { pin: -1, key: 0, error: null },
			L2: { pin: -1, key: 0, error: null },
			R2: { pin: -1, key: 0, error: null },
		},
	],
};

export const basePeripheralMapping = {
	peripheral: {
		i2c0: {
			enabled: 0,
			sda: -1,
			scl: -1,
			speed: 400000,
		},
		i2c1: {
			enabled: 0,
			sda: -1,
			scl: -1,
			speed: 400000,
		},
		spi0: {
			enabled: 0,
			rx: -1,
			cs: -1,
			sck: -1,
			tx: -1,
		},
		spi1: {
			enabled: 0,
			rx: -1,
			cs: -1,
			sck: -1,
			tx: -1,
		},
		usb0: {
			enabled: 0,
			dp: -1,
			dm: -1,
			enable5v: -1,
			order: 0,
			disablePulldowns: false,
		},
	},
};

export const baseWiiControls = {
	'nunchuk.analogStick.axisType': 1,
	'nunchuk.buttonC': 1,
	'nunchuk.buttonZ': 2,
	'classic.analogLeftStick.x.axisType': 1,
	'classic.analogLeftStick.y.axisType': 2,
	'classic.analogRightStick.x.axisType': 3,
	'classic.analogRightStick.y.axisType': 4,
	'classic.analogLeftTrigger.axisType': 7,
	'classic.analogRightTrigger.axisType': 8,
	'classic.buttonA': 2,
	'classic.buttonB': 1,
	'classic.buttonX': 8,
	'classic.buttonY': 4,
	'classic.buttonL': 64,
	'classic.buttonR': 128,
	'classic.buttonZL': 16,
	'classic.buttonZR': 32,
	'classic.buttonMinus': 256,
	'classic.buttonHome': 4096,
	'classic.buttonPlus': 512,
	'classic.buttonUp': 65536,
	'classic.buttonDown': 131072,
	'classic.buttonLeft': 262144,
	'classic.buttonRight': 524288,
	'guitar.analogStick.x.axisType': 1,
	'guitar.analogStick.y.axisType': 2,
	'guitar.analogWhammyBar.axisType': 14,
	'guitar.buttonOrange': 64,
	'guitar.buttonRed': 2,
	'guitar.buttonBlue': 4,
	'guitar.buttonGreen': 1,
	'guitar.buttonYellow': 8,
	'guitar.buttonPedal': 128,
	'guitar.buttonMinus': 256,
	'guitar.buttonPlus': 512,
	'guitar.buttonStrumUp': 65536,
	'guitar.buttonStrumDown': 131072,
	'drum.analogStick.x.axisType': 1,
	'drum.analogStick.y.axisType': 2,
	'drum.buttonOrange': 64,
	'drum.buttonRed': 2,
	'drum.buttonBlue': 8,
	'drum.buttonGreen': 1,
	'drum.buttonYellow': 4,
	'drum.buttonPedal': 128,
	'drum.buttonMinus': 256,
	'drum.buttonPlus': 512,
	'turntable.analogStick.x.axisType': 1,
	'turntable.analogStick.y.axisType': 2,
	'turntable.analogLeftTurntable.axisType': 13,
	'turntable.analogRightTurntable.axisType': 15,
	'turntable.analogFader.axisType': 7,
	'turntable.analogEffects.axisType': 8,
	'turntable.buttonLeftGreen': 262144,
	'turntable.buttonLeftRed': 65536,
	'turntable.buttonLeftBlue': 524288,
	'turntable.buttonRightGreen': 4,
	'turntable.buttonRightRed': 8,
	'turntable.buttonRightBlue': 2,
	'turntable.buttonEuphoria': 32,
	'turntable.buttonMinus': 256,
	'turntable.buttonPlus': 512,
	'taiko.buttonDonLeft': 262144,
	'taiko.buttonKatLeft': 64,
	'taiko.buttonDonRight': 1,
	'taiko.buttonKatRight': 128,
};

async function resetSettings() {
	return Http.get(`${baseUrl}/api/resetSettings`)
		.then((response) => response.data)
		.catch(console.error);
}

async function getDisplayOptions() {
	try {
		const response = await Http.get(`${baseUrl}/api/getDisplayOptions`);

		response.data.splashDuration = response.data.splashDuration / 1000; // milliseconds to seconds
		response.data.splashTextDuration = response.data.splashTextDuration / 1000; // milliseconds to seconds
		response.data.displaySaverTimeout =
			response.data.displaySaverTimeout / 60000; // milliseconds to minutes

		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function setDisplayOptions(options, isPreview) {
	let newOptions = sanitizeRequest(options);
	newOptions.enabled = parseInt(options.enabled);
	newOptions.invertDisplay = parseInt(options.invertDisplay);
	newOptions.buttonLayout = parseInt(options.buttonLayout);
	newOptions.buttonLayoutRight = parseInt(options.buttonLayoutRight);
	newOptions.splashMode = parseInt(options.splashMode);
	newOptions.splashDuration = parseInt(options.splashDuration) * 1000; // seconds to milliseconds
	newOptions.splashTextEnabled = parseInt(options.splashTextEnabled);
	newOptions.splashTextFirst = parseInt(options.splashTextFirst);
	newOptions.splashTextDuration = parseInt(options.splashTextDuration) * 1000; // seconds to milliseconds
	newOptions.splashTextLineCount = parseInt(options.splashTextLineCount);
	newOptions.displaySaverTimeout =
		parseInt(options.displaySaverTimeout) * 60000; // minutes to milliseconds
	newOptions.splashChoice = parseInt(options.splashChoice);

	delete newOptions.splashImage;
	const url = !isPreview
		? `${baseUrl}/api/setDisplayOptions`
		: `${baseUrl}/api/setPreviewDisplayOptions`;
	return Http.post(url, newOptions)
		.then((response) => response.data?.success !== false)
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getSplashImage() {
	try {
		const response = await Http.get(`${baseUrl}/api/getSplashImage`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function setSplashImage({ splashImage }) {
	return Http.post(`${baseUrl}/api/setSplashImage`, {
		splashImage: btoa(
			String.fromCharCode.apply(null, new Uint8Array(splashImage)),
		),
	})
		.then((response) => {
			return response.data;
		})
		.catch(console.error);
}

async function getGamepadOptions(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getGamepadOptions`);
		setLoading(false);
		return response.data;
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setGamepadOptions(options) {
	return Http.post(`${baseUrl}/api/setGamepadOptions`, sanitizeRequest(options))
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getLedOptions() {
	try {
		const response = await Http.get(`${baseUrl}/api/getLedOptions`);

		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function setLedOptions(options) {
	return Http.post(`${baseUrl}/api/setLedOptions`, sanitizeRequest(options))
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getButtonLayouts() {
	try {
		const response = await Http.get(`${baseUrl}/api/getButtonLayouts`);

		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function getButtonLayoutDefs() {
	try {
		const response = await Http.get(`${baseUrl}/api/getButtonLayoutDefs`);

		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function getAnimationOptions() {
	try {
		const { data } = await Http.get(`${baseUrl}/api/getAnimationProtoOptions`);
		return data;
	} catch (error) {
		console.log(error);
	}
}

async function setAnimationOptions(options) {
	return Http.post(`${baseUrl}/api/setAnimationProtoOptions`, options);
}

async function getPinMappings() {
	try {
		const { data } = await Http.get(`${baseUrl}/api/getPinMappings`);
		return data;
	} catch (error) {
		console.log(error);
	}
}

async function setPinMappings(mappings) {
	return Http.post(`${baseUrl}/api/setPinMappings`, mappings);
}

async function getProfileOptions() {
	try {
		const { data } = await Http.get(`${baseUrl}/api/getProfileOptions`);
		return data?.alternativePinMappings;
	} catch (error) {
		console.log(error);
	}
}

async function setProfileOptions(mappings) {
	return Http.post(`${baseUrl}/api/setProfileOptions`, {
		alternativePinMappings: mappings,
	});
}

async function getBootModeOptions() {
	return Http.get(`${baseUrl}/api/getBootModeOptions`);
}

async function setBootModeOptions(options) {
	return Http.post(`${baseUrl}/api/setBootModeOptions`, options);
}

// The keyboard interface's button mask uses the hotkey and macro button bits
const keyboardMaskBit = (button) =>
	BUTTON_MASKS_OPTIONS.find(({ label }) => label === button)?.value ?? 0;

const toButtonMappings = (keyCodes) =>
	Object.fromEntries(
		Object.entries(baseButtonMappings).map(([button, mapping]) => [
			button,
			{
				...mapping,
				key: parseInt(keyCodes?.[button]) || 0,
				masked: Boolean(keyCodes?.keyboardButtonMask & keyboardMaskBit(button)),
			},
		]),
	);

// A backup made before the mask has no masked flags and leaves the mask as it is
const toKeyCodes = (mappings) => {
	const keyCodes = Object.fromEntries(
		Object.entries(mappings).map(([button, { key }]) => [button, key]),
	);
	const flagged = Object.entries(mappings).filter(
		([, { masked }]) => masked !== undefined,
	);
	if (flagged.length)
		keyCodes.keyboardButtonMask =
			flagged.reduce(
				(mask, [button, { masked }]) =>
					masked ? mask | keyboardMaskBit(button) : mask,
				0,
			) >>> 0;
	return keyCodes;
};

async function getKeyMappings(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getKeyMappings`);
		setLoading(false);
		return toButtonMappings(response.data);
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setKeyMappings(mappings) {
	return Http.post(
		`${baseUrl}/api/setKeyMappings`,
		sanitizeRequest(toKeyCodes(mappings)),
	)
		.then(() => true)
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getProfileKeyMappings() {
	try {
		const { data } = await Http.get(`${baseUrl}/api/getProfileKeyMappings`);
		return (data?.profiles ?? []).map(toButtonMappings);
	} catch (error) {
		console.error(error);
		return [];
	}
}

async function setProfileKeyMappings(profiles) {
	return Http.post(`${baseUrl}/api/setProfileKeyMappings`, {
		profiles: profiles.map(toKeyCodes),
	})
		.then(() => true)
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getAddonsOptions(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getAddonsOptions`);
		const data = response.data;
		setLoading(false);

		// Merge saved keyMappings with defaults
		const keyboardHostMap = Object.entries(data.keyboardHostMap).reduce(
			(acc, [key, value]) => ({ ...acc, [key]: { ...acc[key], key: value } }),
			baseButtonMappings,
		);

		return { ...data, keyboardHostMap };
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setAddonsOptions(options) {
	if (options.keyboardHostMap) {
		let data = {};
		Object.keys(options.keyboardHostMap).map(
			(button) => (data[button] = options.keyboardHostMap[button].key),
		);
		options.keyboardHostMap = data;
	}

	return Http.post(`${baseUrl}/api/setAddonsOptions`, sanitizeRequest(options))
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getMacroAddonOptions(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getMacroAddonOptions`);
		const data = response.data;
		setLoading(false);

		return data;
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setMacroAddonOptions(options) {
	return Http.post(
		`${baseUrl}/api/setMacroAddonOptions`,
		sanitizeRequest(options),
	)
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function setPS4Options(options) {
	return Http.post(`${baseUrl}/api/setPS4Options`, options)
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getWiiControls(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getWiiControls`);
		setLoading(false);

		let mappings = { ...baseWiiControls, ...response.data };
		return mappings;
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setWiiControls(mappings) {
	console.dir(mappings);

	return Http.post(`${baseUrl}/api/setWiiControls`, sanitizeRequest(mappings))
		.then((response) => {
			return true;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getReactiveLEDs(setLoading) {
	setLoading(true);
	try {
		const response = await Http.get(`${baseUrl}/api/getReactiveLEDs`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function setReactiveLEDs(leds) {
	console.dir(leds);

	return Http.post(`${baseUrl}/api/setReactiveLEDs`, leds);
}

async function getPeripheralOptions(setLoading) {
	setLoading(true);
	try {
		const response = await Http.get(`${baseUrl}/api/getPeripheralOptions`);
		setLoading(false);

		let mappings = { ...basePeripheralMapping, ...response.data };
		return mappings;
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function setPeripheralOptions(mappings) {
	console.dir(mappings);

	return Http.post(
		`${baseUrl}/api/setPeripheralOptions`,
		sanitizeRequest(mappings),
	)
		.then((response) => {
			return !response.data.error;
		})
		.catch((err) => {
			console.error(err);
			return false;
		});
}

async function getUsedPins(setLoading) {
	setLoading(true);

	try {
		const response = await Http.get(`${baseUrl}/api/getUsedPins`);
		setLoading(false);
		return response.data;
	} catch (error) {
		setLoading(false);
		console.error(error);
	}
}

async function getExpansionPins() {
	try {
		const response = await Http.get(`${baseUrl}/api/getExpansionPins`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}
async function setLightsDataOptions(options) {
	return Http.post(`${baseUrl}/api/setLightsDataOptions`, options);
}

async function getLightsDataOptions() {
	try {
		const response = await Http.get(`${baseUrl}/api/getLightsDataOptions`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function getLightsDataPresets() {
	try {
		const response = await Http.get(`${baseUrl}/api/getLightsDataPresets`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}
async function getLightsPresets(profileIndex) {
	try {
		const response = await Http.get(
			`${baseUrl}/api/getLightsPresets/${profileIndex}`,
		);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}

async function setExpansionPins(mappings) {
	console.dir(mappings);

	return Http.post(`${baseUrl}/api/setExpansionPins`, mappings);
}

// POST function to get the ADC reading for one Hall Effect channel
async function getHETriggerVoltage(settings) {
	return Http.post(`${baseUrl}/api/getHETriggerVoltage`, settings);
}

// GET the ADC reading for every scanned Hall Effect trigger (-1 when not scanned)
async function getHETriggerVoltages() {
	return Http.get(`${baseUrl}/api/getHETriggerVoltages`);
}

// POST function to set our channels, select, and ADC pin
async function setHETriggerOptions(settings) {
	return Http.post(`${baseUrl}/api/setHETriggerOptions`, settings);
}

async function getHETriggerCalibrations() {
	try {
		const response = await Http.get(`${baseUrl}/api/getHETriggerCalibrations`);
		return response.data;
	} catch (error) {
		console.error(error);
	}
}

// POST to set all Hall Effect Trigger Calibrations
async function setHETriggerCalibrations(triggers) {
	console.dir(triggers);

	return Http.post(`${baseUrl}/api/setHETriggerCalibrations`, triggers);
}

async function getHeldPins(abortSignal) {
	try {
		const response = await Http.get(`${baseUrl}/api/getHeldPins`, {
			signal: abortSignal,
		});
		return response.data;
	} catch (error) {
		if (error?.name === 'AbortError') return { canceled: true };
		else console.error(error);
	}
}

async function abortGetHeldPins() {
	try {
		await Http.get(`${baseUrl}/api/abortGetHeldPins`);
	} catch (error) {
		// Expected to fail
	}
}

async function getBoardDefinition() {
	try {
		const response = await Http.get(`${baseUrl}/api/getBoardDefinition`);
		return response.data.pico;
	} catch (error) {
		console.error(error);
	}
}

async function reboot(bootMode) {
	return Http.post(`${baseUrl}/api/reboot`, { bootMode })
		.then((response) => response.data)
		.catch(console.error);
}

function sanitizeRequest(request) {
	const newRequest = { ...request };
	delete newRequest.usedPins;
	return newRequest;
}

async function setAnimationButtonTestMode(options) {
	try {
		await Http.post(`${baseUrl}/api/setAnimationButtonTestMode`, options);
	} catch (error) {
		console.error(error);
	}
}
async function setAnimationButtonTestState(options) {
	try {
		await Http.post(`${baseUrl}/api/setAnimationButtonTestState`, options);
	} catch (error) {
		console.error(error);
	}
}
async function setAnimationButtonTestLights(options) {
	try {
		await Http.post(`${baseUrl}/api/setAnimationButtonTestLights`, options);
	} catch (error) {
		console.error(error);
	}
}
async function clearAnimationButtonTestMode(options) {
	try {
		await Http.post(`${baseUrl}/api/clearAnimationButtonTestMode`, options);
	} catch (error) {
		console.error(error);
	}
}

async function getAmiiboSlots() {
	try {
		const response = await Http.get(`${baseUrl}/api/getAmiiboSlots`);
		return response.data?.slots;
	} catch (error) {
		console.error(error);
	}
}

async function setAmiiboSlot({ slot, name, data }) {
	return Http.post(`${baseUrl}/api/setAmiiboSlot`, { slot, name, data })
		.then((response) => response.data?.success)
		.catch(console.error);
}

async function setAmiiboSlotOptions({ slot, randomizeSerial }) {
	try {
		const response = await Http.post(`${baseUrl}/api/setAmiiboSlotOptions`, {
			slot,
			randomizeSerial,
		});
		return response.data?.success === true;
	} catch {
		return false;
	}
}

async function clearAmiiboSlot(slot) {
	return Http.post(`${baseUrl}/api/clearAmiiboSlot`, { slot })
		.then((response) => response.data?.success)
		.catch(console.error);
}

// Never log upload errors: HTTP error objects may contain the key payload.
async function getAmiiboKeys() {
	try {
		const response = await Http.get(`${baseUrl}/api/getAmiiboKeys`);
		return response.data;
	} catch {
		return undefined;
	}
}

async function setAmiiboKey({ type, data }) {
	try {
		const response = await Http.post(`${baseUrl}/api/setAmiiboKey`, {
			type,
			data,
		});
		return response.data?.success === true;
	} catch {
		return false;
	}
}

async function clearAmiiboKeys() {
	try {
		const response = await Http.post(`${baseUrl}/api/clearAmiiboKeys`, {});
		return response.data?.success === true;
	} catch {
		return false;
	}
}

async function getNFCReaderStatus() {
	try {
		const response = await Http.get(`${baseUrl}/api/getNFCReaderStatus`);
		return response.data;
	} catch {
		return undefined;
	}
}

async function getNFCReaderOptions() {
	try {
		const response = await Http.get(`${baseUrl}/api/getNFCReaderOptions`);
		return response.data;
	} catch {
		return undefined;
	}
}

async function setNFCReaderOptions(options) {
	try {
		const response = await Http.post(
			`${baseUrl}/api/setNFCReaderOptions`,
			options,
		);
		return response.data?.success === true;
	} catch {
		return false;
	}
}

export default {
	resetSettings,
	getAnimationOptions,
	setAnimationOptions,
	getDisplayOptions,
	setDisplayOptions,
	getLedOptions,
	setLedOptions,
	getGamepadOptions,
	setGamepadOptions,
	getPinMappings,
	setPinMappings,
	getBootModeOptions,
	setBootModeOptions,
	getProfileOptions,
	setProfileOptions,
	getKeyMappings,
	setKeyMappings,
	getProfileKeyMappings,
	setProfileKeyMappings,
	getAddonsOptions,
	setAddonsOptions,
	getMacroAddonOptions,
	setMacroAddonOptions,
	setPS4Options,
	getWiiControls,
	setWiiControls,
	getPeripheralOptions,
	setPeripheralOptions,
	setLightsDataOptions,
	getLightsDataOptions,
	getLightsDataPresets,
	getLightsPresets,
	getExpansionPins,
	setExpansionPins,
	getHETriggerVoltage,
	getHETriggerVoltages,
	setHETriggerCalibrations,
	getHETriggerCalibrations,
	setHETriggerOptions,
	getReactiveLEDs,
	getAmiiboKeys,
	setAmiiboKey,
	clearAmiiboKeys,
	getAmiiboSlots,
	setAmiiboSlot,
	setAmiiboSlotOptions,
	clearAmiiboSlot,
	getNFCReaderStatus,
	getNFCReaderOptions,
	setNFCReaderOptions,
	setReactiveLEDs,
	getButtonLayouts,
	getButtonLayoutDefs,
	getSplashImage,
	setSplashImage,
	setAnimationButtonTestMode,
	setAnimationButtonTestState,
	setAnimationButtonTestLights,
	clearAnimationButtonTestMode,
	getUsedPins,
	getHeldPins,
	abortGetHeldPins,
	getBoardDefinition,
	reboot,
};
