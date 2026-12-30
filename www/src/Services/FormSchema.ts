import get from 'lodash/get';
import set from 'lodash/set';
import * as z from 'zod/mini';
import type { webapi } from '@proto/webapi';
import { createEnumRecord } from './Utilities';

type FormValues = Record<string, unknown>;

// For rules that depend on other fields, see formFields
export type DependentField = (values: FormValues) => z.ZodMiniType;
export type FormField = z.ZodMiniType | DependentField;
export type FormFields<Message> = Partial<Record<keyof Message, FormField>>;
export type AddonFields = FormFields<webapi.IAddonsOptions>;

type NumberRules = {
	required?: boolean;
	integer?: boolean;
	min?: number;
	moreThan?: number;
	max?: number;
	oneOf?: number[];
};

// Selects give text and empty number inputs give ''
export const toNumber = (value: unknown) => {
	if (typeof value !== 'string') return value;
	return value.trim() === '' ? undefined : Number(value);
};

export const formNumber = (
	label: string,
	{ required = false, integer, min, moreThan, max, oneOf }: NumberRules = {},
) => {
	const checks = [];
	if (integer)
		checks.push(
			z.refine<number>(Number.isInteger, `${label} must be an integer`),
		);
	if (min !== undefined)
		checks.push(
			z.minimum(min, `${label} must be greater than or equal to ${min}`),
		);
	if (moreThan !== undefined)
		checks.push(z.gt(moreThan, `${label} must be greater than ${moreThan}`));
	if (max !== undefined)
		checks.push(
			z.maximum(max, `${label} must be less than or equal to ${max}`),
		);
	if (oneOf)
		checks.push(
			z.refine<number>(
				(value) => oneOf.includes(value),
				`${label} must be one of the following values: ${oneOf.join(', ')}`,
			),
		);

	const number = z
		.number({
			error: ({ input }) =>
				input === undefined
					? `${label} is a required field`
					: `${label} must be a number`,
		})
		.check(...checks);
	return z.pipe(z.transform(toNumber), required ? number : z.optional(number));
};

export const formEnum = (
	label: string,
	values: Record<string, string | number>,
	rules: NumberRules = {},
) =>
	formNumber(label, {
		...rules,
		oneOf: Object.values(createEnumRecord(values)).map(Number),
	});

// Switches give 0 or 1
const toBoolean = (value: unknown) => {
	if (/^(true|1)$/i.test(String(value))) return true;
	if (/^(false|0)$/i.test(String(value))) return false;
	return value === '' ? undefined : value;
};

export const formBoolean = (label: string) =>
	z.pipe(
		z.transform(toBoolean),
		z.optional(z.boolean(`${label} must be on or off`)),
	);

// The pins in use are only known after AppContext has loaded them
let isPinAvailable: (pin: number) => boolean = () => true;
export const setPinCheck = (check: typeof isPinAvailable) => {
	isPinAvailable = check;
};

export const formPin = (label: string, rules?: NumberRules) =>
	formNumber(label, rules).check(
		z.refine((pin) => pin === undefined || isPinAvailable(pin), {
			error: ({ input }) => `${input} is unavailable/already assigned!`,
		}),
	);

// Fields that are only checked when `name` is on. A pin or number is left out of
// the result when it is off, so that its saved value is kept
const leftOut = z.transform(() => undefined);

const whenOn =
	(
		name: string,
		field: z.ZodMiniType,
		otherwise: z.ZodMiniType = leftOut,
	): DependentField =>
	(values) =>
		toNumber(values[name]) === 1 ? field : otherwise;

export const pinWhen = (name: string, label: string, rules?: NumberRules) =>
	whenOn(name, formPin(label, rules));

export const rangeWhen = (
	name: string,
	label: string,
	min: number,
	max: number,
	rules?: NumberRules,
) => whenOn(name, formNumber(label, { required: true, min, max, ...rules }));

export const selectionWhen = (
	name: string,
	label: string,
	choices: { value: number }[],
) =>
	whenOn(
		name,
		formNumber(label, { required: true, oneOf: choices.map((o) => o.value) }),
		z.optional(z.unknown()),
	);

export const formFields =
	(fields: Record<string, FormField>) => (values: FormValues) =>
		z.looseObject(
			Object.fromEntries(
				Object.entries(fields).map(([name, field]) => [
					name,
					typeof field === 'function' ? field(values) : field,
				]),
			),
		);

// For the `validate` prop of Formik
export const formikValidate =
	<Values>(schema: z.ZodMiniType | ((values: Values) => z.ZodMiniType)) =>
	(values: Values) => {
		const errors = {};
		const { error } = (
			typeof schema === 'function' ? schema(values) : schema
		).safeParse(values, { jitless: true });
		for (const { path, message } of error?.issues ?? [])
			if (!get(errors, path)) set(errors, path, message);
		return errors;
	};
