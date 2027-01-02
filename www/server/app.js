/**
 * GP2040-CE Configurator Development Server
 */

import express from 'express';
import cors from 'cors';
import mapValues from 'lodash/mapValues.js';
import { readFileSync } from 'fs';
import path from 'path';
import { fileURLToPath } from 'url';
import { DEFAULT_KEYBOARD_MAPPING } from '../src/Data/Keyboard.js';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const port = process.env.PORT || 8080;

const app = express();
app.use(cors());
app.use(express.json());
app.use((req, res, next) => {
	console.log('Request:', req.method, req.url);
	next();
});

app.get('/api/getBoardDefinition', (req, res) => {
	return res.send(
		readFileSync(path.resolve(__dirname, '../src/Data/Boards.json'), 'utf8'),
	);
});

const { pico: picoController } = JSON.parse(
	readFileSync(path.resolve(__dirname, '../src/Data/Boards.json'), 'utf8'),
);

const BoardLights = [
	{
		name: 'TestPad/Config A12',
		lightData: {
			Lights: [
				{
					firstLedIndex: 0,
					numLedsOnLight: 1,
					xCoord: 0,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 5,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 1,
					numLedsOnLight: 1,
					xCoord: 2,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 3,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 2,
					numLedsOnLight: 1,
					xCoord: 4,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 4,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 3,
					numLedsOnLight: 1,
					xCoord: 5,
					yCoord: 7,
					GPIOPinOrNonButtonIndex: 2,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 4,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 10,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 5,
					numLedsOnLight: 1,
					xCoord: 8,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 11,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 6,
					numLedsOnLight: 1,
					xCoord: 10,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 12,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 7,
					numLedsOnLight: 1,
					xCoord: 12,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 13,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 8,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 4,
					GPIOPinOrNonButtonIndex: 6,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 9,
					numLedsOnLight: 1,
					xCoord: 8,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 7,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 10,
					numLedsOnLight: 1,
					xCoord: 10,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 8,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 11,
					numLedsOnLight: 1,
					xCoord: 12,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 9,
					lightType: 0,
					inputSource: 0,
				},
			],
		},
	},
	{
		name: 'TestPad/Config B16',
		lightData: {
			Lights: [
				{
					firstLedIndex: 0,
					numLedsOnLight: 1,
					xCoord: 0,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 5,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 1,
					numLedsOnLight: 1,
					xCoord: 2,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 3,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 2,
					numLedsOnLight: 1,
					xCoord: 4,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 4,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 3,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 7,
					GPIOPinOrNonButtonIndex: 2,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 4,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 2,
					GPIOPinOrNonButtonIndex: 10,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 5,
					numLedsOnLight: 1,
					xCoord: 8,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 11,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 6,
					numLedsOnLight: 1,
					xCoord: 10,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 12,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 7,
					numLedsOnLight: 1,
					xCoord: 12,
					yCoord: 1,
					GPIOPinOrNonButtonIndex: 13,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 8,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 4,
					GPIOPinOrNonButtonIndex: 6,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 9,
					numLedsOnLight: 1,
					xCoord: 8,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 7,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 10,
					numLedsOnLight: 1,
					xCoord: 10,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 8,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 11,
					numLedsOnLight: 1,
					xCoord: 12,
					yCoord: 3,
					GPIOPinOrNonButtonIndex: 9,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 12,
					numLedsOnLight: 1,
					xCoord: 3,
					yCoord: 0,
					GPIOPinOrNonButtonIndex: 27,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 13,
					numLedsOnLight: 1,
					xCoord: 6,
					yCoord: 0,
					GPIOPinOrNonButtonIndex: 18,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 14,
					numLedsOnLight: 1,
					xCoord: 8,
					yCoord: 5,
					GPIOPinOrNonButtonIndex: 19,
					lightType: 0,
					inputSource: 0,
				},
				{
					firstLedIndex: 15,
					numLedsOnLight: 1,
					xCoord: 3,
					yCoord: 6,
					GPIOPinOrNonButtonIndex: 26,
					lightType: 0,
					inputSource: 0,
				},
			],
		},
	},
];

// Structure pin mappings to include masks and profile label
const createPinMappings = ({ profileLabel = 'Profile', enabled = true }) => {
	let pinMappings = {
		profileLabel,
		enabled,
		pinInversionEnabled: false,
		invertedPins: [],
		socdModeOverride: false,
		socdMode: 1,
	};

	for (const [key, value] of Object.entries(picoController.usedPins)) {
		pinMappings[key] = {
			action: value,
			customButtonMask: 0,
			customDpadMask: 0,
		};
	}
	return pinMappings;
};

app.get('/api/getUsedPins', (req, res) => {
	return res.send({ usedPins: Object.values(picoController.usedPins) });
});

app.get('/api/resetSettings', (req, res) => {
	return res.send({ success: true });
});

app.get('/api/getDisplayOptions', (req, res) => {
	const data = {
		enabled: 1,
		flipDisplay: 0,
		invertDisplay: 1,
		buttonLayout: 0,
		buttonLayoutRight: 3,
		buttonLayoutOrientation: 0,
		splashMode: 3,
		splashChoice: 0,
		splashDuration: 0,
		splashTextEnabled: 1,
		splashTextFirst: 0,
		splashTextDuration: 3000,
		splashTextLineCount: 2,
		splashTextLine1: 'GP2040-CE|PROTO',
		splashTextLine2: 'EXAMPLE',
		splashTextLine3: '',
		displaySaverTimeout: 0,
		displaySaverMode: 0,
		turnOffWhenSuspended: 0,
		inputMode: 1,
		turboMode: 1,
		dpadMode: 1,
		socdMode: 1,
		macroMode: 1,
		profileMode: 0,
		inputHistoryEnabled: 0,
		inputHistoryLength: 21,
		inputHistoryCol: 0,
		inputHistoryRow: 7,
		displayContrast: 255,
		customLayoutA: '',
		customLayoutB: '',
	};
	console.log('data', data);
	return res.send(data);
});

