import { memo, useCallback, useContext, useEffect, useState } from 'react';
import { NavLink } from 'react-router-dom';
import { useShallow } from 'zustand/react/shallow';
import {
	Button,
	Col,
	Form,
	FormCheck,
	Nav,
	OverlayTrigger,
	Row,
	Tab,
	Tooltip,
} from 'react-bootstrap';
import { Trans, useTranslation } from 'react-i18next';
import invert from 'lodash/invert';
import omit from 'lodash/omit';

import { AppContext } from '../Contexts/AppContext';
import useProfilesStore, {
	getProfilePins,
	MaskPayload,
	MAX_PROFILES,
} from '../Store/useProfilesStore';
import useSaveStore from '../Store/useSaveStore';

import Section from '../Components/Section';
import CustomSelect from '../Components/CustomSelect';
import CaptureButton from '../Components/CaptureButton';

import { BUTTON_MASKS, DPAD_MASKS, getButtonLabels } from '../Data/Buttons';
import { BUTTON_ACTIONS, PinActionKeys, PinActionValues } from '../Data/Pins';
import './PinMapping.scss';
import { MultiValue, SingleValue } from 'react-select';
import InfoCircle from '../Icons/InfoCircle';
import WebApi from '../Services/WebApi';
import {
	ADVANCED_SOCD_SLOTS,
	getAdvancedSOCDLabel,
	getEnabledAdvancedSOCDSlots,
} from '../Components/AdvancedSOCD';
import useLedsPreview from '../Hooks/useLedsPreview';
import { useRememberedTab } from '../Hooks/useRememberedTab';
import { isSameSetting, useHeaderSave } from '../Hooks/useHeaderSave';

type OptionType = {
	label: string;
	value: PinActionValues;
	type: string;
	customButtonMask: number;
	customDpadMask: number;
};

const disabledOptions = [
	BUTTON_ACTIONS.RESERVED,
	BUTTON_ACTIONS.ASSIGNED_TO_ADDON,
] as PinActionValues[];

const getMask = (maskArr: { label: string; value: number }[], key: string) =>
	maskArr.find(
		({ label }) => label?.toUpperCase() === key.split('BUTTON_PRESS_')?.pop(),
	);

const isNonSelectable = (action: PinActionValues) =>
	[
		BUTTON_ACTIONS.NONE,
		BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO,
		...disabledOptions,
	].includes(action);

const isDisabled = (action: PinActionValues) =>
	disabledOptions.includes(action);

const options = Object.entries(BUTTON_ACTIONS)
	.filter(([, value]) => !isNonSelectable(value))
	.map(([key, value]) => {
		const buttonMask = getMask(BUTTON_MASKS, key);
		const dpadMask = getMask(DPAD_MASKS, key);

		return {
			label: key,
			value,
			type: buttonMask
				? 'customButtonMask'
				: dpadMask
					? 'customDpadMask'
					: 'action',
			customButtonMask: buttonMask?.value || 0,
			customDpadMask: dpadMask?.value || 0,
		};
	});

const groupedOptions = [
	{
		label: 'Buttons',
		options: options.filter(({ type }) => type !== 'action'),
	},
	{
		label: 'Actions',
		options: options.filter(({ type }) => type === 'action'),
	},
];

const getMultiValue = (pinData: MaskPayload) => {
	if (pinData.action === BUTTON_ACTIONS.NONE) return;
	if (isDisabled(pinData.action)) {
		const actionKey = invert(BUTTON_ACTIONS)[pinData.action];
		return [
			{
				label: actionKey,
				value: pinData.action,
				type: 'action',
				customButtonMask: pinData.customButtonMask,
				customDpadMask: pinData.customDpadMask,
			},
		];
	}

	return pinData.action === BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO
		? options.filter(
				({ type, customButtonMask, customDpadMask }) =>
					(pinData.customButtonMask & customButtonMask &&
						type === 'customButtonMask') ||
					(pinData.customDpadMask & customDpadMask &&
						type === 'customDpadMask'),
			)
		: options.filter((option) => option.value === pinData.action);
};

