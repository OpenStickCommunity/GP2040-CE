import { useEffect, useRef, useState } from 'react';
import { useFormikContext } from 'formik';
import { reach } from 'yup';
import cloneDeep from 'lodash/cloneDeep';

import useSaveStore from '../Store/useSaveStore';
import { isSameSetting, useHeaderSave } from '../Hooks/useHeaderSave';

type FormikHeaderSaveProps = {
	// Names the settings that aren't on the page
	schema?: unknown;
	// Unsaved changes outside the form
	dirty?: boolean;
};

// Formik nests its errors, so list each setting's path
const errorPaths = (errors: unknown, path = ''): string[] => {
	if (typeof errors === 'string') return [path];
	if (!errors || typeof errors !== 'object') return [];
	return Object.entries(errors).flatMap(([key, error]) =>
		errorPaths(
			error,
			Array.isArray(errors) ? `${path}[${key}]` : path ? `${path}.${key}` : key,
		),
	);
};

// Inputs are named with brackets or dots
const findInput = (form: HTMLFormElement, path: string) => {
	const dotted = path.replace(/\[(\d+)\]/g, '.$1');
	return form.querySelector<HTMLElement>(
		`[name="${CSS.escape(path)}"], [name="${CSS.escape(dotted)}"]`,
	);
};

const inputLabel = (form: HTMLFormElement, input: HTMLElement) => {
	const label = input.id
		? form.querySelector(`label[for="${CSS.escape(input.id)}"]`)
		: null;
	let text = label?.textContent?.trim();
	let node = input.parentElement;
	for (let depth = 0; !text && node && node !== form && depth < 3; depth++) {
		text = node.querySelector('label, .form-label')?.textContent?.trim();
		node = node.parentElement;
	}
	return text || undefined;
};

const schemaLabel = (schema: unknown, path: string) => {
	if (!schema) return undefined;
	try {
		const field = reach(schema as never, path) as {
			describe?: () => { label?: string };
		};
		return field.describe?.().label;
	} catch {
		return undefined;
	}
};

// Place this last in the form, so it compares the values after the page
// corrects them
const FormikHeaderSave = ({ schema, dirty = false }: FormikHeaderSaveProps) => {
	const { values, initialValues, submitForm, validateForm } =
		useFormikContext();
	const savedCount = useSaveStore((state) => state.savedCount);
	const reportSave = useSaveStore((state) => state.reportSave);
	const [formDirty, setFormDirty] = useState(false);

	const anchor = useRef<HTMLSpanElement>(null);
	const unchangedValues = useRef<unknown>(null);
	const loadedValues = useRef<unknown>(null);
	const sentValues = useRef<unknown>(null);
	const lastSavedCount = useRef(savedCount);

	// Runs after every render, as some pages change the values in place
	useEffect(() => {
		// Compare with the last loaded or saved values
		if (initialValues !== loadedValues.current) {
			loadedValues.current = initialValues;
			unchangedValues.current = cloneDeep(initialValues);
		}
		if (savedCount !== lastSavedCount.current) {
			lastSavedCount.current = savedCount;
			unchangedValues.current = sentValues.current;
		}
		setFormDirty(!isSameSetting(values, unchangedValues.current));
	});

	useHeaderSave(async () => {
		const form = anchor.current?.closest('form');
		// Check the limits set on each input, as a submit button does
		if (form && !form.noValidate && !form.checkValidity()) {
			const inputs = Array.from(
				form.querySelectorAll<HTMLElement>(
					'input:invalid, select:invalid, textarea:invalid',
				),
			);
			form.reportValidity();
			const names = inputs.map((input) => inputLabel(form, input));
			reportSave('invalid', [...new Set(names.filter(Boolean) as string[])]);
			return;
		}
		const paths = errorPaths(await validateForm());
		if (paths.length > 0) {
			const inputs = paths.map((path) => form && findInput(form, path));
			const names = paths.map((path, index) => {
				const input = inputs[index];
				return (
					(form && input && inputLabel(form, input)) ||
					schemaLabel(schema, path) ||
					path
				);
			});
			// Settings on closed tabs can't be scrolled to
			const shown = inputs.find((input) => input?.offsetParent);
			shown?.scrollIntoView({ block: 'center' });
			shown?.focus({ preventScroll: true });
			reportSave('invalid', [...new Set(names)]);
			return;
		}
		sentValues.current = cloneDeep(values);
		await submitForm();
	}, formDirty || dirty);

	return <span ref={anchor} hidden />;
};

export default FormikHeaderSave;
