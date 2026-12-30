import * as z from 'zod/mini';
import { PLEDType } from '@proto/enums';
import type { webapi } from '@proto/webapi';
import { GRID_SIZE } from '../Pages/LedConfigPage/ledFormUtils';
import {
	type DependentField,
	formBoolean,
	formFields,
	formNumber,
	formPin,
	type FormFields,
	toNumber,
} from '../Services/FormSchema';

const required = (label: string) => formNumber(label, { required: true });
const colors = z.array(formNumber('Color'), 'Colors are required');

const playerLedPin =
	(number: number): DependentField =>
	({ pledType }) =>
		toNumber(pledType) === PLEDType.PLED_TYPE_PWM
			? formPin(`Player LED Pin ${number}`, { integer: true, min: -1 })
			: z.optional(z.unknown());

const ledOptions = formFields({
	dataPin: formPin('Data Pin', { required: true }),
	ledFormat: formNumber('LED Format', {
		required: true,
		integer: true,
		min: 0,
		max: 3,
	}),
	brightnessMaximum: formNumber('Max Brightness', {
		required: true,
		integer: true,
		min: 0,
		max: 100,
	}),
	turnOffWhenSuspended: formBoolean('Turn Off When Suspended'),
	pledType: required('Player LED Type'),
	pledPin1: playerLedPin(1),
	pledPin2: playerLedPin(2),
	pledPin3: playerLedPin(3),
	pledPin4: playerLedPin(4),
} satisfies FormFields<webapi.ILedOptions>);

const profile = z.object({
	bEnabled: required('Enabled'),
	bUseCaseLightsInPressedAnimations: required('Use Case Lights'),
	baseCaseEffect: required('Case Effect'),
	baseNonPressedEffect: required('Idle Effect'),
	basePressedEffect: required('Pressed Effect'),
	buttonPressFadeOutTimeInMs: required('Fade Out Time'),
	buttonPressHoldTimeInMs: required('Hold Time'),
	nonButtonStaticColors: colors,
	nonPressedSpecialColor: required('Idle Special Color'),
	notPressedStaticColors: colors,
	pressedSpecialColor: required('Pressed Special Color'),
	pressedStaticColors: z.optional(colors),
	extNotPressedStaticColors: z.optional(colors),
	extPressedStaticColors: z.optional(colors),
	caseSpecialColor: required('Case Special Color'),
	bNonPressedSpecialColorIsRainbow: required('Idle Rainbow'),
	bPressedSpecialColorIsRainbow: required('Pressed Rainbow'),
	bCaseSpecialColorIsRainbow: required('Case Rainbow'),
	nonPressedContextParam: required('Idle Parameter'),
	pressedContextParam: required('Pressed Parameter'),
	caseContextParam: required('Case Parameter'),
	baseCycleTime: required('Idle Cycle Time'),
	basePressedCycleTime: required('Pressed Cycle Time'),
	baseCaseCycleTime: required('Case Cycle Time'),
} satisfies FormFields<webapi.IAnimationProfile>);

const animationOptions = z.object({
	baseProfileIndex: required('Profile'),
	brightness: formNumber('Brightness', { required: true, min: 0, max: 10 }),
	idletimeout: formNumber('Idle Timeout', {
		required: true,
		min: 0,
		max: 300,
	}),
	profiles: z.optional(z.array(profile)),
} satisfies FormFields<webapi.IAnimationSettings>);

const coordinate = (label: string) =>
	formNumber(label, { required: true, min: 0, max: GRID_SIZE - 1 });

const light = z.object({
	GPIOPinOrNonButtonIndex: required('Pin'),
	firstLedIndex: formNumber('First LED index', { required: true, min: 0 }),
	lightType: required('Light Type'),
	inputSource: formNumber('Input Source'),
	numLedsOnLight: formNumber('Number of LEDs on Light', {
		required: true,
		min: 1,
	}),
	xCoord: coordinate('X coordinate'),
	yCoord: coordinate('Y coordinate'),
} satisfies FormFields<webapi.ILight>);

export const lightsSchema = z.optional(
	z.array(light).check(
		z.superRefine(
			(lights, context) => {
				const positions = lights.map(
					(light) => `${light?.xCoord},${light?.yCoord}`,
				);
				positions.forEach((position, index) => {
					if (positions.filter((other) => other === position).length < 2)
						return;
					for (const field of ['xCoord', 'yCoord'])
						context.addIssue({
							code: 'custom',
							path: [index, field],
							message: 'Overlapping light',
						});
				});
			},
			// Also check the positions when another field is invalid
			{ when: () => true },
		),
	),
);

export const ledConfigSchema = (values: {
	ledOptions: Record<string, unknown>;
}) =>
	z.object({
		ledOptions: ledOptions(values.ledOptions),
		AnimationOptions: animationOptions,
		Lights: lightsSchema,
	});