const ProfileLabel = memo(function ProfileLabel({
	profileIndex,
}: {
	profileIndex: number;
}) {
	const { t } = useTranslation('');
	const setProfileLabel = useProfilesStore((state) => state.setProfileLabel);
	const profileLabel = useProfilesStore(
		(state) => state.profiles[profileIndex].profileLabel,
	);

	const onLabelChange = useCallback(
		(event: React.ChangeEvent<HTMLInputElement>) =>
			setProfileLabel(
				profileIndex,
				event.target.value.replace(/[^\x20-\x7e]/g, ''),
			),
		[],
	);

	return (
		<div>
			<Form.Label>{t('PinMapping:profile-label-title')}</Form.Label>
			<Form.Control
				type="text"
				value={profileLabel}
				placeholder={t('PinMapping:profile-label-default', {
					profileNumber: profileIndex + 1,
				})}
				onChange={onLabelChange}
				maxLength={16}
				pattern="[\x20-\x7e]+"
			/>
			<Form.Text muted>{t('PinMapping:profile-label-description')}</Form.Text>
		</div>
	);
});

const SOCD_MODES = [
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.up-priority', value: 0 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.neutral', value: 1 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.last-win', value: 2 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.first-win', value: 3 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.off', value: 4 },
];

const ADVANCED_SOCD_PIN_ACTIONS = [
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_1,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_2,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_3,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_4,
] as PinActionValues[];

const getAdvancedSOCDPinSlot = (action: PinActionValues) =>
	ADVANCED_SOCD_SLOTS[ADVANCED_SOCD_PIN_ACTIONS.indexOf(action)];

const ProfileSOCDMode = memo(function ProfileSOCDMode({
	profileIndex,
	gamepadOptions,
}: {
	profileIndex: number;
	gamepadOptions: Record<string, any>;
}) {
	const { t } = useTranslation('');
	const setProfileSOCDMode = useProfilesStore(
		(state) => state.setProfileSOCDMode,
	);
	const socdModeOverride = useProfilesStore(
		(state) => state.profiles[profileIndex].socdModeOverride,
	);
	const socdMode = useProfilesStore(
		(state) => state.profiles[profileIndex].socdMode,
	);
	const advancedSlots = ADVANCED_SOCD_SLOTS.filter(
		(slot) =>
			getEnabledAdvancedSOCDSlots(gamepadOptions).includes(slot) ||
			(socdModeOverride && socdMode === slot.value),
	);

	return (
		<div className="mt-3">
			<Form.Label>{t('PinMapping:profile-socd-mode-label')}</Form.Label>
			<Form.Select
				value={socdModeOverride ? socdMode : -1}
				onChange={(e) =>
					setProfileSOCDMode(profileIndex, Number(e.target.value))
				}
			>
				<option value={-1}>{t('PinMapping:profile-socd-mode-global')}</option>
				{SOCD_MODES.map(({ labelKey, value }) => (
					<option key={value} value={value}>
						{t(labelKey)}
					</option>
				))}
				{advancedSlots.map((slot) => (
					<option key={slot.value} value={slot.value}>
						{getAdvancedSOCDLabel(gamepadOptions, slot)}
					</option>
				))}
			</Form.Select>
			<Form.Text muted>
				{t('PinMapping:profile-socd-mode-description')}
			</Form.Text>
		</div>
	);
});

