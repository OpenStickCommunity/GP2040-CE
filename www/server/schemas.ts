import { z } from '@hono/zod-openapi';
import * as Proto from '@proto/enums';
import type { webapi } from '@proto/webapi';
import { createEnumRecord } from '../src/Services/Utilities';

const int = z.number().int();
const uint = int.min(0);
const byte = uint.max(255);

export const Flag = z
	.literal([0, 1])
	.openapi('Flag', { type: 'integer', enum: [0, 1] });

const protoEnum = <T extends Record<string, string | number>>(
	name: string,
	values: T,
) =>
	z.enum(values).openapi(name, {
		description: Object.entries(createEnumRecord(values))
			.map(([key, value]) => `${value} = ${key}`)
			.join(', '),
	});

const AbsoluteAnalogStick = protoEnum(
	'AbsoluteAnalogStick',
	Proto.AbsoluteAnalogStick,
);
const AnimationNonPressedEffects = protoEnum(
	'AnimationNonPressedEffects',
	Proto.AnimationNonPressedEffects,
);
const AnimationPressedEffects = protoEnum(
	'AnimationPressedEffects',
	Proto.AnimationPressedEffects,
);
const ButtonLayout = protoEnum('ButtonLayout', Proto.ButtonLayout);
const ButtonLayoutOrientation = protoEnum(
	'ButtonLayoutOrientation',
	Proto.ButtonLayoutOrientation,
);
const ButtonLayoutRight = protoEnum(
	'ButtonLayoutRight',
	Proto.ButtonLayoutRight,
);
const DisplaySaverMode = protoEnum('DisplaySaverMode', Proto.DisplaySaverMode);
const DpadMode = protoEnum('DpadMode', Proto.DpadMode);
const DualDirectionalCombinationMode = protoEnum(
	'DualDirectionalCombinationMode',
	Proto.DualDirectionalCombinationMode,
);
const ForcedSetupMode = protoEnum('ForcedSetupMode', Proto.ForcedSetupMode);
const GPElement = protoEnum('GPElement', Proto.GPElement);
const GPShape_Type = protoEnum('GPShape_Type', Proto.GPShape_Type);
const GamepadHotkey = protoEnum('GamepadHotkey', Proto.GamepadHotkey);
const GenericDpadMode = protoEnum('GenericDpadMode', Proto.GenericDpadMode);
const GpioAction = protoEnum('GpioAction', Proto.GpioAction);
const GpioDirection = protoEnum('GpioDirection', Proto.GpioDirection);
const HostLightingXInputMode = protoEnum(
	'HostLightingXInputMode',
	Proto.HostLightingXInputMode,
);
const InputMode = protoEnum('InputMode', Proto.InputMode);
const InputModeAuthType = protoEnum(
	'InputModeAuthType',
	Proto.InputModeAuthType,
);
const InputModeDeviceType = protoEnum(
	'InputModeDeviceType',
	Proto.InputModeDeviceType,
);
const InvertMode = protoEnum('InvertMode', Proto.InvertMode);
const KeyboardInterfaceXInputMode = protoEnum(
	'KeyboardInterfaceXInputMode',
	Proto.KeyboardInterfaceXInputMode,
);
const LEDFormat_Proto = protoEnum('LEDFormat_Proto', Proto.LEDFormat_Proto);
const LightingReportXInputMode = protoEnum(
	'LightingReportXInputMode',
	Proto.LightingReportXInputMode,
);
const MacroType = protoEnum('MacroType', Proto.MacroType);
const MouseMovementMode = protoEnum(
	'MouseMovementMode',
	Proto.MouseMovementMode,
);
const OnBoardLedMode = protoEnum('OnBoardLedMode', Proto.OnBoardLedMode);
const PLEDType = protoEnum('PLEDType', Proto.PLEDType);
const PS4ControllerIDMode = protoEnum(
	'PS4ControllerIDMode',
	Proto.PS4ControllerIDMode,
);
const ReactiveLEDMode = protoEnum('ReactiveLEDMode', Proto.ReactiveLEDMode);
const RotaryEncoderPinMode = protoEnum(
	'RotaryEncoderPinMode',
	Proto.RotaryEncoderPinMode,
);
const SOCDAxisMode = protoEnum('SOCDAxisMode', Proto.SOCDAxisMode);
const SOCDMode = protoEnum('SOCDMode', Proto.SOCDMode);
const ShmupMixMode = protoEnum('ShmupMixMode', Proto.ShmupMixMode);
const SplashChoice = protoEnum('SplashChoice', Proto.SplashChoice);
const SplashMode = protoEnum('SplashMode', Proto.SplashMode);
const Switch2ProColorPreset = protoEnum(
	'Switch2ProColorPreset',
	Proto.Switch2ProColorPreset,
);
const Switch2ProIdentity = protoEnum(
	'Switch2ProIdentity',
	Proto.Switch2ProIdentity,
);
const Switch2ProJoyCon2ColorPreset = protoEnum(
	'Switch2ProJoyCon2ColorPreset',
	Proto.Switch2ProJoyCon2ColorPreset,
);
const SwitchProColorPreset = protoEnum(
	'SwitchProColorPreset',
	Proto.SwitchProColorPreset,
);
const SwitchProControllerType = protoEnum(
	'SwitchProControllerType',
	Proto.SwitchProControllerType,
);
const SwitchProJoyConColorPreset = protoEnum(
	'SwitchProJoyConColorPreset',
	Proto.SwitchProJoyConColorPreset,
);