app.get('/api/getSplashImage', (req, res) => {
	const data = {
		splashImage: Array(16 * 64).fill(255),
	};
	console.log('data', data);
	return res.send(data);
});

app.get('/api/getAnimationProtoOptions', (req, res) => {
	return res.send({
		AnimationOptions: {
			brightness: 5,
			idletimeout: 0,
			baseProfileIndex: 0,
			customColors: [255],
			profiles: [
				{
					bEnabled: 1,
					baseNonPressedEffect: 1,
					basePressedEffect: 0,
					buttonPressHoldTimeInMs: 500,
					buttonPressFadeOutTimeInMs: 500,
					nonPressedSpecialColor: 0xffff00,
					bUseCaseLightsInPressedAnimations: 0,
					baseCaseEffect: 0,
					pressedSpecialColor: 0,
					caseSpecialColor: 0,
					baseCycleTime: 0,
					basePressedCycleTime: 0,
					baseCaseCycleTime: 0,
					bNonPressedSpecialColorIsRainbow: 0,
					bPressedSpecialColorIsRainbow: 0,
					nonButtonStaticColors: [
						1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
						1,
					],
					bCaseSpecialColorIsRainbow: 0,
					nonPressedContextParam: 0,
					pressedContextParam: 0,
					caseContextParam: 0,
					notPressedStaticColors: [
						2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
						2, 2, 2, 2, 2, 2, 2, 2, 2,
					],
					pressedStaticColors: [
						4, 6, 10, 12, 4, 6, 10, 12, 4, 6, 10, 12, 4, 6, 10, 12, 4, 6, 10,
						12, 4, 6, 10, 12, 4, 6, 10, 12, 4, 6, 10, 12,
					],
					extNotPressedStaticColors: Array(32).fill(2),
					extPressedStaticColors: Array(32).fill(4),
				},
				{
					bEnabled: 1,
					baseNonPressedEffect: 0,
					basePressedEffect: 3,
					buttonPressHoldTimeInMs: 500,
					buttonPressFadeOutTimeInMs: 500,
					nonPressedSpecialColor: 255,
					bUseCaseLightsInPressedAnimations: 1,
					baseCaseEffect: 0,
					baseCycleTime: 0,
					basePressedCycleTime: 0,
					baseCaseCycleTime: 0,
					pressedSpecialColor: 0x80ff00,
					caseSpecialColor: 0x80ff00,
					bNonPressedSpecialColorIsRainbow: 0,
					bPressedSpecialColorIsRainbow: 0,
					nonButtonStaticColors: [
						3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
						3,
					],
					bCaseSpecialColorIsRainbow: 0,
					nonPressedContextParam: 0,
					pressedContextParam: 0,
					caseContextParam: 0,
					notPressedStaticColors: [
						6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
						6, 6, 6, 6, 6, 6, 6, 6, 6,
					],
					pressedStaticColors: [
						2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
						2, 2, 2, 2, 2, 2, 2, 2, 2,
					],
					extNotPressedStaticColors: Array(32).fill(2),
					extPressedStaticColors: Array(32).fill(4),
				},
			],
		},
	});
});