const PinSelectList = memo(function PinSelectList({
	profileIndex,
	gamepadOptions,
}: {
	profileIndex: number;
	gamepadOptions: Record<string, any>;
}) {
	const setProfilePin = useProfilesStore((state) => state.setProfilePin);
	const { activateLedsOnId, turnOffLedTestModes } = useLedsPreview();
	const togglePinInverted = useProfilesStore(
		(state) => state.togglePinInverted,
	);
	const pins = useProfilesStore(
		useShallow((state) => getProfilePins(state.profiles[profileIndex])),
	);
	const pinInversionEnabled = useProfilesStore(
		(state) => state.profiles[profileIndex].pinInversionEnabled,
	);
	const invertedPins = useProfilesStore(
		(state) => state.profiles[profileIndex].invertedPins,
	);
	const { t } = useTranslation('');
	const { buttonLabels } = useContext(AppContext);
	const { buttonLabelType, swapTpShareLabels } = buttonLabels;
	const CURRENT_BUTTONS = getButtonLabels(buttonLabelType, swapTpShareLabels);
	const buttonNames = omit(CURRENT_BUTTONS, ['label', 'value']);

	const onChange = useCallback(
		(pin: string) =>
			(selected: MultiValue<OptionType> | SingleValue<OptionType>) => {
				// Handle clearing
				if (!selected || (Array.isArray(selected) && !selected.length)) {
					setProfilePin(profileIndex, pin, {
						action: BUTTON_ACTIONS.NONE,
						customButtonMask: 0,
						customDpadMask: 0,
					});
				} else if (Array.isArray(selected) && selected.length > 1) {
					const lastSelected = selected[selected.length - 1];
					// Revert to single option if choosing action type
					if (lastSelected.type === 'action') {
						setProfilePin(profileIndex, pin, {
							action: lastSelected.value,
							customButtonMask: 0,
							customDpadMask: 0,
						});
					} else {
						setProfilePin(
							profileIndex,
							pin,
							selected.reduce(
								(masks, option) => ({
									...masks,
									customButtonMask:
										option.type === 'customButtonMask'
											? masks.customButtonMask ^ option.customButtonMask
											: masks.customButtonMask,
									customDpadMask:
										option.type === 'customDpadMask'
											? masks.customDpadMask ^ option.customDpadMask
											: masks.customDpadMask,
								}),
								{
									action: BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO,
									customButtonMask: 0,
									customDpadMask: 0,
								},
							),
						);
					}
				} else {
					setProfilePin(profileIndex, pin, {
						action: selected[0].value,
						customButtonMask: 0,
						customDpadMask: 0,
					});
				}
			},
		[],
	);

	const enabledAdvancedSlots = getEnabledAdvancedSOCDSlots(gamepadOptions);
	const selectableOptions = groupedOptions.map((group) => ({
		...group,
		options: group.options.filter(
			({ value }) =>
				!getAdvancedSOCDPinSlot(value) ||
				enabledAdvancedSlots.includes(getAdvancedSOCDPinSlot(value)),
		),
	}));

	const getOptionLabel = useCallback(
		(option: OptionType) => {
			const advancedSlot = getAdvancedSOCDPinSlot(option.value);
			if (advancedSlot)
				return t('SettingsPage:advanced-socd-action-label', {
					name: getAdvancedSOCDLabel(gamepadOptions, advancedSlot),
				});
			const labelKey = option.label?.split('BUTTON_PRESS_')?.pop();
			// Need to fallback as some button actions are not part of button names
			return (
				(labelKey && buttonNames[labelKey]) ||
				t(`Proto:GpioAction.${option.label}`)
			);
		},
		[buttonNames, gamepadOptions],
	);

	return (
		<div
			className="pin-grid gap-3 mt-2"
			style={{ '--pin-count': Object.entries(pins).length > 32 ? 12 : 15 }}
		>
			{Object.entries(pins).map(([pin, pinData], index) => (
				<div key={`select-${index}`} className="d-flex align-items-center">
					<div
						className="d-flex flex-shrink-0 align-items-center gap-1"
						style={{ width: pinInversionEnabled ? '4.5rem' : '3.5rem' }}
					>
						{pinInversionEnabled && (
							<FormCheck
								className="mb-0"
								id={`invert-${profileIndex}-${pin}`}
								aria-label={t('PinMapping:pin-invert-label', { pin: index })}
								title={t('PinMapping:pin-invert-label', { pin: index })}
								checked={invertedPins?.includes(index) ?? false}
								disabled={isDisabled(pinData.action)}
								onChange={() => togglePinInverted(profileIndex, index)}
							/>
						)}
						<label>GP{index}</label>
					</div>
					<CustomSelect
						isClearable
						isMulti={!isDisabled(pinData.action)}
						options={selectableOptions}
						isDisabled={isDisabled(pinData.action)}
						getOptionLabel={getOptionLabel}
						onChange={onChange(pin)}
						value={getMultiValue(pinData)}
						onFocus={() => activateLedsOnId(index)}
						onBlur={turnOffLedTestModes}
					/>
				</div>
			))}
		</div>
	);
});