type Digit = 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9;
type Rp2040Pin = `pin${0 | 1 | 2}${Digit}`;
type Rp2350Pin = Exclude<`pin${3 | 4}${Digit}`, 'pin48' | 'pin49'>;

/** pin00 to pin47, where only an RP2350B board has pin30 and up */
const pins = <T extends z.ZodType>(schema: T) =>
	Object.fromEntries(
		Array.from({ length: 48 }, (_, pin) => [
			`pin${String(pin).padStart(2, '0')}`,
			pin < 30 ? schema : schema.optional(),
		]),
	) as Record<Rp2040Pin, T> & Record<Rp2350Pin, z.ZodOptional<T>>;

export const Success = z.object({
	success: z.boolean(),
}) satisfies z.ZodType<webapi.Success>;

export const Failure = z.object({
	error: z.string(),
}) satisfies z.ZodType<webapi.Failure>;

export const UsedPins = z.object({
	usedPins: z.array(int),
}) satisfies z.ZodType<webapi.UsedPins>;

const BoardPins = z.object({
	...pins(GpioAction),
}) satisfies z.ZodType<webapi.IBoardPins>;

const BoardPinInfo = z.object({
	minPin: int,
	maxPin: int,
	analogPins: z.array(int),
	availablePins: z.array(int),
	usedPins: BoardPins,
}) satisfies z.ZodType<webapi.BoardPinInfo>;

export const BoardDefinition = z.object({
	pico: BoardPinInfo,
}) satisfies z.ZodType<webapi.BoardDefinition>;

export const FirmwareVersion = z.object({
	version: z.string(),
	boardArchitecture: z.string(),
	boardBuild: z.string(),
	boardBuildType: z.string(),
	boardConfigLabel: z.string(),
	boardConfigFileName: z.string(),
	boardConfig: z.string(),
}) satisfies z.ZodType<webapi.FirmwareVersion>;

export const MemoryReport = z.object({
	totalFlash: int,
	usedFlash: int,
	physicalFlash: int,
	staticAllocs: int,
	totalHeap: int,
	usedHeap: int,
}) satisfies z.ZodType<webapi.MemoryReport>;

export const HeldPins = z.object({
	heldPins: z.array(int),
}) satisfies z.ZodType<webapi.HeldPins>;

export const RebootRequest = z.object({
	bootMode: int,
}) satisfies z.ZodType<webapi.RebootRequest>;

export const EchoRequest = z.record(z.string(), z.unknown());

export const DisplayOptions = z.object({
	enabled: Flag,
	buttonLayout: ButtonLayout,
	buttonLayoutRight: ButtonLayoutRight,
	splashMode: SplashMode,
	splashChoice: SplashChoice,
	splashDuration: int,
	displaySaverTimeout: int,
	turnOffWhenSuspended: Flag,
	displaySaverMode: DisplaySaverMode,
	buttonLayoutOrientation: ButtonLayoutOrientation,
	inputMode: Flag,
	turboMode: Flag,
	dpadMode: Flag,
	socdMode: Flag,
	macroMode: Flag,
	profileMode: Flag,
	inputHistoryEnabled: Flag,
	inputHistoryLength: uint,
	inputHistoryCol: uint,
	inputHistoryRow: uint,
	customLayoutA: z.string().max(384),
	customLayoutB: z.string().max(384),
	splashTextEnabled: Flag,
	splashTextDuration: int,
	splashTextLineCount: uint,
	splashTextLine1: z.string().max(21),
	splashTextLine2: z.string().max(21),
	splashTextLine3: z.string().max(21),
	splashTextFirst: Flag,
	flipDisplay: int,
	invertDisplay: Flag,
	displayContrast: uint,
}) satisfies z.ZodType<webapi.DisplayOptions>;

// Read as an array of bytes, written as base64
export const SplashImage = z.object({
	splashImage: z.array(byte).max(1024),
}) satisfies z.ZodType<webapi.SplashImage>;

export const SplashImageRequest = z.object({
	splashImage: z.string().max(1368),
}) satisfies z.ZodType<webapi.SplashImageRequest>;

const LayoutElement = z.object({
	elementType: GPElement,
	parameters: z.object({
		x1: int,
		y1: int,
		x2: int,
		y2: int,
		stroke: int,
		fill: int,
		value: int,
		shape: GPShape_Type,
		angleStart: int,
		angleEnd: int,
		closed: int.optional(),
	}),
});

export const ButtonLayouts = z.object({
	displayLayouts: z.object({
		buttonLayoutId: ButtonLayout,
		buttonLayout: z.record(z.string(), LayoutElement),
		buttonLayoutRightId: ButtonLayoutRight,
		buttonLayoutRight: z.record(z.string(), LayoutElement),
	}),
});

export const ButtonLayoutDefs = z.object({
	buttonLayout: z.record(z.string(), ButtonLayout),
	buttonLayoutRight: z.record(z.string(), ButtonLayoutRight),
});


