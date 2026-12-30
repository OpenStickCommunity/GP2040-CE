import * as z from 'zod/mini';
import type { webapi } from '@proto/webapi';
import { formNumber } from '../Services/FormSchema';

export const MACRO_INPUTS_MAX = 30;
export const MACRO_LABEL_MAX_BYTES = 64;

type Fields<Message> = Record<keyof Message, z.ZodMiniType>;

const macroInput = z.object({
	buttonMask: formNumber('Button', { required: true }),
	duration: formNumber('Duration', { required: true, min: 0 }),
	waitDuration: formNumber('Wait duration', { required: true, min: 0 }),
} satisfies Fields<webapi.IMacroInput>);

const macro = z.object({
	macroType: formNumber('Activation type'),
	macroLabel: z
		.optional(z.string())
		.check(
			z.refine(
				(label) =>
					new TextEncoder().encode(label).length <= MACRO_LABEL_MAX_BYTES,
				'Name is too long',
			),
		),
	enabled: formNumber('Enabled'),
	exclusive: formNumber('Exclusive'),
	interruptible: formNumber('Interruptible'),
	showFrames: formNumber('Show frames'),
	useMacroTriggerButton: formNumber('Use trigger button'),
	macroTriggerButton: formNumber('Trigger button'),
	macroInputs: z.optional(
		z
			.array(macroInput)
			.check(z.maxLength(MACRO_INPUTS_MAX, 'Exceeded maximum inputs')),
	),
} satisfies Fields<webapi.IMacro>);

export const macroAddonOptionsSchema = z.object({
	macroList: z.optional(z.array(macro)),
	macroBoardLedEnabled: formNumber('Board LED'),
} satisfies Fields<webapi.IMacroAddonOptions>);