app.get('/api/getGamepadOptions', (req, res) => {
	return res.send({
		advancedSOCDEnabled: 1,
		advancedSOCD1Enabled: 1,
		advancedSOCD1UpDown: 0,
		advancedSOCD1LeftRight: 0,
		advancedSOCD1Name: '',
		advancedSOCD2Enabled: 1,
		advancedSOCD2UpDown: 0,
		advancedSOCD2LeftRight: 0,
		advancedSOCD2Name: '',
		advancedSOCD3Enabled: 1,
		advancedSOCD3UpDown: 0,
		advancedSOCD3LeftRight: 0,
		advancedSOCD3Name: '',
		advancedSOCD4Enabled: 1,
		advancedSOCD4UpDown: 0,
		advancedSOCD4LeftRight: 0,
		advancedSOCD4Name: '',
		dpadMode: 0,
		inputMode: 4,
		inputDeviceType: 0,
		socdMode: 2,
		switchTpShareForDs4: 0,
		forcedSetupMode: 0,
		lockHotkeys: 0,
		fourWayMode: 0,
		fnButtonPin: -1,
		profileNumber: 2,
		debounceDelay: 5,
		inputModeB1: 1,
		inputModeB2: 0,
		inputModeB3: 2,
		inputModeB4: 4,
		inputModeL1: -1,
		inputModeL2: -1,
		inputModeR1: -1,
		inputModeR2: 3,
		ps4AuthType: 0,
		ps5AuthType: 0,
		xinputAuthType: 0,
		ps4ControllerIDMode: 0,
		switchProControllerType: 0,
		switchProColorPreset: 0,
		switchProBodyColor: 0x333333,
		switchProButtonsColor: 0xffffff,
		switchProLeftGripColor: 0xec008c,
		switchProRightGripColor: 0x00ff00,
		switchProJoyConColorPreset: 0,
		switchProJoyConLeftBodyColor: 0x0ab9e6,
		switchProJoyConLeftButtonsColor: 0x0f0f0f,
		switchProJoyConRightBodyColor: 0xff3c28,
		switchProJoyConRightButtonsColor: 0x0f0f0f,
		switch2ProIdentity: 0,
		switch2ProColorPreset: 0,
		switch2ProBodyColor: 0x232323,
		switch2ProButtonsColor: 0xa0a0a0,
		switch2ProHighlightColor: 0xe6e6e6,
		switch2ProGripColor: 0x323232,
		switch2ProLeftShoulderColor: 0xe6e6e6,
		switch2ProRightShoulderColor: 0xe6e6e6,
		switch2ProStickColor: 0x232323,
		switch2ProLeftRingColor: 0xe6e6e6,
		switch2ProRightRingColor: 0xe6e6e6,
		switch2ProJoyCon2ColorPreset: 0,
		switch2ProJoyCon2LeftBodyColor: 0x323232,
		switch2ProJoyCon2LeftButtonsColor: 0xaaaaaa,
		switch2ProJoyCon2LeftAccentColor: 0x9be1e6,
		switch2ProJoyCon2LeftStickColor: 0x323232,
		switch2ProJoyCon2RightBodyColor: 0x323232,
		switch2ProJoyCon2RightButtonsColor: 0xaaaaaa,
		switch2ProJoyCon2RightAccentColor: 0xff8c5f,
		switch2ProJoyCon2RightStickColor: 0x323232,
		genericDpadMode: 0,
		usbDescOverride: 0,
		usbDescProduct: 'GP2040-CE (Custom)',
		usbDescManufacturer: 'Open Stick Community',
		usbDescVersion: '1.0',
		usbOverrideID: 0,
		usbVendorID: '10C4',
		usbProductID: '82C0',
		miniMenuGamepadInput: 1,
		keyboardInterfaceEnabled: 0,
		keyboardInterfaceXInputMode: 2,
		hotkey01: {
			auxMask: 32768,
			buttonsMask: 66304,
			action: 4,
		},
		hotkey02: {
			auxMask: 0,
			buttonsMask: 131840,
			action: 1,
		},
		hotkey03: {
			auxMask: 0,
			buttonsMask: 262912,
			action: 2,
		},
		hotkey04: {
			auxMask: 0,
			buttonsMask: 525056,
			action: 3,
		},
		hotkey05: {
			auxMask: 0,
			buttonsMask: 70144,
			action: 6,
		},
		hotkey06: {
			auxMask: 0,
			buttonsMask: 135680,
			action: 7,
		},
		hotkey07: {
			auxMask: 0,
			buttonsMask: 266752,
			action: 8,
		},
		hotkey08: {
			auxMask: 0,
			buttonsMask: 528896,
			action: 10,
		},
		hotkey09: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey10: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey11: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey12: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey13: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey14: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey15: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
		hotkey16: {
			auxMask: 0,
			buttonsMask: 0,
			action: 0,
		},
	});
});

app.get('/api/getLedOptions', (req, res) => {
	return res.send({
		dataPin: 22,
		ledFormat: 0,
		turnOffWhenSuspended: 0,
		brightnessMaximum: 50,
		pledType: 1,
		pledPin1: 12,
		pledPin2: 13,
		pledPin3: 14,
		pledPin4: 15,
	});
});

app.get('/api/getPinMappings', (req, res) => {
	return res.send(createPinMappings({ profileLabel: 'Profile 1' }));
});

// The keyboard interface's default button mask is E1-E12
const createKeyMappings = () => ({
	...mapValues(DEFAULT_KEYBOARD_MAPPING),
	keyboardButtonMask: 0xfff00000,
});

app.get('/api/getKeyMappings', (req, res) => res.send(createKeyMappings()));

app.get('/api/getProfileKeyMappings', (req, res) =>
	res.send({
		profiles: [createKeyMappings(), createKeyMappings()],
	}),
);

app.get('/api/getPeripheralOptions', (req, res) => {
	return res.send({
		peripheral: {
			i2c0: {
				enabled: 1,
				sda: 0,
				scl: 1,
				speed: 400000,
			},
			i2c1: {
				enabled: 0,
				sda: -1,
				scl: -1,
				speed: 400000,
			},
			spi0: {
				enabled: 1,
				rx: 16,
				cs: 17,
				sck: 18,
				tx: 19,
			},
			spi1: {
				enabled: 0,
				rx: -1,
				cs: -1,
				sck: -1,
				tx: -1,
			},
			usb0: {
				enabled: 1,
				dp: 28,
				enable5v: -1,
				order: 0,
				disablePulldowns: false,
			},
		},
	});
});

app.get('/api/getWiiControls', (req, res) =>
	res.send({
		'nunchuk.analogStick.x.axisType': 1,
		'nunchuk.analogStick.y.axisType': 2,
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
	}),
);

app.get('/api/getProfileOptions', (req, res) => {
	return res.send({
		alternativePinMappings: [
			createPinMappings({ profileLabel: 'Profile 2' }),
			createPinMappings({ profileLabel: 'Profile 3', enabled: false }),
		],
	});
});