const Hotkey = z.object({
	auxMask: uint,
	buttonsMask: uint,
	action: GamepadHotkey,
}) satisfies z.ZodType<webapi.Hotkey>;

export const GamepadOptions = z.object({
	inputMode: InputMode,
	dpadMode: DpadMode,
	socdMode: SOCDMode,
	switchTpShareForDs4: Flag,
	lockHotkeys: Flag,
	fourWayMode: Flag,
	profileNumber: uint,
	debounceDelay: uint,
	inputModeB1: int,
	inputModeB2: int,
	inputModeB3: int,
	inputModeB4: int,
	inputModeL1: int,
	inputModeL2: int,
	inputModeR1: int,
	inputModeR2: int,
	ps4AuthType: InputModeAuthType,
	ps5AuthType: InputModeAuthType,
	xinputAuthType: InputModeAuthType,
	ps4ControllerIDMode: PS4ControllerIDMode,
	usbDescOverride: Flag,
	usbDescProduct: z.string().max(32),
	usbDescManufacturer: z.string().max(32),
	usbDescVersion: z.string().max(8),
	usbOverrideID: Flag,
	usbProductID: z.string().max(4),
	usbVendorID: z.string().max(4),
	miniMenuGamepadInput: uint,
	inputDeviceType: InputModeDeviceType,
	switchProControllerType: SwitchProControllerType,
	switchProColorPreset: SwitchProColorPreset,
	switchProBodyColor: uint,
	switchProButtonsColor: uint,
	switchProLeftGripColor: uint,
	switchProRightGripColor: uint,
	switchProJoyConColorPreset: SwitchProJoyConColorPreset,
	switchProJoyConLeftBodyColor: uint,
	switchProJoyConLeftButtonsColor: uint,
	switchProJoyConRightBodyColor: uint,
	switchProJoyConRightButtonsColor: uint,
	switch2ProColorPreset: Switch2ProColorPreset,
	switch2ProBodyColor: uint,
	switch2ProButtonsColor: uint,
	switch2ProHighlightColor: uint,
	switch2ProGripColor: uint,
	switch2ProIdentity: Switch2ProIdentity,
	switch2ProJoyCon2ColorPreset: Switch2ProJoyCon2ColorPreset,
	switch2ProJoyCon2LeftBodyColor: uint,
	switch2ProJoyCon2LeftButtonsColor: uint,
	switch2ProJoyCon2LeftAccentColor: uint,
	switch2ProJoyCon2LeftStickColor: uint,
	switch2ProJoyCon2RightBodyColor: uint,
	switch2ProJoyCon2RightButtonsColor: uint,
	switch2ProJoyCon2RightAccentColor: uint,
	switch2ProJoyCon2RightStickColor: uint,
	genericDpadMode: GenericDpadMode,
	switch2ProLeftShoulderColor: uint,
	switch2ProRightShoulderColor: uint,
	switch2ProStickColor: uint,
	switch2ProLeftRingColor: uint,
	switch2ProRightRingColor: uint,
	advancedSOCDEnabled: Flag,
	keyboardInterfaceEnabled: Flag,
	keyboardInterfaceXInputMode: KeyboardInterfaceXInputMode,
	advancedSOCD1Enabled: Flag,
	advancedSOCD2Enabled: Flag,
	advancedSOCD3Enabled: Flag,
	advancedSOCD4Enabled: Flag,
	advancedSOCD1UpDown: SOCDAxisMode,
	advancedSOCD2UpDown: SOCDAxisMode,
	advancedSOCD3UpDown: SOCDAxisMode,
	advancedSOCD4UpDown: SOCDAxisMode,
	advancedSOCD1LeftRight: SOCDAxisMode,
	advancedSOCD2LeftRight: SOCDAxisMode,
	advancedSOCD3LeftRight: SOCDAxisMode,
	advancedSOCD4LeftRight: SOCDAxisMode,
	advancedSOCD1Name: z.string().max(6),
	advancedSOCD2Name: z.string().max(6),
	advancedSOCD3Name: z.string().max(6),
	advancedSOCD4Name: z.string().max(6),
	fnButtonPin: int,
	forcedSetupMode: ForcedSetupMode,
	hotkey01: Hotkey,
	hotkey02: Hotkey,
	hotkey03: Hotkey,
	hotkey04: Hotkey,
	hotkey05: Hotkey,
	hotkey06: Hotkey,
	hotkey07: Hotkey,
	hotkey08: Hotkey,
	hotkey09: Hotkey,
	hotkey10: Hotkey,
	hotkey11: Hotkey,
	hotkey12: Hotkey,
	hotkey13: Hotkey,
	hotkey14: Hotkey,
	hotkey15: Hotkey,
	hotkey16: Hotkey,
}) satisfies z.ZodType<webapi.GamepadOptions>;


const PinMapping = z.object({
	action: GpioAction,
	customButtonMask: uint,
	customDpadMask: uint,
}) satisfies z.ZodType<webapi.PinMapping>;

export const PinMappings = z.object({
	...pins(PinMapping),
	profileLabel: z.string().max(16),
	enabled: z.boolean(),
	pinInversionEnabled: z.boolean(),
	invertedPins: z.array(int),
	socdModeOverride: z.boolean(),
	socdMode: SOCDMode,
}) satisfies z.ZodType<webapi.PinMappings>;

