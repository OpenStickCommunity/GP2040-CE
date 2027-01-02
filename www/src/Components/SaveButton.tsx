import { useEffect } from 'react';
import { Button } from 'react-bootstrap';
import { useTranslation } from 'react-i18next';

import useSaveStore, { SaveResult } from '../Store/useSaveStore';

const VARIANTS = {
	saved: 'success',
	failed: 'danger',
	invalid: 'warning',
};

const SAVED_MESSAGE_MS = 5000;
const MAX_NAMED_SETTINGS = 3;
// React already escapes the names
const interpolation = { escapeValue: false };

const SaveButton = ({ className = '' }: { className?: string }) => {
	const { t } = useTranslation('');
	const save = useSaveStore((state) => state.save);
	const dirty = useSaveStore((state) => state.dirty);
	const saving = useSaveStore((state) => state.runningSave !== null);
	const result = useSaveStore((state) => state.result);
	const resultNames = useSaveStore((state) => state.resultNames);
	const resultCount = useSaveStore((state) => state.resultCount);
	const runSave = useSaveStore((state) => state.runSave);
	const clearResult = useSaveStore((state) => state.clearResult);

	// Errors stay until the next save
	useEffect(() => {
		if (result !== 'saved') return;
		const timeout = setTimeout(clearResult, SAVED_MESSAGE_MS);
		return () => clearTimeout(timeout);
	}, [result, resultCount]);

	const message = (result: SaveResult) => {
		if (result === 'saved') return t('Common:saved-success-message');
		if (result === 'failed')
			return resultNames.length
				? t('Common:saved-error-part-message', {
						part: resultNames[0],
						interpolation,
					})
				: t('Common:saved-error-message');
		if (!resultNames.length) return t('Common:saved-invalid-message');
		const named = resultNames.slice(0, MAX_NAMED_SETTINGS).join(', ');
		const fields =
			resultNames.length > MAX_NAMED_SETTINGS
				? t('Common:saved-invalid-more-settings', {
						settings: named,
						count: resultNames.length - MAX_NAMED_SETTINGS,
						interpolation,
					})
				: named;
		return t('Common:saved-invalid-settings-message', {
			settings: fields,
			interpolation,
		});
	};

	if (!save) return null;

	return (
		<div className={`navbar-save ${className}`}>
			<Button
				variant={dirty ? 'primary' : 'secondary'}
				disabled={!dirty || saving}
				onClick={runSave}
			>
				{t('Common:button-save-label')}
			</Button>
			{result && (
				<div
					className={`navbar-save-result alert alert-${VARIANTS[result]}`}
					role="status"
				>
					{message(result)}
				</div>
			)}
		</div>
	);
};

export default SaveButton;