const PinSection = memo(function PinSection({
	profileIndex,
}: {
	profileIndex: number;
}) {
	const { t } = useTranslation('');
	const copyBaseProfile = useProfilesStore((state) => state.copyBaseProfile);
	const setProfilePin = useProfilesStore((state) => state.setProfilePin);
	const toggleProfileEnabled = useProfilesStore(
		(state) => state.toggleProfileEnabled,
	);
	const setPinInversionEnabled = useProfilesStore(
		(state) => state.setPinInversionEnabled,
	);
	const pinInversionEnabled = useProfilesStore(
		(state) => state.profiles[profileIndex].pinInversionEnabled,
	);
	const enabled = useProfilesStore(
		(state) => state.profiles[profileIndex].enabled,
	);
	const profileLabel =
		useProfilesStore((state) => state.profiles[profileIndex].profileLabel) ||
		t('PinMapping:profile-label-default', {
			profileNumber: profileIndex + 1,
		});

	const [activeProfile, setActiveProfile] = useState(0);
	const [gamepadOptions, setGamepadOptions] = useState({});

	const { buttonLabels, setLoading } = useContext(AppContext);
	const { buttonLabelType, swapTpShareLabels } = buttonLabels;
	const CURRENT_BUTTONS = getButtonLabels(buttonLabelType, swapTpShareLabels);
	const buttonNames = omit(CURRENT_BUTTONS, ['label', 'value']);

	useEffect(() => {
		async function getActiveProfile() {
			const options = await WebApi.getGamepadOptions(setLoading);
			setActiveProfile(options.profileNumber - 1);
			setGamepadOptions(options);
		}
		getActiveProfile();
	}, []);

	return (
		<>
			<div className="alert alert-warning">
				<Trans ns="PinMapping" i18nKey="alert-text">
					Mapping buttons to pins that aren&apos;t connected or available can
					leave the device in non-functional state. To clear the invalid
					configuration go to the{' '}
					<NavLink to="/reset-settings">Reset Settings</NavLink> page.
				</Trans>
				<br />
				<br />
				{t(`PinMapping:profile-pins-warning`)}
			</div>
			<Section
				title={t('PinMapping:profile-pin-mapping-title', {
					profileLabel,
				})}
			>
				{/* Saved from the header */}
				<Form onSubmit={(e) => e.preventDefault()}>
					<Row>
						<Col md={7}>
							<ProfileLabel profileIndex={profileIndex} />
							<ProfileSOCDMode
								profileIndex={profileIndex}
								gamepadOptions={gamepadOptions}
							/>
						</Col>
						<Col className="order-first order-md-last">
							{profileIndex > 0 && (
								<FormCheck
									disabled={profileIndex === activeProfile}
									size={3}
									label={
										<OverlayTrigger
											overlay={
												<Tooltip>
													{profileIndex === activeProfile
														? t('PinMapping:profile-enabled-active-tooltip')
														: t('PinMapping:profile-enabled-tooltip')}
												</Tooltip>
											}
										>
											<div className="d-flex gap-1">
												<label>{t('Common:switch-enabled')} </label>
												<InfoCircle />
											</div>
										</OverlayTrigger>
									}
									type="switch"
									reverse
									checked={enabled}
									onChange={() => {
										toggleProfileEnabled(profileIndex);
									}}
								/>
							)}
							<FormCheck
								type="switch"
								reverse
								id={`pin-inversion-${profileIndex}`}
								checked={pinInversionEnabled ?? false}
								onChange={(e) =>
									setPinInversionEnabled(profileIndex, e.target.checked)
								}
								label={
									<OverlayTrigger
										overlay={
											<Tooltip>{t('PinMapping:pin-inversion-tooltip')}</Tooltip>
										}
									>
										<div className="d-flex gap-1">
											<label>{t('PinMapping:pin-inversion-label')}</label>
											<InfoCircle />
										</div>
									</OverlayTrigger>
								}
							/>
						</Col>
					</Row>
					<hr />

					<PinSelectList
						profileIndex={profileIndex}
						gamepadOptions={gamepadOptions}
					/>
					<div className="d-flex gap-3 my-3">
						<CaptureButton
							labels={Object.values(buttonNames)}
							onChange={(label, pin) =>
								setProfilePin(
									profileIndex,
									// Convert getHeldPins format to setPinMappings format
									pin < 10 ? `pin0${pin}` : `pin${pin}`,
									{
										// Maps current mode buttons to actions
										action:
											BUTTON_ACTIONS[
												`BUTTON_PRESS_${invert(buttonNames)[
													label
												].toUpperCase()}` as PinActionKeys
											],
										customButtonMask: 0,
										customDpadMask: 0,
									},
								)
							}
						/>
						{profileIndex > 0 && (
							<Button onClick={() => copyBaseProfile(profileIndex)}>
								{t(`PinMapping:profile-copy-base`)}
							</Button>
						)}
					</div>
				</Form>
			</Section>
		</>
	);
});