export const ProfileOptions = z.object({
	alternativePinMappings: z.array(PinMappings).max(5),
}) satisfies z.ZodType<webapi.ProfileOptions>;

export const KeyMappings = z.object({
	Up: byte,
	Down: byte,
	Left: byte,
	Right: byte,
	B1: byte,
	B2: byte,
	B3: byte,
	B4: byte,
	L1: byte,
	R1: byte,
	L2: byte,
	R2: byte,
	S1: byte,
	S2: byte,
	L3: byte,
	R3: byte,
	A1: byte,
	A2: byte,
	A3: byte,
	A4: byte,
	E1: byte,
	E2: byte,
	E3: byte,
	E4: byte,
	E5: byte,
	E6: byte,
	E7: byte,
	E8: byte,
	E9: byte,
	E10: byte,
	E11: byte,
	E12: byte,
	keyboardButtonMask: uint,
}) satisfies z.ZodType<webapi.KeyMappings>;

export const ProfileKeyMappings = z.object({
	profiles: z.array(KeyMappings).max(5),
}) satisfies z.ZodType<webapi.ProfileKeyMappings>;

const InputModeMapping = z.object({
	pinMask: int,
	inputMode: InputMode,
	profileNumber: uint,
}) satisfies z.ZodType<webapi.InputModeMapping>;

export const BootModeOptions = z.object({
	enabled: z.boolean(),
	webConfigPinMask: int,
	usbModePinMask: int,
	inputModeMappings: z.array(InputModeMapping).max(8),
}) satisfies z.ZodType<webapi.BootModeOptions>;

const I2CBlock = z.object({
	enabled: z.boolean(),
	sda: int,
	scl: int,
	speed: uint,
});

const SPIBlock = z.object({
	enabled: z.boolean(),
	rx: int,
	cs: int,
	sck: int,
	tx: int,
});

const USBBlock = z.object({
	enabled: z.boolean(),
	dp: int,
	enable5v: int,
	order: uint,
	disablePulldowns: z.boolean(),
});

export const PeripheralOptions = z.object({
	peripheral: z.object({
		i2c0: I2CBlock,
		i2c1: I2CBlock,
		spi0: SPIBlock,
		spi1: SPIBlock,
		usb0: USBBlock,
	}),
});

// The addresses an enabled I2C block answered on when scanned
const I2CScan = z.record(z.string(), z.boolean()).optional();

export const I2CPeripheralMap = z.object({
	i2c0: I2CScan,
	i2c1: I2CScan,
});

const ExpansionPin = z.object({
	option: GpioAction,
	direction: GpioDirection,
}) satisfies z.ZodType<webapi.ExpansionPin>;

const PCF8575Pins = z.object({
	pin00: ExpansionPin,
	pin01: ExpansionPin,
	pin02: ExpansionPin,
	pin03: ExpansionPin,
	pin04: ExpansionPin,
	pin05: ExpansionPin,
	pin06: ExpansionPin,
	pin07: ExpansionPin,
	pin08: ExpansionPin,
	pin09: ExpansionPin,
	pin10: ExpansionPin,
	pin11: ExpansionPin,
	pin12: ExpansionPin,
	pin13: ExpansionPin,
	pin14: ExpansionPin,
	pin15: ExpansionPin,
}) satisfies z.ZodType<webapi.PCF8575Pins>;

const ExpansionPinBlocks = z.object({
	pcf8575: z.array(PCF8575Pins).max(1),
}) satisfies z.ZodType<webapi.ExpansionPinBlocks>;

export const ExpansionPins = z.object({
	pins: ExpansionPinBlocks,
}) satisfies z.ZodType<webapi.ExpansionPins>;


export const LedOptions = z.object({
	dataPin: int,
	ledFormat: LEDFormat_Proto,
	turnOffWhenSuspended: z.boolean(),
	brightnessMaximum: uint,
	pledType: PLEDType,
	pledPin1: int,
	pledPin2: int,
	pledPin3: int,
	pledPin4: int,
}) satisfies z.ZodType<webapi.LedOptions>;

const Light = z.object({
	firstLedIndex: byte,
	numLedsOnLight: byte,
	xCoord: byte,
	yCoord: byte,
	GPIOPinOrNonButtonIndex: byte,
	lightType: byte,
	inputSource: byte,
}) satisfies z.ZodType<webapi.Light>;

const Lights = z.array(Light).max(100);

const LightData = z.object({
	Lights,
	TurboIsRGB: Flag,
	PLedIsRGB: Flag,
}) satisfies z.ZodType<webapi.LightData>;

export const LightsDataOptions = z.object({
	LightData,
}) satisfies z.ZodType<webapi.LightsDataOptions>;

const LightDataWithoutFlags = LightData.pick({
	Lights: true,
}) satisfies z.ZodType<webapi.ILightData>;

export const LightsDataOptionsRequest = z.object({
	LightData: LightDataWithoutFlags,
}) satisfies z.ZodType<webapi.LightsDataOptions>;

export const LightsPreset = z.object({
	name: z.string(),
	lightData: LightDataWithoutFlags,
}) satisfies z.ZodType<webapi.LightsPreset>;