app.get('/api/getAddonsOptions', (req, res) => {
	return res.send({
		turboPinLED: -1,
		sliderModeZero: 0,
		turboShotCount: 20,
		reversePin: -1,
		reversePinLED: -1,
		reverseActionUp: 1,
		reverseActionDown: 1,
		reverseActionLeft: 1,
		reverseActionRight: 1,
		onBoardLedMode: 0,
		dualDirDpadMode: 0,
		dualDirCombineMode: 0,
		dualDirFourWayMode: 0,
		tilt1Pin: -1,
		factorTilt1LeftX: 0,
		factorTilt1LeftY: 0,
		factorTilt1RightX: 0,
		factorTilt1RightY: 0,
		tilt2Pin: -1,
		factorTilt2LeftX: 0,
		factorTilt2LeftY: 0,
		factorTilt2RightX: 0,
		factorTilt2RightY: 0,
		tiltLeftAnalogUpPin: -1,
		tiltLeftAnalogDownPin: -1,
		tiltLeftAnalogLeftPin: -1,
		tiltLeftAnalogRightPin: -1,
		tiltRightAnalogUpPin: -1,
		tiltRightAnalogDownPin: -1,
		tiltRightAnalogLeftPin: -1,
		tiltRightAnalogRightPin: -1,
		tiltSOCDMode: 0,
		analogAdc1PinX: -1,
		analogAdc1PinY: -1,
		analogAdc1Mode: 1,
		analogAdc1Invert: 0,
		analogAdc2PinX: -1,
		analogAdc2PinY: -1,
		analogAdc2Mode: 2,
		analogAdc2Invert: 0,
		forced_circularity: 0,
		forced_circularity2: 0,
		inner_deadzone: 5,
		inner_deadzone2: 5,
		outer_deadzone: 95,
		outer_deadzone2: 95,
		auto_calibrate: 0,
		auto_calibrate2: 0,
		analog_smoothing: 0,
		analog_smoothing2: 0,
		smoothing_factor: 5,
		smoothing_factor2: 5,
		analog_error: 1000,
		analog_error2: 1000,
		bootselButtonMap: 0,
		buzzerPin: -1,
		buzzerEnablePin: -1,
		buzzerVolume: 100,
		songPattern: '',
		drv8833RumbleLeftMotorPin: -1,
		drv8833RumbleRightMotorPin: -1,
		drv8833RumbleMotorSleepPin: -1,
		drv8833RumblePWMFrequency: 10000,
		drv8833RumbleDutyMin: 0,
		drv8833RumbleDutyMax: 100,
		focusModePin: -1,
		focusModeButtonLockMask: 0,
		focusModeButtonLockEnabled: 0,
		shmupMode: 0,
		turboHoldToClear: 0,
		turboHoldToClearTime: 5,
		turboToggle1Pin: -1,
		turboToggle1ButtonMask: 0,
		turboToggle2Pin: -1,
		turboToggle2ButtonMask: 0,
		turboToggle3Pin: -1,
		turboToggle3ButtonMask: 0,
		turboToggle4Pin: -1,
		turboToggle4ButtonMask: 0,
		turboToggle5Pin: -1,
		turboToggle5ButtonMask: 0,
		turboToggle6Pin: -1,
		turboToggle6ButtonMask: 0,
		turboToggle7Pin: -1,
		turboToggle7ButtonMask: 0,
		turboToggle8Pin: -1,
		turboToggle8ButtonMask: 0,
		shmupMixMode: 0,
		shmupAlwaysOn1: 0,
		shmupAlwaysOn2: 0,
		shmupAlwaysOn3: 0,
		shmupAlwaysOn4: 0,
		pinShmupBtn1: -1,
		pinShmupBtn2: -1,
		pinShmupBtn3: -1,
		pinShmupBtn4: -1,
		shmupBtnMask1: 0,
		shmupBtnMask2: 0,
		shmupBtnMask3: 0,
		shmupBtnMask4: 0,
		pinShmupDial: -1,
		turboLedType: 1,
		snesPadClockPin: -1,
		snesPadLatchPin: -1,
		snesPadDataPin: -1,
		keyboardHostMap: DEFAULT_KEYBOARD_MAPPING,
		keyboardHostMouseLeft: 0,
		keyboardHostMouseMiddle: 0,
		keyboardHostMouseRight: 0,
		keyboardHostMouseSensitivity: 50,
		keyboardHostMouseMovement: 0,
		keyboardHostBootDelayEnabled: 0,
		keyboardHostBootDelayMs: 1000,
		AnalogInputEnabled: 1,
		BoardLedAddonEnabled: 1,
		AbsoluteAnalogAddonEnabled: 1,
		absoluteAnalog1Enabled: 0,
		absoluteAnalog1Stick: 0,
		absoluteAnalog1X: 0,
		absoluteAnalog1Y: 0,
		absoluteAnalog2Enabled: 0,
		absoluteAnalog2Stick: 0,
		absoluteAnalog2X: 0,
		absoluteAnalog2Y: 0,
		absoluteAnalog3Enabled: 0,
		absoluteAnalog3Stick: 0,
		absoluteAnalog3X: 0,
		absoluteAnalog3Y: 0,
		absoluteAnalog4Enabled: 0,
		absoluteAnalog4Stick: 0,
		absoluteAnalog4X: 0,
		absoluteAnalog4Y: 0,
		absoluteAnalog5Enabled: 0,
		absoluteAnalog5Stick: 0,
		absoluteAnalog5X: 0,
		absoluteAnalog5Y: 0,
		absoluteAnalog6Enabled: 0,
		absoluteAnalog6Stick: 0,
		absoluteAnalog6X: 0,
		absoluteAnalog6Y: 0,
		absoluteAnalog7Enabled: 0,
		absoluteAnalog7Stick: 0,
		absoluteAnalog7X: 0,
		absoluteAnalog7Y: 0,
		absoluteAnalog8Enabled: 0,
		absoluteAnalog8Stick: 0,
		absoluteAnalog8X: 0,
		absoluteAnalog8Y: 0,
		absoluteAnalog9Enabled: 0,
		absoluteAnalog9Stick: 0,
		absoluteAnalog9X: 0,
		absoluteAnalog9Y: 0,
		FocusModeAddonEnabled: 1,
		focusModeMacroLockEnabled: 0,
		HostLightingAddonEnabled: 0,
		hostLightingXInputMode: 2,
		hostLightingAllowKeyboardMappingChanges: 0,
		LightingReportAddonEnabled: 0,
		lightingReportXInputMode: 2,
		BuzzerSpeakerAddonEnabled: 1,
		BootselButtonAddonEnabled: 1,
		DualDirectionalInputEnabled: 1,
		TiltInputEnabled: 1,
		I2CAnalog1219InputEnabled: 1,
		KeyboardHostAddonEnabled: 1,
		PlayerNumAddonEnabled: 1,
		ReverseInputEnabled: 1,
		TurboInputEnabled: 1,
		WiiExtensionAddonEnabled: 1,
		SNESpadAddonEnabled: 1,
		Analog1256Enabled: 1,
		analog1256Block: 0,
		analog1256CsPin: -1,
		analog1256DrdyPin: -1,
		analog1256AnalogMax: 33,
		analog1256EnableTriggers: 0,
		encoderOneEnabled: 0,
		encoderOnePinA: -1,
		encoderOnePinB: -1,
		encoderOneMode: 0,
		encoderOnePPR: 24,
		encoderOneResetAfter: 0,
		encoderOneAllowWrapAround: 0,
		encoderOneMultiplier: 1,
		encoderTwoEnabled: 0,
		encoderTwoPinA: -1,
		encoderTwoPinB: -1,
		encoderTwoMode: 0,
		encoderTwoPPR: 24,
		encoderTwoResetAfter: 0,
		encoderTwoAllowWrapAround: 0,
		encoderTwoMultiplier: 1,
		muxChannels: 8,
		muxADCPin0: 26,
		muxADCPin1: 27,
		muxADCPin2: 28,
		muxADCPin3: -1,
		muxSelectPin0: 0,
		muxSelectPin1: 1,
		muxSelectPin2: 2,
		muxSelectPin3: -1,
		heTriggerSmoothing: 0,
		heTriggerSmoothingFactor: 5,
		heTriggerSwitchTravel: 0,
		RotaryAddonEnabled: 1,
		PCF8575AddonEnabled: 1,
		DRV8833RumbleAddonEnabled: 1,
		ReactiveLEDAddonEnabled: 1,
		AmiiboAddonEnabled: 1,
		NFCReaderAddonEnabled: 1,
		GamepadUSBHostAddonEnabled: 1,
		tg16PadOePin: -1,
		tg16PadSelectPin: -1,
		tg16PadDataPin0: -1,
		tg16PadDataPin1: -1,
		tg16PadDataPin2: -1,
		tg16PadDataPin3: -1,
		TG16padAddonEnabled: 1,
		HETriggerEnabled: 1,
		usedPins: Object.values(picoController.usedPins),
	});
});

