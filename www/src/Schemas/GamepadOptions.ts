import * as z from 'zod/mini';
import {
	DpadMode,
	ForcedSetupMode,
	GamepadHotkey,
	GenericDpadMode,
	InputModeAuthType,
	InputModeDeviceType,
	KeyboardInterfaceXInputMode,
	PS4ControllerIDMode,
	SOCDMode,
	Switch2ProColorPreset,
	Switch2ProIdentity,
	Switch2ProJoyCon2ColorPreset,
	SwitchProColorPreset,
	SwitchProControllerType,
	SwitchProJoyConColorPreset,
} from '@proto/enums';
import type { webapi } from '@proto/webapi';
import { advancedSOCDScheme } from '../Components/AdvancedSOCD';
import { INPUT_MODE_OPTIONS } from '../Data/InputBootModes';
import { formEnum, formNumber, type FormFields } from '../Services/FormSchema';

const INPUT_MODES = INPUT_MODE_OPTIONS.map(({ value }) => value);
const NO_BOOT_MODE = -1;

const usbHexID = z
	.string('Valid USB hex ID required')
	.check(z.regex(/^[0-9a-f]{4}$/i, 'Valid USB hex ID required'));

const bootInputMode = (label: string) =>
	formNumber(label, { required: true, oneOf: [NO_BOOT_MODE, ...INPUT_MODES] });

const hotkey = z.object({
	action: formEnum('Hotkey Action', GamepadHotkey, { required: true }),
	buttonsMask: formNumber('Button Mask', { required: true }),
	auxMask: formNumber('Function Key', { required: true }),
} satisfies FormFields<webapi.IHotkey>);

const hotkeys = {
	hotkey01: hotkey,
	hotkey02: hotkey,
	hotkey03: hotkey,
	hotkey04: hotkey,
	hotkey05: hotkey,
	hotkey06: hotkey,
	hotkey07: hotkey,
	hotkey08: hotkey,
	hotkey09: hotkey,
	hotkey10: hotkey,
	hotkey11: hotkey,
	hotkey12: hotkey,
	hotkey13: hotkey,
	hotkey14: hotkey,
	hotkey15: hotkey,
	hotkey16: hotkey,
} satisfies FormFields<webapi.IGamepadOptions>;

export const HOTKEY_NAMES = Object.keys(hotkeys);

