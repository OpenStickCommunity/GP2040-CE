import { useTranslation } from 'react-i18next';
import { FormCheck, Row } from 'react-bootstrap';
import {
	type AddonFields,
	formNumber,
	rangeWhen,
} from '../Services/FormSchema';

import Section from '../Components/Section';

import FormSelect from '../Components/FormSelect';
import { AddonPropTypes } from '../Pages/AddonsConfigPage';

export const hostLightingScheme = {
	HostLightingAddonEnabled: formNumber('Host Lighting Add-On Enabled', {
		required: true,
	}),
	hostLightingXInputMode: rangeWhen(
		'HostLightingAddonEnabled',
		'Host Lighting XInput Mode',
		0,
		2,
	),
	hostLightingAllowKeyboardMappingChanges: rangeWhen(
		'HostLightingAddonEnabled',
		'Host Lighting Allow Keyboard Mapping Changes',
		0,
		1,
	),
} satisfies AddonFields;

export const hostLightingState = {
	HostLightingAddonEnabled: 0,
	hostLightingXInputMode: 2,
	hostLightingAllowKeyboardMappingChanges: 0,
};

const XINPUT_MODES = [
	{ labelKey: 'host-lighting-xinput-mode-off', value: 0 },
	{ labelKey: 'host-lighting-xinput-mode-on', value: 1 },
	{ labelKey: 'host-lighting-xinput-mode-auto', value: 2 },
];

const HostLighting = ({
	values,
	errors,
	handleChange,
	handleCheckbox,
}: AddonPropTypes) => {
	const { t } = useTranslation();
	return (
		<Section title={t('AddonsConfig:host-lighting-header-text')}>
			<div
				id="HostLightingAddonOptions"
				hidden={!values.HostLightingAddonEnabled}
			>
				<div className="alert alert-info" role="alert">
					{t('AddonsConfig:host-lighting-sub-header-text')}
				</div>
				<Row className="mb-3">
					<FormSelect
						label={t('AddonsConfig:host-lighting-xinput-mode-label')}
						name="hostLightingXInputMode"
						className="form-select-sm"
						groupClassName="col-sm-4 mb-3"
						value={values.hostLightingXInputMode}
						error={errors.hostLightingXInputMode}
						isInvalid={Boolean(errors.hostLightingXInputMode)}
						onChange={handleChange}
					>
						{XINPUT_MODES.map((mode, i) => (
							<option
								key={`hostLightingXInputMode-option-${i}`}
								value={mode.value}
							>
								{t(`AddonsConfig:${mode.labelKey}`)}
							</option>
						))}
					</FormSelect>
					<div className="small text-muted">
						{t('AddonsConfig:host-lighting-xinput-mode-help')}
					</div>
				</Row>
				<Row className="mb-3">
					<FormCheck
						label={
							<>
								{t(
									'AddonsConfig:host-lighting-allow-keyboard-mapping-changes-label',
								)}
								<div className="small text-muted">
									{t(
										'AddonsConfig:host-lighting-allow-keyboard-mapping-changes-help',
									)}
								</div>
							</>
						}
						className="col-sm-6 ms-3"
						type="switch"
						id="HostLightingAllowKeyboardMappingChanges"
						isInvalid={false}
						checked={Boolean(values.hostLightingAllowKeyboardMappingChanges)}
						onChange={(e) => {
							handleCheckbox('hostLightingAllowKeyboardMappingChanges');
							handleChange(e);
						}}
					/>
				</Row>
			</div>
			<FormCheck
				label={t('Common:switch-enabled')}
				type="switch"
				id="HostLightingAddonButton"
				reverse
				isInvalid={false}
				checked={Boolean(values.HostLightingAddonEnabled)}
				onChange={(e) => {
					handleCheckbox('HostLightingAddonEnabled');
					handleChange(e);
				}}
			/>
		</Section>
	);
};

export default HostLighting;