export default function PinMapping() {
	const [activeTab, setActiveTab] = useRememberedTab(
		'pinMappingTabs',
		'profile-0',
	);
	const fetchProfiles = useProfilesStore((state) => state.fetchProfiles);
	const addProfile = useProfilesStore((state) => state.addProfile);
	const profiles = useProfilesStore((state) => state.profiles);
	const savedProfiles = useProfilesStore((state) => state.savedProfiles);
	const saveProfiles = useProfilesStore((state) => state.saveProfiles);
	const loadingProfiles = useProfilesStore((state) => state.loadingProfiles);
	const reportSave = useSaveStore((state) => state.reportSave);
	const { updateUsedPins } = useContext(AppContext);

	const [pressedPin, setPressedPin] = useState<number | null>(null);
	const { t } = useTranslation('');

	useHeaderSave(async () => {
		try {
			await saveProfiles();
			updateUsedPins();
			reportSave('saved');
		} catch (error) {
			reportSave('failed');
		}
	}, !isSameSetting(profiles, savedProfiles));

	useEffect(() => {
		fetchProfiles();
	}, []);

	return (
		<Tab.Container activeKey={activeTab} onSelect={setActiveTab}>
			<Row>
				<Col md={3}>
					{loadingProfiles && (
						<div className="d-flex justify-content-center">
							<span className="spinner-border"></span>
						</div>
					)}
					<Nav variant="pills" className="flex-column">
						{profiles.map(({ profileLabel, enabled }, index) => (
							<Nav.Item key={`profile-${index}`}>
								<Nav.Link eventKey={`profile-${index}`}>
									{profileLabel ||
										t('PinMapping:profile-label-default', {
											profileNumber: index + 1,
										})}

									{!enabled && index > 0 && (
										<span>{t('PinMapping:profile-disabled')}</span>
									)}
								</Nav.Link>
							</Nav.Item>
						))}
						{profiles.length !== MAX_PROFILES && (
							<Button
								type="button"
								className="mt-1"
								variant="outline"
								onClick={addProfile}
							>
								{t('PinMapping:profile-add-button')}
							</Button>
						)}
					</Nav>
					<hr />
					<p className="text-center">{t('PinMapping:sub-header-text')}</p>
					<div className="d-flex justify-content-center pb-3">
						<CaptureButton
							buttonLabel={t('PinMapping:pin-viewer')}
							labels={['']}
							onChange={(_, pin) => setPressedPin(pin)}
						/>
					</div>
					{pressedPin !== null && (
						<div className="alert alert-info mt-3">
							<strong>{t('PinMapping:pin-pressed', { pressedPin })}</strong>
						</div>
					)}
				</Col>
				<Col md={9}>
					<Tab.Content>
						{profiles.map((_, index) => (
							<Tab.Pane key={`profile-${index}`} eventKey={`profile-${index}`}>
								<PinSection profileIndex={index} />
							</Tab.Pane>
						))}
					</Tab.Content>
				</Col>
			</Row>
		</Tab.Container>
	);
}