app.get('/api/getLightsDataOptions', (req, res) => {
	return res.send({
		LightData: BoardLights[0].lightData,
	});
});

app.get('/api/getLightsDataPresets', (req, res) => {
	return res.send(BoardLights);
});

// Hardcode presets for testing
app.get('/api/getLightsPresets/0', (req, res) => {
	return res.send(BoardLights[0]);
});
app.get('/api/getLightsPresets/1', (req, res) => {
	return res.send(BoardLights[1]);
});
app.get('/api/getLightsPresets/2', (req, res) => res.send({}));
app.get('/api/getLightsPresets/3', (req, res) => res.send({}));
app.get('/api/getLightsPresets/4', (req, res) => res.send({}));
app.get('/api/getLightsPresets/5', (req, res) => res.send({}));
app.get('/api/getLightsPresets/6', (req, res) => res.send({}));
app.get('/api/getLightsPresets/7', (req, res) => res.send({}));

app.get('/api/getExpansionPins', (req, res) => {
	return res.send({
		pins: {
			pcf8575: [
				{
					pin00: { option: 2, direction: 0 },
					pin01: { option: -10, direction: 0 },
					pin02: { option: -10, direction: 0 },
					pin03: { option: -10, direction: 0 },
					pin04: { option: -10, direction: 0 },
					pin05: { option: -10, direction: 0 },
					pin06: { option: -10, direction: 0 },
					pin07: { option: -10, direction: 0 },
					pin08: { option: -10, direction: 0 },
					pin09: { option: -10, direction: 0 },
					pin10: { option: -10, direction: 0 },
					pin11: { option: -10, direction: 0 },
					pin12: { option: -10, direction: 0 },
					pin13: { option: -10, direction: 0 },
					pin14: { option: -10, direction: 0 },
					pin15: { option: -10, direction: 0 },
				},
			],
		},
	});
});

