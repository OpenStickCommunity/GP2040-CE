import * as z from 'zod/mini';
import { ButtonLayout, ButtonLayoutRight } from '@proto/enums';
import type { webapi } from '@proto/webapi';
import { parseLayoutCode } from '../Services/CustomLayout';
import { formNumber } from '../Services/FormSchema';

export const SPLASH_TEXT_LINE_COUNTS = [1, 2, 3];
export const SPLASH_TEXT_MAX_LENGTH = 21;

const ON_OFF = [0, 1];

const splashTextLine = (label: string) =>
	z.optional(z.string()).check(
		z.refine(
			(text) => (text ?? '').length <= SPLASH_TEXT_MAX_LENGTH,
			`${label} must be at most ${SPLASH_TEXT_MAX_LENGTH} characters`,
		),
		z.refine(
			(text) => /^[ -~]*$/.test(text ?? ''),
			'Only standard keyboard characters are supported',
		),
	);

const fields = {
	enabled: formNumber('Enabled?', { oneOf: ON_OFF }),
	flipDisplay: formNumber('Flip Display', { oneOf: [0, 1, 2, 3] }),
	invertDisplay: formNumber('Invert Display', { oneOf: ON_OFF }),
	displayContrast: formNumber('Display Contrast', { min: 38, max: 255 }),
	turnOffWhenSuspended: formNumber('Turn Off When Suspended'),
	buttonLayout: formNumber('Button Layout Left', { required: true }),
	buttonLayoutRight: formNumber('Button Layout Right', { required: true }),
	buttonLayoutOrientation: formNumber('Layout Reversed'),
	splashMode: formNumber('Splash Screen', { required: true, oneOf: [0, 3] }),
	splashDuration: formNumber('Splash Duration', { required: true, min: 0 }),
	splashTextEnabled: formNumber('Splash Text Enabled?'),
	splashTextFirst: formNumber('Splash Text First?'),
	splashTextDuration: formNumber('Splash Text Duration', {
		required: true,
		min: 0,
	}),
	splashTextLineCount: formNumber('Splash Text Lines', {
		required: true,
		oneOf: SPLASH_TEXT_LINE_COUNTS,
	}),
	splashTextLine1: splashTextLine('Splash Text Line 1'),
	splashTextLine2: splashTextLine('Splash Text Line 2'),
	splashTextLine3: splashTextLine('Splash Text Line 3'),
	displaySaverTimeout: formNumber('Display Saver Timeout', {
		required: true,
		min: 0,
	}),
	displaySaverMode: formNumber('Screen Saver', { required: true, min: 0 }),
	inputMode: formNumber('Display Input Mode'),
	turboMode: formNumber('Display Turbo Mode'),
	dpadMode: formNumber('Display D-Pad Mode'),
	socdMode: formNumber('Display SOCD Mode'),
	macroMode: formNumber('Display Macro Mode'),
	profileMode: formNumber('Display Profile Mode'),
	inputHistoryEnabled: formNumber('Input History Enabled?'),
	inputHistoryLength: formNumber('Input History Length'),
	inputHistoryCol: formNumber('Input History Column Position'),
	inputHistoryRow: formNumber('Input History Row Position'),
	customLayoutA: z.optional(z.string()),
	customLayoutB: z.optional(z.string()),
} satisfies Partial<Record<keyof webapi.IDisplayOptions, z.ZodMiniType>>;

export const displayOptionsSchema = (maxPin: number) => {
	const layoutCode = (
		field: 'customLayoutA' | 'customLayoutB',
		isUsed: (values: z.output<z.ZodMiniObject<typeof fields>>) => boolean,
	) =>
		z.superRefine<z.output<z.ZodMiniObject<typeof fields>>>(
			(values, context) => {
				if (!isUsed(values)) return;
				const { error } = parseLayoutCode(values[field] ?? '', maxPin);
				if (error !== null)
					context.addIssue({ code: 'custom', path: [field], message: error });
			},
			// Also check the layout when another field is invalid
			{ when: () => true },
		);

	return z.object(fields).check(
		layoutCode(
			'customLayoutA',
			({ buttonLayout }) =>
				buttonLayout === ButtonLayout.BUTTON_LAYOUT_CUSTOM_DEFINED_A,
		),
		layoutCode(
			'customLayoutB',
			({ buttonLayoutRight }) =>
				buttonLayoutRight === ButtonLayoutRight.BUTTON_LAYOUT_CUSTOM_DEFINED_B,
		),
	);
};
