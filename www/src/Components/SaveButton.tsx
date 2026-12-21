import { useEffect } from 'react';
import { Button } from 'react-bootstrap';
import { useTranslation } from 'react-i18next';

import useSaveStore from '../Store/useSaveStore';

const RESULTS = {
	saved: { variant: 'success', labelKey: 'Common:saved-success-message' },
	failed: { variant: 'danger', labelKey: 'Common:saved-error-message' },
	invalid: { variant: 'warning', labelKey: 'Common:saved-invalid-message' },
};

const SAVED_MESSAGE_MS = 5000;

const SaveButton = ({ className = '' }: { className?: string }) => {
	const { t } = useTranslation('');
	const save = useSaveStore((state) => state.save);
	const dirty = useSaveStore((state) => state.dirty);
	const saving = useSaveStore((state) => state.runningSave !== null);
	const result = useSaveStore((state) => state.result);
	const resultCount = useSaveStore((state) => state.resultCount);
	const runSave = useSaveStore((state) => state.runSave);
	const clearResult = useSaveStore((state) => state.clearResult);

	// Errors stay until the next save
	useEffect(() => {
		if (result !== 'saved') return;
		const timeout = setTimeout(clearResult, SAVED_MESSAGE_MS);
		return () => clearTimeout(timeout);
	}, [result, resultCount]);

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
					className={`navbar-save-result alert alert-${RESULTS[result].variant}`}
					role="status"
				>
					{t(RESULTS[result].labelKey)}
				</div>
			)}
		</div>
	);
};

export default SaveButton;
