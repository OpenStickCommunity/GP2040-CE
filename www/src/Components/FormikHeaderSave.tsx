import { useEffect, useRef, useState } from 'react';
import { useFormikContext } from 'formik';
import cloneDeep from 'lodash/cloneDeep';

import useSaveStore from '../Store/useSaveStore';
import { isSameSetting, useHeaderSave } from '../Hooks/useHeaderSave';

type FormikHeaderSaveProps = {
	// Unsaved changes outside the form
	dirty?: boolean;
};

// Place this last in the form, so it compares the values after the page
// corrects them
const FormikHeaderSave = ({ dirty = false }: FormikHeaderSaveProps) => {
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
		// Check the limits set on each input, as a submit button does
		const form = anchor.current?.closest('form');
		if (form && !form.noValidate && !form.reportValidity()) {
			reportSave('invalid');
			return;
		}
		const errors = await validateForm();
		if (Object.keys(errors).length > 0) {
			reportSave('invalid');
			return;
		}
		sentValues.current = cloneDeep(values);
		await submitForm();
	}, formDirty || dirty);

	return <span ref={anchor} hidden />;
};

export default FormikHeaderSave;