const fields = {
	dpadMode: formEnum('D-Pad Mode', DpadMode, { required: true }),
	inputMode: formNumber('Input Mode', { required: true, oneOf: INPUT_MODES }),
	inputDeviceType: formEnum('Input Mode Device Type', InputModeDeviceType, {
		required: true,
	}),
	socdMode: formEnum('SOCD Cleaning Mode', SOCDMode, { required: true }),
	switchTpShareForDs4: formNumber('Switch Touchpad and Share', {
		required: true,
	}),
	ps4ControllerIDMode: formEnum(
		'PS4 Controller Identification Mode',
		PS4ControllerIDMode,
		{ required: true },
	),
	switchProControllerType: formEnum(
		'Switch Pro Controller Type',
		SwitchProControllerType,
	),
	switchProColorPreset: formEnum(
		'Switch Pro Controller Colors',
		SwitchProColorPreset,
	),
	switchProBodyColor: formNumber('Switch Pro Body Color'),
	switchProButtonsColor: formNumber('Switch Pro Buttons Color'),
	switchProLeftGripColor: formNumber('Switch Pro Left Grip Color'),
	switchProRightGripColor: formNumber('Switch Pro Right Grip Color'),
	switchProJoyConColorPreset: formEnum(
		'Joy-Con Colors',
		SwitchProJoyConColorPreset,
	),
	switchProJoyConLeftBodyColor: formNumber('Joy-Con (L) Body Color'),
	switchProJoyConLeftButtonsColor: formNumber('Joy-Con (L) Buttons Color'),
	switchProJoyConRightBodyColor: formNumber('Joy-Con (R) Body Color'),
	switchProJoyConRightButtonsColor: formNumber('Joy-Con (R) Buttons Color'),
	switch2ProJoyCon2ColorPreset: formEnum(
		'Joy-Con 2 Colors',
		Switch2ProJoyCon2ColorPreset,
	),
	switch2ProJoyCon2LeftBodyColor: formNumber('Joy-Con 2 (L) Body Color'),
	switch2ProJoyCon2LeftButtonsColor: formNumber('Joy-Con 2 (L) Buttons Color'),
	switch2ProJoyCon2LeftAccentColor: formNumber('Joy-Con 2 (L) Accent Color'),
	switch2ProJoyCon2LeftStickColor: formNumber('Joy-Con 2 (L) Stick Color'),
	switch2ProJoyCon2RightBodyColor: formNumber('Joy-Con 2 (R) Body Color'),
	switch2ProJoyCon2RightButtonsColor: formNumber('Joy-Con 2 (R) Buttons Color'),
	switch2ProJoyCon2RightAccentColor: formNumber('Joy-Con 2 (R) Accent Color'),
	switch2ProJoyCon2RightStickColor: formNumber('Joy-Con 2 (R) Stick Color'),
	switch2ProIdentity: formEnum('Switch 2 Controller Type', Switch2ProIdentity),
	switch2ProColorPreset: formEnum(
		'Switch 2 Pro Controller Colors',
		Switch2ProColorPreset,
	),
	switch2ProBodyColor: formNumber('Switch 2 Pro Body Color'),
	switch2ProButtonsColor: formNumber('Switch 2 Pro Buttons Color'),
	switch2ProHighlightColor: formNumber('Switch 2 Pro Highlight Color'),
	switch2ProGripColor: formNumber('Switch 2 Pro Grip Color'),
	switch2ProLeftShoulderColor: formNumber('Switch 2 Pro Left Shoulder Color'),
	switch2ProRightShoulderColor: formNumber('Switch 2 Pro Right Shoulder Color'),
	switch2ProStickColor: formNumber('Switch 2 Pro Stick Color'),
	switch2ProLeftRingColor: formNumber('Switch 2 Pro Left Ring Color'),
	switch2ProRightRingColor: formNumber('Switch 2 Pro Right Ring Color'),
	genericDpadMode: formEnum('Generic HID D-Pad Mode', GenericDpadMode, {
		required: true,
	}),
	forcedSetupMode: formEnum('SOCD Cleaning Mode', ForcedSetupMode, {
		required: true,
	}),
	lockHotkeys: formNumber('Lock Hotkeys', { required: true }),
	fourWayMode: formNumber('4-Way Joystick Mode', { required: true }),
	profileNumber: formNumber('Profile Number', { required: true }),
	ps4AuthType: formEnum('PS4 Authentication Type', InputModeAuthType, {
		required: true,
	}),
	ps5AuthType: formEnum('PS5 Authentication Type', InputModeAuthType, {
		required: true,
	}),
	xinputAuthType: formEnum('X-Input Authentication Type', InputModeAuthType, {
		required: true,
	}),
	debounceDelay: formNumber('Debounce Delay', { required: true }),
	miniMenuGamepadInput: formNumber('Mini Menu', { required: true }),
	keyboardInterfaceEnabled: formNumber('Keyboard Interface', {
		required: true,
	}),
	keyboardInterfaceXInputMode: formEnum(
		'XInput Keyboard',
		KeyboardInterfaceXInputMode,
		{ required: true },
	),
	inputModeB1: bootInputMode('B1 Input Mode'),
	inputModeB2: bootInputMode('B2 Input Mode'),
	inputModeB3: bootInputMode('B3 Input Mode'),
	inputModeB4: bootInputMode('B4 Input Mode'),
	inputModeL1: bootInputMode('L1 Input Mode'),
	inputModeL2: bootInputMode('L2 Input Mode'),
	inputModeR1: bootInputMode('R1 Input Mode'),
	inputModeR2: bootInputMode('R2 Input Mode'),
	usbDescProduct: z.optional(z.string()),
	usbDescManufacturer: z.optional(z.string()),
	usbDescVersion: z.optional(z.string()),
	usbVendorID: usbHexID,
	usbProductID: usbHexID,
} satisfies FormFields<webapi.IGamepadOptions>;

export const gamepadOptionsSchema = z
	.object({ ...hotkeys, ...advancedSOCDScheme, ...fields })
	.check(
		z.superRefine(
			(values, context) => {
				const set = Object.keys(hotkeys).flatMap((name) => {
					const { buttonsMask = 0, auxMask = 0 } =
						values[name as keyof typeof hotkeys] ?? {};
					return buttonsMask + auxMask
						? [{ name, buttons: `${buttonsMask},${auxMask}` }]
						: [];
				});
				for (const { name, buttons } of set)
					if (
						set.some(
							(other) => other.name !== name && other.buttons === buttons,
						)
					)
						context.addIssue({
							code: 'custom',
							path: [name],
							message: 'Duplicate button combinations are not allowed',
						});
			},
			// Also check the hotkeys when another field is invalid
			{ when: () => true },
		),
	);