app.get('/api/getHETriggerCalibrations', (req, res) => {
	var triggers = [];
	triggers.push(
		{
			action: 2,
			idle: 120,
			pressed: 3500,
			active: 1500,
			is_polarized: false,
			noise: 30,
			rapidTrigger: false,
			rtPressSensitivity: 100,
			rtReleaseSensitivity: 150,
			rtSeparateSensitivity: false,
			rtContinuous: false,
		},
		{
			action: 3,
			idle: 3500,
			pressed: 120,
			active: 1500,
			is_polarized: true,
			noise: 30,
			rapidTrigger: false,
			rtPressSensitivity: 100,
			rtReleaseSensitivity: 150,
			rtSeparateSensitivity: false,
			rtContinuous: false,
		},
		{
			action: 4,
			idle: 120,
			pressed: 3500,
			active: 1500,
			is_polarized: false,
			noise: 30,
			rapidTrigger: true,
			rtPressSensitivity: 100,
			rtReleaseSensitivity: 150,
			rtSeparateSensitivity: true,
			rtContinuous: false,
		},
		{
			action: 5,
			idle: 3500,
			pressed: 120,
			active: 2000,
			is_polarized: true,
			noise: 30,
			rapidTrigger: true,
			rtPressSensitivity: 100,
			rtReleaseSensitivity: 150,
			rtSeparateSensitivity: true,
			rtContinuous: false,
		},
	);
	for (var i = 4; i < 32; i++) {
		triggers.push({
			action: -10,
			idle: 100,
			active: 2000,
			pressed: 3500,
			is_polarized: false,
			noise: 30,
			rapidTrigger: false,
			rtPressSensitivity: 100,
			rtReleaseSensitivity: 150,
			rtSeparateSensitivity: false,
			rtContinuous: false,
		});
	}
	return res.send({ triggers });
});

app.get('/api/getMacroAddonOptions', (req, res) => {
	return res.send({
		macroList: [
			{
				enabled: 1,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: 'Shoryuken',
				macroInputs: [
					{ buttonMask: 1 << 19, duration: 16666, waitDuration: 0 },
					{ buttonMask: 1 << 17, duration: 16666, waitDuration: 0 },
					{
						buttonMask: (1 << 17) | (1 << 19) | (1 << 3),
						duration: 16666,
						waitDuration: 0,
					},
				],
			},
			{
				enabled: 0,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: '',
				macroInputs: [],
			},
			{
				enabled: 0,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: '',
				macroInputs: [],
			},
			{
				enabled: 0,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: '',
				macroInputs: [],
			},
			{
				enabled: 0,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: '',
				macroInputs: [],
			},
			{
				enabled: 0,
				exclusive: 1,
				interruptible: 1,
				showFrames: 1,
				macroType: 1,
				useMacroTriggerButton: 0,
				macroTriggerButton: 0,
				macroLabel: '',
				macroInputs: [],
			},
		],
		macroBoardLedEnabled: 1,
	});
});

app.get('/api/getFirmwareVersion', (req, res) => {
	return res.send({
		boardConfigLabel: 'Pico',
		boardConfigFileName: `GP2040_local-dev-server_Pico`,
		boardConfig: 'Pico',
		version: 'local-dev-server',
	});
});

