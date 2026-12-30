import { useTranslation } from 'react-i18next';
import {
	type AddonFields,
	formNumber,
	selectionWhen,
} from '../Services/FormSchema';

import Section from '../Components/Section';
import FormSelect from '../Components/FormSelect';
import { FormCheck } from 'react-bootstrap';
import { AddonPropTypes } from '../Pages/AddonsConfigPage';

const ON_BOARD_LED_MODES = [
	{ label: 'Off', value: 0 },
	{ label: 'Mode Indicator', value: 1 },
	{ label: 'Input Test', value: 2 },
	{ label: 'PS4/5 Authentication', value: 3 },
];

export const onBoardLedScheme = {
	BoardLedAddonEnabled: formNumber('Board LED Add-On Enabled', {
		required: true,
	}),
	onBoardLedMode: selectionWhen(
		'BoardLedAddonEnabled',
		'On-Board LED Mode',
		ON_BOARD_LED_MODES,
	),
} satisfies AddonFields;

export const onBoardLedState = {
	onBoardLedMode: 0,
	BoardLedAddonEnabled: 0,
};

const OnBoardLed = ({
	values,
	errors,
	handleChange,
	handleCheckbox,
}: AddonPropTypes) => {
	const { t } = useTranslation();

	return (
		<Section
			title={
				<a
					href="https://gp2040-ce.info/add-ons/on-board-led"
					target="_blank"
					rel="noreferrer"
					className="text-reset text-decoration-none"
				>
					{t('AddonsConfig:on-board-led-configuration-label')}
				</a>
			}
		>
			<div
				id="BoardLedAddonEnabledOptions"
				hidden={!values.BoardLedAddonEnabled}
			>
				<FormSelect
					label={t('AddonsConfig:on-board-led-mode-label')}
					name="onBoardLedMode"
					className="form-select-sm"
					groupClassName="col-sm-4 mb-3"
					value={values.onBoardLedMode}
					error={errors.onBoardLedMode}
					isInvalid={Boolean(errors.onBoardLedMode)}
					onChange={handleChange}
				>
					{ON_BOARD_LED_MODES.map((o, i) => (
						<option key={`onBoardLedMode-option-${i}`} value={o.value}>
							{t(`AddonsConfig:on-board-led-mode-option-${i}`)}
						</option>
					))}
				</FormSelect>
			</div>
			<FormCheck
				label={t('Common:switch-enabled')}
				type="switch"
				id="BoardLedAddonButton"
				reverse
				isInvalid={false}
				checked={Boolean(values.BoardLedAddonEnabled)}
				onChange={(e) => {
					handleCheckbox('BoardLedAddonEnabled');
					handleChange(e);
				}}
			/>
		</Section>
	);
};

export default OnBoardLed;