export const LightsPresets = z.array(LightsPreset);

export const LightsToDefaultRequest = z.object({
	ResetName: z.string(),
}) satisfies z.ZodType<webapi.LightsToDefaultRequest>;

const AnimationProfile = z.object({
	bEnabled: Flag,
	baseNonPressedEffect: AnimationNonPressedEffects,
	basePressedEffect: AnimationPressedEffects,
	baseCycleTime: int,
	notPressedStaticColors: z.array(byte).max(48),
	pressedStaticColors: z.array(byte).max(48),
	buttonPressHoldTimeInMs: uint,
	buttonPressFadeOutTimeInMs: uint,
	nonPressedSpecialColor: uint,
	baseCaseEffect: AnimationNonPressedEffects,
	nonButtonStaticColors: z.array(byte).max(32),
	pressedSpecialColor: uint,
	basePressedCycleTime: int,
	bUseCaseLightsInPressedAnimations: Flag,
	baseCaseCycleTime: int,
	bNonPressedSpecialColorIsRainbow: Flag,
	bPressedSpecialColorIsRainbow: Flag,
	bCaseSpecialColorIsRainbow: Flag,
	caseSpecialColor: uint,
	extNotPressedStaticColors: z.array(byte).max(32),
	extPressedStaticColors: z.array(byte).max(32),
	nonPressedContextParam: byte,
	pressedContextParam: byte,
	caseContextParam: byte,
}) satisfies z.ZodType<webapi.AnimationProfile>;

// idletimeout is in seconds
const AnimationSettings = z.object({
	brightness: uint,
	baseProfileIndex: int,
	customColors: z.array(uint).max(16),
	idletimeout: uint,
	profiles: z.array(AnimationProfile).max(4),
}) satisfies z.ZodType<webapi.AnimationSettings>;

export const AnimationOptions = z.object({
	AnimationOptions: AnimationSettings,
}) satisfies z.ZodType<webapi.AnimationOptions>;

// The preview sends a mode, and the profile to preview when the mode needs one
const AnimationTestMode = z.object({
	testMode: uint,
	testProfile: AnimationProfile.partial().optional(),
	overrideBrightness: uint.optional(),
	overrideMaxBrightness: uint.optional(),
	overrideCustomColors: z.array(uint).max(16).optional(),
}) satisfies z.ZodType<webapi.IAnimationTestMode>;

export const AnimationTestModeRequest = z.object({
	TestData: AnimationTestMode,
}) satisfies z.ZodType<webapi.AnimationTestModeRequest>;

const AnimationTestLight = z.object({
	testID: int,
	testIsNonButtonLight: z.boolean(),
	inputSource: uint,
}) satisfies z.ZodType<webapi.AnimationTestLight>;

export const AnimationTestStateRequest = z.object({
	TestLight: AnimationTestLight,
}) satisfies z.ZodType<webapi.AnimationTestStateRequest>;

const AnimationTestLights = z.object({
	Lights,
	ledFormat: LEDFormat_Proto,
}) satisfies z.ZodType<webapi.AnimationTestLights>;

export const AnimationTestLightsRequest = z.object({
	TestLights: AnimationTestLights,
}) satisfies z.ZodType<webapi.AnimationTestLightsRequest>;

export const ClearAnimationTestRequest = z.object({
	TestData: z.object({}),
});


const HETriggerMux = z.object({
	selectPin0: int,
	selectPin1: int,
	selectPin2: int,
	selectPin3: int,
}) satisfies z.ZodType<webapi.HETriggerMux>;

const KeyboardHostMap = z.object({
	Up: byte,
	Down: byte,
	Left: byte,
	Right: byte,
	B1: byte,
	B2: byte,
	B3: byte,
	B4: byte,
	L1: byte,
	R1: byte,
	L2: byte,
	R2: byte,
	S1: byte,
	S2: byte,
	L3: byte,
	R3: byte,
	A1: byte,
	A2: byte,
	A3: byte,
	A4: byte,
}) satisfies z.ZodType<webapi.KeyboardHostMap>;

