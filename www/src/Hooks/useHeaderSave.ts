import { useEffect, useRef } from 'react';
import isEqualWith from 'lodash/isEqualWith';

import useAddonSaveStore from '../Store/useAddonSaveStore';
import useSaveStore from '../Store/useSaveStore';

// Inputs give numbers as strings and switches give booleans
const compareByValue = (a: unknown, b: unknown) => {
	if (typeof a === typeof b) return undefined;
	const isScalar = (value: unknown) =>
		typeof value === 'number' ||
		typeof value === 'boolean' ||
		(typeof value === 'string' && value.trim() !== '');
	if (!isScalar(a) || !isScalar(b)) return undefined;
	return Number(a) === Number(b);
};

export const isSameSetting = (a: unknown, b: unknown) =>
	isEqualWith(a, b, compareByValue);

// Shows the header's Save button while the page is open
export const useHeaderSave = (
	save: () => Promise<void> | void,
	dirty: boolean,
) => {
	const register = useSaveStore((state) => state.register);
	const unregister = useSaveStore((state) => state.unregister);
	const setDirty = useSaveStore((state) => state.setDirty);
	const saveRef = useRef(save);

	useEffect(() => {
		saveRef.current = save;
	});

	useEffect(() => {
		register(async () => {
			await saveRef.current();
		});
		return unregister;
	}, []);

	useEffect(() => {
		setDirty(dirty);
	}, [dirty]);
};

// Saves an add-on that has its own request with the Add-ons page
export const useAddonSave = (
	key: string,
	// Shown if this save fails
	label: string,
	dirty: boolean,
	save: () => Promise<boolean>,
) => {
	const setAddonSave = useAddonSaveStore((state) => state.setAddonSave);
	const removeAddonSave = useAddonSaveStore((state) => state.removeAddonSave);
	const saveRef = useRef(save);

	useEffect(() => {
		saveRef.current = save;
	});

	useEffect(() => {
		setAddonSave(key, { label, dirty, save: () => saveRef.current() });
	}, [key, label, dirty]);

	useEffect(() => () => removeAddonSave(key), [key]);
};