app.get('/api/getButtonLayouts', (req, res) => {
	return res.send({
		displayLayouts: {
			buttonLayoutId: 27,
			buttonLayout: {
				0: {
					elementType: 4,
					parameters: {
						x1: 8,
						y1: 20,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 5,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				1: {
					elementType: 4,
					parameters: {
						x1: 26,
						y1: 20,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 3,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				2: {
					elementType: 4,
					parameters: {
						x1: 41,
						y1: 29,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 4,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				3: {
					elementType: 4,
					parameters: {
						x1: 48,
						y1: 53,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 2,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
			},
			buttonLayoutRightId: 31,
			buttonLayoutRight: {
				0: {
					elementType: 4,
					parameters: {
						x1: 57,
						y1: 20,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 10,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				1: {
					elementType: 4,
					parameters: {
						x1: 75,
						y1: 16,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 11,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				2: {
					elementType: 4,
					parameters: {
						x1: 93,
						y1: 16,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 12,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				3: {
					elementType: 4,
					parameters: {
						x1: 111,
						y1: 20,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 13,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				4: {
					elementType: 4,
					parameters: {
						x1: 57,
						y1: 38,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 6,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				5: {
					elementType: 4,
					parameters: {
						x1: 75,
						y1: 34,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 7,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				6: {
					elementType: 4,
					parameters: {
						x1: 93,
						y1: 34,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 8,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
				7: {
					elementType: 4,
					parameters: {
						x1: 111,
						y1: 38,
						x2: 8,
						y2: 8,
						stroke: 1,
						fill: 1,
						value: 9,
						shape: 0,
						angleStart: 0,
						angleEnd: 0,
					},
				},
			},
		},
	});
});

app.get('/api/getButtonLayoutDefs', (req, res) => {
	return res.send({
		buttonLayout: {
			BUTTON_LAYOUT_STICK: 0,
			BUTTON_LAYOUT_STICKLESS: 1,
			BUTTON_LAYOUT_BUTTONS_ANGLED: 2,
			BUTTON_LAYOUT_BUTTONS_BASIC: 3,
			BUTTON_LAYOUT_KEYBOARD_ANGLED: 4,
			BUTTON_LAYOUT_KEYBOARDA: 5,
			BUTTON_LAYOUT_DANCEPADA: 6,
			BUTTON_LAYOUT_TWINSTICKA: 7,
			BUTTON_LAYOUT_BLANKA: 8,
			BUTTON_LAYOUT_VLXA: 9,
			BUTTON_LAYOUT_FIGHTBOARD_STICK: 10,
			BUTTON_LAYOUT_FIGHTBOARD_MIRRORED: 11,
			BUTTON_LAYOUT_OPENCORE0WASDA: 13,
			BUTTON_LAYOUT_STICKLESS_13: 14,
			BUTTON_LAYOUT_STICKLESS_16: 15,
			BUTTON_LAYOUT_STICKLESS_14: 16,
			BUTTON_LAYOUT_DANCEPAD_DDR_LEFT: 17,
			BUTTON_LAYOUT_DANCEPAD_DDR_SOLO: 18,
			BUTTON_LAYOUT_DANCEPAD_PIU_LEFT: 19,
			BUTTON_LAYOUT_POPN_A: 20,
			BUTTON_LAYOUT_TAIKO_A: 21,
			BUTTON_LAYOUT_BM_TURNTABLE_A: 22,
			BUTTON_LAYOUT_BM_5KEY_A: 23,
			BUTTON_LAYOUT_BM_7KEY_A: 24,
			BUTTON_LAYOUT_GITADORA_FRET_A: 25,
			BUTTON_LAYOUT_GITADORA_STRUM_A: 26,
			BUTTON_LAYOUT_BOARD_DEFINED_A: 27,
			BUTTON_LAYOUT_BANDHERO_FRET_A: 28,
			BUTTON_LAYOUT_BANDHERO_STRUM_A: 29,
			BUTTON_LAYOUT_6GAWD_A: 30,
			BUTTON_LAYOUT_6GAWD_ALLBUTTON_A: 31,
			BUTTON_LAYOUT_6GAWD_ALLBUTTONPLUS_A: 32,
			BUTTON_LAYOUT_STICKLESS_R16: 33,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT0_A: 34,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT1_A: 35,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT2_A: 36,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT3_A: 37,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT4_A: 38,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT5_A: 39,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT6_A: 40,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT7_A: 41,
			BUTTON_LAYOUT_CUSTOM_DEFINED_A: 42,
		},
		buttonLayoutRight: {
			BUTTON_LAYOUT_ARCADE: 0,
			BUTTON_LAYOUT_STICKLESSB: 1,
			BUTTON_LAYOUT_BUTTONS_ANGLEDB: 2,
			BUTTON_LAYOUT_VEWLIX: 3,
			BUTTON_LAYOUT_VEWLIX7: 4,
			BUTTON_LAYOUT_CAPCOM: 5,
			BUTTON_LAYOUT_CAPCOM6: 6,
			BUTTON_LAYOUT_SEGA2P: 7,
			BUTTON_LAYOUT_NOIR8: 8,
			BUTTON_LAYOUT_KEYBOARDB: 9,
			BUTTON_LAYOUT_DANCEPADB: 10,
			BUTTON_LAYOUT_TWINSTICKB: 11,
			BUTTON_LAYOUT_BLANKB: 12,
			BUTTON_LAYOUT_VLXB: 13,
			BUTTON_LAYOUT_FIGHTBOARD: 14,
			BUTTON_LAYOUT_FIGHTBOARD_STICK_MIRRORED: 15,
			BUTTON_LAYOUT_KEYBOARD8B: 17,
			BUTTON_LAYOUT_OPENCORE0WASDB: 18,
			BUTTON_LAYOUT_STICKLESS_13B: 19,
			BUTTON_LAYOUT_STICKLESS_16B: 20,
			BUTTON_LAYOUT_STICKLESS_14B: 21,
			BUTTON_LAYOUT_DANCEPAD_DDR_RIGHT: 22,
			BUTTON_LAYOUT_DANCEPAD_PIU_RIGHT: 23,
			BUTTON_LAYOUT_POPN_B: 24,
			BUTTON_LAYOUT_TAIKO_B: 25,
			BUTTON_LAYOUT_BM_TURNTABLE_B: 26,
			BUTTON_LAYOUT_BM_5KEY_B: 27,
			BUTTON_LAYOUT_BM_7KEY_B: 28,
			BUTTON_LAYOUT_GITADORA_FRET_B: 29,
			BUTTON_LAYOUT_GITADORA_STRUM_B: 30,
			BUTTON_LAYOUT_BOARD_DEFINED_B: 31,
			BUTTON_LAYOUT_BANDHERO_FRET_B: 32,
			BUTTON_LAYOUT_BANDHERO_STRUM_B: 33,
			BUTTON_LAYOUT_6GAWD_B: 34,
			BUTTON_LAYOUT_6GAWD_ALLBUTTON_B: 35,
			BUTTON_LAYOUT_6GAWD_ALLBUTTONPLUS_B: 36,
			BUTTON_LAYOUT_STICKLESS_R16B: 37,
			BUTTON_LAYOUT_VLXB_6B: 38,
			BUTTON_LAYOUT_SEGA2P_6B: 39,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT0_B: 40,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT1_B: 41,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT2_B: 42,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT3_B: 43,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT4_B: 44,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT5_B: 45,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT6_B: 46,
			BUTTON_LAYOUT_BOARD_DEFINED_ALT7_B: 47,
			BUTTON_LAYOUT_CUSTOM_DEFINED_B: 48,
		},
	});
});

app.get('/api/getReactiveLEDs', (req, res) => {
	return res.send({
		leds: [
			{ pin: -1, action: -10, modeDown: 0, modeUp: 1 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
			{ pin: -1, action: -10, modeDown: 1, modeUp: 0 },
		],
	});
});

app.get('/api/reboot', (req, res) => {
	return res.send({});
});

app.get('/api/getMemoryReport', (req, res) => {
	return res.send({
		totalFlash: 2048 * 1024,
		usedFlash: 1048 * 1024,
		physicalFlash: 2048 * 1024,
		staticAllocs: 200,
		totalHeap: 2048 * 1024,
		usedHeap: 1048 * 1024,
	});
});

app.get('/api/getHeldPins', async (req, res) => {
	await new Promise((resolve) => setTimeout(resolve, 2000));
	return res.send({
		heldPins: [7],
	});
});

app.get('/api/abortGetHeldPins', async (req, res) => {
	return res.send();
});

app.post('/api/getHETriggerVoltage', (req, res) => {
	return res.send({
		voltage: 0.0,
		debug: true,
	});
});

// Simulates each trigger being pressed in turn so Quick Calibrate can be tried without hardware.
// Odd triggers read like a south-facing (polarized) magnet.
app.get('/api/getHETriggerVoltages', (req, res) => {
	const time = Date.now();
	const voltages = Array.from({ length: 32 }, (_, i) => {
		const phase = ((time / 1000 + i * 0.7) % 8) / 8;
		const press = phase < 0.15 ? Math.sin((phase / 0.15) * Math.PI) : 0;
		const noise = Math.floor(Math.random() * 20);
		return i % 2
			? 3500 - Math.floor(press * 3000) - noise
			: 150 + Math.floor(press * 3200) + noise;
	});
	return res.send({ voltages });
});

app.get('/api/getBootModeOptions', (req, res) => {
	return res.send({
		enabled: false,
		webConfigPinMask: 1,
		usbModePinMask: 14,
		inputModeMappings: [
			{
				pinMask: 2,
				inputMode: 4,
				profileNumber: 1,
			},
			{
				pinMask: 8,
				inputMode: 3,
				profileNumber: 0,
			},
		],
	});
});

app.post('/api/*', (req, res) => {
	console.log(req.body);
	return res.send(req.body);
});

// Track only presence in the mock; never retain or return uploaded key material.
const amiiboKeys = { unfixed: false, locked: false };
app.get('/api/getAmiiboKeys', (req, res) => {
	return res.send({
		...amiiboKeys,
		ready: amiiboKeys.unfixed && amiiboKeys.locked,
	});
});
app.post('/api/setAmiiboKey', (req, res) => {
	const { type, data } = req.body;
	if (
		!['unfixed', 'locked'].includes(type) ||
		typeof data !== 'string' ||
		!/^[A-Za-z0-9+/]{107}=$/.test(data) ||
		Buffer.from(data, 'base64').length !== 80
	) {
		return res.status(400).send({ success: false });
	}
	amiiboKeys[type] = true;
	return res.send({ success: true });
});
app.post('/api/clearAmiiboKeys', (req, res) => {
	amiiboKeys.unfixed = false;
	amiiboKeys.locked = false;
	return res.send({ success: true });
});

// Synthetic metadata only: the mock does not retain dumps or perform cryptography.
const emptyAmiiboSlot = () => ({
	filled: false,
	name: '',
	size: 0,
	randomizeSerial: false,
});
const amiiboSlots = [
	{ filled: true, name: 'Example', size: 540, randomizeSerial: true },
	...Array.from({ length: 3 }, emptyAmiiboSlot),
];
const validAmiiboSlot = (slot) =>
	Number.isInteger(slot) && slot >= 0 && slot < amiiboSlots.length;
app.get('/api/getAmiiboSlots', (req, res) => res.send({ slots: amiiboSlots }));
app.post('/api/setAmiiboSlot', (req, res) => {
	const { slot, name, data } = req.body;
	if (
		!validAmiiboSlot(slot) ||
		typeof name !== 'string' ||
		typeof data !== 'string' ||
		!/^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/]{2}==|[A-Za-z0-9+/]{3}=)?$/.test(
			data,
		)
	)
		return res.status(400).send({ success: false });
	const size = Buffer.from(data, 'base64').length;
	if (![540, 572].includes(size))
		return res.status(400).send({ success: false });
	const randomizeSerial = amiiboSlots[slot].filled
		? amiiboSlots[slot].randomizeSerial
		: false;
	amiiboSlots[slot] = {
		filled: true,
		name: name.substring(0, 31),
		size,
		randomizeSerial,
	};
	return res.send({ success: true });
});
app.post('/api/setAmiiboSlotOptions', (req, res) => {
	const { slot, randomizeSerial } = req.body;
	if (
		!validAmiiboSlot(slot) ||
		typeof randomizeSerial !== 'boolean' ||
		!amiiboSlots[slot].filled
	)
		return res.status(400).send({ success: false });
	amiiboSlots[slot].randomizeSerial = randomizeSerial;
	return res.send({ success: true });
});
app.post('/api/clearAmiiboSlot', (req, res) => {
	const { slot } = req.body;
	if (!validAmiiboSlot(slot)) return res.status(400).send({ success: false });
	amiiboSlots[slot] = emptyAmiiboSlot();
	return res.send({ success: true });
});
app.get('/api/getNFCReaderStatus', (req, res) =>
	res.send({
		enabled: true,
		detected: true,
		firmware: '1.6',
		tagPresent: true,
		uid: '04A1B2C3D4E5F6',
		amiibo: true,
		hasSignature: true,
		i2cScan: '',
		note: '',
	}),
);
let nfcReaderTags = [
	{
		name: 'Profile card',
		uid: '04A1B2C3D4E5F6',
		actionType: 1,
		hotkey: 0,
		buttonMask: 0,
		holdMs: 100,
	},
];
app.get('/api/getNFCReaderOptions', (req, res) =>
	res.send({ tags: nfcReaderTags }),
);
app.post('/api/setNFCReaderOptions', (req, res) => {
	nfcReaderTags = (req.body.tags ?? []).slice(0, 8);
	return res.send({ success: true });
});

app.listen(port, () => {
	console.log(`Dev app listening at http://localhost:${port}`);
});