export const AddonsOptions = z.object({
	analogAdc1PinX: int,
	analogAdc1PinY: int,
	analogAdc1Mode: DpadMode,
	analogAdc1Invert: InvertMode,
	analogAdc2PinX: int,
	analogAdc2PinY: int,
	analogAdc2Mode: DpadMode,
	analogAdc2Invert: InvertMode,
	forced_circularity: Flag,
	forced_circularity2: Flag,
	inner_deadzone: uint,
	inner_deadzone2: uint,
	outer_deadzone: uint,
	outer_deadzone2: uint,
	auto_calibrate: Flag,
	auto_calibrate2: Flag,
	joystickCenterX: uint,
	joystickCenterY: uint,
	joystickCenterX2: uint,
	joystickCenterY2: uint,
	joystickMinX: uint,
	joystickMaxX: uint,
	joystickMinY: uint,
	joystickMaxY: uint,
	joystickMinX2: uint,
	joystickMaxX2: uint,
	joystickMinY2: uint,
	joystickMaxY2: uint,
	analog_smoothing: Flag,
	analog_smoothing2: Flag,
	smoothing_factor: z.number(),
	smoothing_factor2: z.number(),
	analog_error: uint,
	analog_error2: uint,
	AnalogInputEnabled: Flag,
	bootselButtonMap: uint,
	BootselButtonAddonEnabled: Flag,
	buzzerPin: int,
	buzzerVolume: uint,
	buzzerEnablePin: int,
	BuzzerSpeakerAddonEnabled: Flag,
	songPattern: z.string().max(255),
	dualDirDpadMode: DpadMode,
	dualDirCombineMode: DualDirectionalCombinationMode,
	dualDirFourWayMode: Flag,
	DualDirectionalInputEnabled: Flag,
	factorTilt1LeftX: int,
	factorTilt1LeftY: int,
	factorTilt1RightX: int,
	factorTilt1RightY: int,
	factorTilt2LeftX: int,
	factorTilt2LeftY: int,
	factorTilt2RightX: int,
	factorTilt2RightY: int,
	tiltSOCDMode: SOCDMode,
	TiltInputEnabled: Flag,
	I2CAnalog1219InputEnabled: Flag,
	I2CAnalog1115InputEnabled: Flag,
	lxChannel: uint,
	lyChannel: uint,
	rxChannel: uint,
	ryChannel: uint,
	channel0InnerDeadzone: uint,
	channel1InnerDeadzone: uint,
	channel2InnerDeadzone: uint,
	channel3InnerDeadzone: uint,
	channel0OuterDeadzone: uint,
	channel1OuterDeadzone: uint,
	channel2OuterDeadzone: uint,
	channel3OuterDeadzone: uint,
	leftStickDeadzoneEnable: Flag,
	rightStickDeadzoneEnable: Flag,
	leftStickDeadzone: uint,
	rightStickDeadzone: uint,
	reversePinLED: int,
	reverseActionUp: uint,
	reverseActionDown: uint,
	reverseActionLeft: uint,
	reverseActionRight: uint,
	ReverseInputEnabled: Flag,
	SliderProfileInputEnabled: Flag,
	sliderProfileNumPositions: uint,
	sliderProfileDefaultProfile: uint,
	sliderProfileAssignments: z.array(uint).max(8),
	onBoardLedMode: OnBoardLedMode,
	BoardLedAddonEnabled: Flag,
	turboPinLED: int,
	turboShotCount: uint,
	shmupMode: Flag,
	shmupMixMode: ShmupMixMode,
	shmupAlwaysOn1: uint,
	shmupAlwaysOn2: uint,
	shmupAlwaysOn3: uint,
	shmupAlwaysOn4: uint,
	pinShmupBtn1: int,
	pinShmupBtn2: int,
	pinShmupBtn3: int,
	pinShmupBtn4: int,
	shmupBtnMask1: uint,
	shmupBtnMask2: uint,
	shmupBtnMask3: uint,
	shmupBtnMask4: uint,
	pinShmupDial: int,
	turboLedType: PLEDType,
	turboHoldToClear: Flag,
	turboHoldToClearTime: uint,
	turboToggle1Pin: int,
	turboToggle2Pin: int,
	turboToggle3Pin: int,
	turboToggle4Pin: int,
	turboToggle5Pin: int,
	turboToggle6Pin: int,
	turboToggle7Pin: int,
	turboToggle8Pin: int,
	turboToggle1ButtonMask: uint,
	turboToggle2ButtonMask: uint,
	turboToggle3ButtonMask: uint,
	turboToggle4ButtonMask: uint,
	turboToggle5ButtonMask: uint,
	turboToggle6ButtonMask: uint,
	turboToggle7ButtonMask: uint,
	turboToggle8ButtonMask: uint,
	TurboInputEnabled: Flag,
	WiiExtensionAddonEnabled: Flag,
	snesPadClockPin: int,
	snesPadLatchPin: int,
	snesPadDataPin: int,
	SNESpadAddonEnabled: Flag,
	KeyboardHostAddonEnabled: Flag,
	keyboardHostMap: KeyboardHostMap,
	keyboardHostMouseLeft: uint,
	keyboardHostMouseMiddle: uint,
	keyboardHostMouseRight: uint,
	keyboardHostMouseSensitivity: uint,
	keyboardHostMouseMovement: MouseMovementMode,
	keyboardHostBootDelayEnabled: Flag,
	keyboardHostBootDelayMs: uint,
	GamepadUSBHostAddonEnabled: Flag,
	Analog1256Enabled: Flag,
	analog1256Block: int,
	analog1256CsPin: int,
	analog1256DrdyPin: int,
	analog1256AnalogMax: z.number(),
	analog1256EnableTriggers: Flag,
	focusModeButtonLockMask: int,
	focusModeButtonLockEnabled: Flag,
	focusModeMacroLockEnabled: Flag,
	FocusModeAddonEnabled: Flag,
	HostLightingAddonEnabled: Flag,
	hostLightingXInputMode: HostLightingXInputMode,
	hostLightingAllowKeyboardMappingChanges: Flag,
	LightingReportAddonEnabled: Flag,
	lightingReportXInputMode: LightingReportXInputMode,
	RotaryAddonEnabled: Flag,
	encoderOneEnabled: Flag,
	encoderOnePinA: int,
	encoderOnePinB: int,
	encoderOneMode: RotaryEncoderPinMode,
	encoderOnePPR: uint,
	encoderOneResetAfter: uint,
	encoderOneAllowWrapAround: Flag,
	encoderOneMultiplier: z.number(),
	encoderTwoEnabled: Flag,
	encoderTwoPinA: int,
	encoderTwoPinB: int,
	encoderTwoMode: RotaryEncoderPinMode,
	encoderTwoPPR: uint,
	encoderTwoResetAfter: uint,
	encoderTwoAllowWrapAround: Flag,
	encoderTwoMultiplier: z.number(),
	PCF8575AddonEnabled: Flag,
	ReactiveLEDAddonEnabled: Flag,
	DRV8833RumbleAddonEnabled: Flag,
	drv8833RumbleLeftMotorPin: int,
	drv8833RumbleRightMotorPin: int,
	drv8833RumbleMotorSleepPin: int,
	drv8833RumblePWMFrequency: uint,
	drv8833RumbleDutyMin: z.number(),
	drv8833RumbleDutyMax: z.number(),
	TG16padAddonEnabled: Flag,
	tg16PadOePin: int,
	tg16PadSelectPin: int,
	tg16PadDataPin0: int,
	tg16PadDataPin1: int,
	tg16PadDataPin2: int,
	tg16PadDataPin3: int,
	HETriggerEnabled: Flag,
	muxChannels: int,
	muxADCPin0: int,
	muxADCPin1: int,
	muxADCPin2: int,
	muxADCPin3: int,
	heTriggerSmoothing: Flag,
	heTriggerSmoothingFactor: int,
	separateSelectPins: Flag,
	heTriggerSwitchTravel: z.number(),
	muxes: z.array(HETriggerMux).length(4),
	AbsoluteAnalogAddonEnabled: Flag,
	absoluteAnalog1Enabled: Flag,
	absoluteAnalog2Enabled: Flag,
	absoluteAnalog3Enabled: Flag,
	absoluteAnalog4Enabled: Flag,
	absoluteAnalog5Enabled: Flag,
	absoluteAnalog6Enabled: Flag,
	absoluteAnalog7Enabled: Flag,
	absoluteAnalog8Enabled: Flag,
	absoluteAnalog9Enabled: Flag,
	absoluteAnalog1Stick: AbsoluteAnalogStick,
	absoluteAnalog2Stick: AbsoluteAnalogStick,
	absoluteAnalog3Stick: AbsoluteAnalogStick,
	absoluteAnalog4Stick: AbsoluteAnalogStick,
	absoluteAnalog5Stick: AbsoluteAnalogStick,
	absoluteAnalog6Stick: AbsoluteAnalogStick,
	absoluteAnalog7Stick: AbsoluteAnalogStick,
	absoluteAnalog8Stick: AbsoluteAnalogStick,
	absoluteAnalog9Stick: AbsoluteAnalogStick,
	absoluteAnalog1X: int,
	absoluteAnalog2X: int,
	absoluteAnalog3X: int,
	absoluteAnalog4X: int,
	absoluteAnalog5X: int,
	absoluteAnalog6X: int,
	absoluteAnalog7X: int,
	absoluteAnalog8X: int,
	absoluteAnalog9X: int,
	absoluteAnalog1Y: int,
	absoluteAnalog2Y: int,
	absoluteAnalog3Y: int,
	absoluteAnalog4Y: int,
	absoluteAnalog5Y: int,
	absoluteAnalog6Y: int,
	absoluteAnalog7Y: int,
	absoluteAnalog8Y: int,
	absoluteAnalog9Y: int,
}) satisfies z.ZodType<webapi.AddonsOptions>;

