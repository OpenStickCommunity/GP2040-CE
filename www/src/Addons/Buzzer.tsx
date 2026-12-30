import { useTranslation } from 'react-i18next';
import { FormCheck, Row } from 'react-bootstrap';
import * as z from 'zod/mini';
import {
	type AddonFields,
	formNumber,
	pinWhen,
	rangeWhen,
} from '../Services/FormSchema';

import Section from '../Components/Section';

import FormControl from '../Components/FormControl';
import { AddonPropTypes } from '../Pages/AddonsConfigPage';

import useBoardDefinition from '../Store/useBoardDefinitionStore';

export const buzzerScheme = {
	BuzzerSpeakerAddonEnabled: formNumber('Buzzer Speaker Add-On Enabled', {
		required: true,
	}),
	buzzerPin: pinWhen('BuzzerSpeakerAddonEnabled', 'Buzzer Pin'),
	buzzerEnablePin: pinWhen('BuzzerSpeakerAddonEnabled', 'Buzzer Enable Pin'),
	buzzerVolume: rangeWhen('BuzzerSpeakerAddonEnabled', 'Buzzer Volume', 0, 100),
	songPattern: z.optional(z.string()),
} satisfies AddonFields;

export const buzzerState = {
	BuzzerSpeakerAddonEnabled: 0,
	buzzerPin: -1,
	buzzerEnablePin: -1,
	buzzerVolume: 100,
	songPattern: '',
};

const Buzzer = ({
	values,
	errors,
	handleChange,
	handleCheckbox,
}: AddonPropTypes) => {
	const { t } = useTranslation();
	const { boardDefinition } = useBoardDefinition();
	return (
		<Section
			title={
				<a
					href="https://gp2040-ce.info/add-ons/buzzer-speaker"
					target="_blank"
					rel="noreferrer"
					className="text-reset text-decoration-none"
				>
					{t('AddonsConfig:buzzer-speaker-header-text')}
				</a>
			}
		>
			<div
				id="BuzzerSpeakerAddonOptions"
				hidden={!values.BuzzerSpeakerAddonEnabled}
			>
				<Row className="mb-3">
					<FormControl
						type="number"
						label={t('AddonsConfig:buzzer-speaker-pin-label')}
						name="buzzerPin"
						className="form-control-sm"
						groupClassName="col-sm-3 mb-3"
						value={values.buzzerPin}
						error={errors.buzzerPin}
						isInvalid={Boolean(errors.buzzerPin)}
						onChange={handleChange}
						min={-1}
						max={boardDefinition.maxPin}
					/>
					<FormControl
						type="number"
						label={t('AddonsConfig:buzzer-speaker-enable-pin-label')}
						name="buzzerEnablePin"
						className="form-control-sm"
						groupClassName="col-sm-3 mb-3"
						value={values.buzzerEnablePin}
						error={errors.buzzerEnablePin}
						isInvalid={Boolean(errors.buzzerEnablePin)}
						onChange={handleChange}
						min={-1}
						max={boardDefinition.maxPin}
					/>
					<FormControl
						type="number"
						label={t('AddonsConfig:buzzer-speaker-volume-label')}
						name="buzzerVolume"
						className="form-control-sm"
						groupClassName="col-sm-3 mb-3"
						value={values.buzzerVolume}
						error={errors.buzzerVolume}
						isInvalid={Boolean(errors.buzzerVolume)}
						onChange={handleChange}
						min={0}
						max={100}
					/>
				</Row>
				<Row className="mb-3">
					<FormControl
						type="text"
						label={t('AddonsConfig:buzzer-song-pattern-label')}
						name="songPattern"
						className="form-control-sm"
						groupClassName="col-sm-6 mb-3"
						value={values.songPattern}
						error={errors.songPattern}
						isInvalid={Boolean(errors.songPattern)}
						onChange={handleChange}
						maxLength={254}
					/>
				</Row>
			</div>
			<FormCheck
				label={t('Common:switch-enabled')}
				type="switch"
				id="BuzzerSpeakerAddonButton"
				reverse
				isInvalid={false}
				checked={Boolean(values.BuzzerSpeakerAddonEnabled)}
				onChange={(e) => {
					handleCheckbox('BuzzerSpeakerAddonEnabled');
					handleChange(e);
				}}
			/>
		</Section>
	);
};

export default Buzzer;