export const WiiControls = z.object({
	'nunchuk.buttonC': int,
	'nunchuk.buttonZ': int,
	'nunchuk.analogStick.x.axisType': int,
	'nunchuk.analogStick.y.axisType': int,
	'classic.buttonA': int,
	'classic.buttonB': int,
	'classic.buttonX': int,
	'classic.buttonY': int,
	'classic.buttonL': int,
	'classic.buttonZL': int,
	'classic.buttonR': int,
	'classic.buttonZR': int,
	'classic.buttonMinus': int,
	'classic.buttonPlus': int,
	'classic.buttonHome': int,
	'classic.buttonUp': int,
	'classic.buttonDown': int,
	'classic.buttonLeft': int,
	'classic.buttonRight': int,
	'classic.analogLeftStick.x.axisType': int,
	'classic.analogLeftStick.y.axisType': int,
	'classic.analogRightStick.x.axisType': int,
	'classic.analogRightStick.y.axisType': int,
	'classic.analogLeftTrigger.axisType': int,
	'classic.analogRightTrigger.axisType': int,
	'taiko.buttonKatLeft': int,
	'taiko.buttonKatRight': int,
	'taiko.buttonDonLeft': int,
	'taiko.buttonDonRight': int,
	'guitar.buttonRed': int,
	'guitar.buttonGreen': int,
	'guitar.buttonYellow': int,
	'guitar.buttonBlue': int,
	'guitar.buttonOrange': int,
	'guitar.buttonPedal': int,
	'guitar.buttonMinus': int,
	'guitar.buttonPlus': int,
	'guitar.buttonStrumUp': int,
	'guitar.buttonStrumDown': int,
	'guitar.analogStick.x.axisType': int,
	'guitar.analogStick.y.axisType': int,
	'guitar.analogWhammyBar.axisType': int,
	'drum.buttonRed': int,
	'drum.buttonGreen': int,
	'drum.buttonYellow': int,
	'drum.buttonBlue': int,
	'drum.buttonOrange': int,
	'drum.buttonPedal': int,
	'drum.buttonMinus': int,
	'drum.buttonPlus': int,
	'drum.analogStick.x.axisType': int,
	'drum.analogStick.y.axisType': int,
	'turntable.buttonLeftRed': int,
	'turntable.buttonLeftGreen': int,
	'turntable.buttonLeftBlue': int,
	'turntable.buttonRightRed': int,
	'turntable.buttonRightGreen': int,
	'turntable.buttonRightBlue': int,
	'turntable.buttonMinus': int,
	'turntable.buttonPlus': int,
	'turntable.buttonEuphoria': int,
	'turntable.analogStick.x.axisType': int,
	'turntable.analogStick.y.axisType': int,
	'turntable.analogLeftTurntable.axisType': int,
	'turntable.analogRightTurntable.axisType': int,
	'turntable.analogEffects.axisType': int,
	'turntable.analogFader.axisType': int,
});

const MacroInput = z.object({
	buttonMask: uint,
	duration: uint,
	waitDuration: uint,
}) satisfies z.ZodType<webapi.MacroInput>;

const Macro = z.object({
	macroType: MacroType,
	macroLabel: z.string().max(64),
	macroInputs: z.array(MacroInput).max(30),
	enabled: Flag,
	useMacroTriggerButton: Flag,
	macroTriggerButton: uint,
	exclusive: Flag,
	interruptible: Flag,
	showFrames: Flag,
}) satisfies z.ZodType<webapi.Macro>;

export const MacroAddonOptions = z.object({
	macroList: z.array(Macro).max(6),
	macroBoardLedEnabled: Flag,
}) satisfies z.ZodType<webapi.MacroAddonOptions>;

const ReactiveLED = z.object({
	pin: int,
	action: GpioAction,
	modeDown: ReactiveLEDMode,
	modeUp: ReactiveLEDMode,
}) satisfies z.ZodType<webapi.ReactiveLED>;

export const ReactiveLEDs = z.object({
	leds: z.array(ReactiveLED).max(10),
}) satisfies z.ZodType<webapi.ReactiveLEDs>;

const HETrigger = z.object({
	action: GpioAction,
	active: int,
	idle: int,
	pressed: int,
	noise: int,
	rapidTrigger: z.boolean(),
	is_polarized: z.boolean(),
	rtPressSensitivity: int,
	rtReleaseSensitivity: int,
	rtSeparateSensitivity: z.boolean(),
	rtContinuous: z.boolean(),
}) satisfies z.ZodType<webapi.HETrigger>;

export const HETriggerCalibrations = z.object({
	triggers: z.array(HETrigger).max(32),
}) satisfies z.ZodType<webapi.HETriggerCalibrations>;

export const HETriggerCalibrationsRequest = HETriggerCalibrations.extend({
	heTriggerSwitchTravel: z.number(),
}) satisfies z.ZodType<webapi.HETriggerCalibrationsRequest>;

export const HETriggerOptions = z.object({
	muxChannels: uint,
	separateSelectPins: z.boolean(),
	muxes: z.array(HETriggerMux).max(4),
	muxADCPin0: int,
	muxADCPin1: int,
	muxADCPin2: int,
	muxADCPin3: int,
	heTriggerSmoothing: z.boolean(),
	heTriggerSmoothingFactor: uint,
}) satisfies z.ZodType<webapi.HETriggerOptions>;

export const HETriggerVoltageRequest = z.object({
	targetId: int,
}) satisfies z.ZodType<webapi.HETriggerVoltageRequest>;

// Only the mock server sends debug. It makes the UI simulate a reading.
export const HETriggerVoltage = z.union([
	z.object({
		voltage: int,
		debug: z.boolean().optional(),
	}) satisfies z.ZodType<webapi.HETriggerVoltage>,
	Failure,
]);

// -1 for a trigger that is not scanned
export const HETriggerVoltages = z.union([
	z.object({
		voltages: z.array(int).max(32),
	}) satisfies z.ZodType<webapi.HETriggerVoltages>,
	Failure,
]);

export const JoystickCenter = z.union([
	z.object({
		success: z.literal(true),
		pinX: int,
		pinY: int,
		x: int,
		y: int,
	}),
	z.object({
		success: z.literal(false),
		error: z.string(),
	}),
]) satisfies z.ZodType<webapi.IJoystickCenter>;

// Base64 encoded
export const PS4Options = z.object({
	N: z.string().max(344),
	E: z.string().max(8),
	P: z.string().max(172),
	Q: z.string().max(172),
	serial: z.string().max(24),
	signature: z.string().max(344),
}) satisfies z.ZodType<webapi.PS4Options>;

// The whole config, as in config.proto. The UI does not use it.
export const Config = z.record(z.string(), z.unknown());
