import { useContext, useEffect, useState } from 'react';
import { Form } from 'react-bootstrap';
import {
	Formik,
	FormikErrors,
	FormikHandlers,
	FormikHelpers,
	useFormikContext,
} from 'formik';
import * as yup from 'yup';
import { useTranslation } from 'react-i18next';

import get from 'lodash/get';
import set from 'lodash/set';

import { AppContext } from '../Contexts/AppContext';
import FormikHeaderSave from '../Components/FormikHeaderSave';
import { isSameSetting } from '../Hooks/useHeaderSave';
import useAddonSaveStore from '../Store/useAddonSaveStore';
import useSaveStore from '../Store/useSaveStore';

import { hexToInt } from '../Services/Utilities';

import WebApi from '../Services/WebApi';
import Analog, { analogScheme, analogState } from '../Addons/Analog';
import Analog1256, {
	analog1256Scheme,
	analog1256State,
} from '../Addons/Analog1256';
import Bootsel, { bootselScheme, bootselState } from '../Addons/Bootsel';
import Buzzer, { buzzerScheme, buzzerState } from '../Addons/Buzzer';
import DualDirection, {
	dualDirectionScheme,
	dualDirectionState,
} from '../Addons/DualDirection';
import I2CAnalog1115, {
	i2cAnalogScheme as i2cAnalog1115Scheme,
	i2cAnalogState as i2cAnalog1115State,
} from '../Addons/I2CAnalog1115';
import I2CAnalog1219, {
	i2cAnalogScheme as i2cAnalog1219Scheme,
	i2cAnalogState as i2cAnalog1219State,
} from '../Addons/I2CAnalog1219';
import OnBoardLed, {
	onBoardLedScheme,
	onBoardLedState,
} from '../Addons/OnBoardLed';
import Reverse, { reverseScheme, reverseState } from '../Addons/Reverse';
import ProfileSlider, {
	profileSliderScheme,
	profileSliderState,
} from '../Addons/ProfileSlider';
import Tilt, { tiltScheme, tiltState } from '../Addons/Tilt';
import Turbo, { turboScheme, turboState } from '../Addons/Turbo';
import Wii, { wiiScheme, wiiState } from '../Addons/Wii';
import SNES, { snesState } from '../Addons/SNES';
import FocusMode, {
	focusModeScheme,
	focusModeState,
} from '../Addons/FocusMode';
import HostLighting, {
	hostLightingScheme,
	hostLightingState,
} from '../Addons/HostLighting';
import LightingReport, {
	lightingReportScheme,
	lightingReportState,
} from '../Addons/LightingReport';
import Keyboard, { keyboardScheme, keyboardState } from '../Addons/Keyboard';
import GamepadUSBHost, {
	gamepadUSBHostScheme,
	gamepadUSBHostState,
} from '../Addons/GamepadUSBHost';
import Rotary, { rotaryScheme, rotaryState } from '../Addons/Rotary';
import PCF8575, { pcf8575Scheme, pcf8575State } from '../Addons/PCF8575';
import DRV8833Rumble, {
	drv8833RumbleScheme,
	drv8833RumbleState,
} from '../Addons/DRV8833';
import ReactiveLED, {
	reactiveLEDScheme,
	reactiveLEDState,
} from '../Addons/ReactiveLED';
import TG16, { tg16State } from '../Addons/TG16';
import HETrigger, {
	HETriggerScheme,
	HETriggerState,
} from '../Addons/HETrigger';
import AbsoluteAnalog, {
	absoluteAnalogScheme,
	absoluteAnalogState,
} from '../Addons/AbsoluteAnalog';

export type AddonPropTypes = {
	values: typeof DEFAULT_VALUES;
	errors: FormikErrors<typeof DEFAULT_VALUES>;
	handleChange: FormikHandlers['handleChange'];
	handleCheckbox: (name: keyof typeof DEFAULT_VALUES) => void;
	setFieldValue: FormikHelpers<typeof DEFAULT_VALUES>['setFieldValue'];
};

const schema = yup.object().shape({
	...analogScheme,
	...analog1256Scheme,
	...bootselScheme,
	...onBoardLedScheme,
	...turboScheme,
	...reverseScheme,
	...i2cAnalog1115Scheme,
	...i2cAnalog1219Scheme,
	...dualDirectionScheme,
	...tiltScheme,
	...buzzerScheme,
	...profileSliderScheme,
	...wiiScheme,
	...focusModeScheme,
	...hostLightingScheme,
	...lightingReportScheme,
	...keyboardScheme,
	...rotaryScheme,
	...pcf8575Scheme,
	...drv8833RumbleScheme,
	...reactiveLEDScheme,
	...gamepadUSBHostScheme,
	...HETriggerScheme,
	...absoluteAnalogScheme,
});

export const DEFAULT_VALUES = {
	...analogState,
	...analog1256State,
	...bootselState,
	...onBoardLedState,
	...turboState,
	...reverseState,
	...i2cAnalog1115State,
	...i2cAnalog1219State,
	...dualDirectionState,
	...tiltState,
	...buzzerState,
	...profileSliderState,
	...wiiState,
	...snesState,
	...tg16State,
	...focusModeState,
	...hostLightingState,
	...lightingReportState,
	...keyboardState,
	...rotaryState,
	...pcf8575State,
	...drv8833RumbleState,
	...reactiveLEDState,
	...gamepadUSBHostState,
	...HETriggerState,
	...absoluteAnalogState,
} as const;

const ADDONS = [
	Bootsel,
	OnBoardLed,
	Analog,
	Turbo,
	Reverse,
	I2CAnalog1115,
	I2CAnalog1219,
	Analog1256,
	DualDirection,
	Tilt,
	Buzzer,
	ProfileSlider,
	Wii,
	SNES,
	TG16,
	FocusMode,
	HostLighting,
	LightingReport,
	Keyboard,
	GamepadUSBHost,
	Rotary,
	PCF8575,
	DRV8833Rumble,
	ReactiveLED,
	HETrigger,
	AbsoluteAnalog,
];

// Add-ons with their own request, saved in page order. Any others go last.
const ADDON_SAVE_ORDER = [
	'wiiControls',
	'expansionPins',
	'reactiveLEDs',
	'heTriggers',
];

const addonSaveOrder = (key: string) => {
	const index = ADDON_SAVE_ORDER.indexOf(key);
	return index < 0 ? ADDON_SAVE_ORDER.length : index;
};

const FormContext = ({ setStoredData }) => {
	const { values, setValues, resetForm } = useFormikContext();
	const { setLoading } = useContext(AppContext);

	useEffect(() => {
		async function fetchData() {
			const data = await WebApi.getAddonsOptions(setLoading);

			resetForm({ values: data });
			setStoredData(JSON.parse(JSON.stringify(data))); // Do a deep copy to keep the original
		}
		fetchData();
	}, [resetForm]);

	useEffect(() => {
		sanitizeData(values);
	}, [values, setValues]);

	return null;
};

const sanitizeData = (values) => {
	for (const prop in Object.keys(values).filter(
		(key) =>
			!!!key.includes('keyboardHostMap') && key !== 'heTriggerSwitchTravel',
	)) {
		if (!!values[prop]) values[prop] = parseInt(values[prop]);
	}
};

function flattenObject(object) {
	var toReturn = {};

	for (var i in object) {
		if (!object.hasOwnProperty(i)) continue;

		if (typeof object[i] == 'object' && object[i] !== null) {
			var flatObject = flattenObject(object[i]);
			for (var x in flatObject) {
				if (!flatObject.hasOwnProperty(x)) continue;

				toReturn[i + '.' + x] = flatObject[x];
			}
		} else {
			toReturn[i] = object[i];
		}
	}
	return toReturn;
}

export default function AddonsConfigPage() {
	const { updateUsedPins, updatePeripherals } = useContext(AppContext);
	const [storedData, setStoredData] = useState({});
	const reportSave = useSaveStore((state) => state.reportSave);
	const addonsDirty = useAddonSaveStore((state) =>
		Object.values(state.addonSaves).some(({ dirty }) => dirty),
	);

	const { t } = useTranslation();

	useEffect(() => {
		updatePeripherals();
	}, []);

	const onSuccess = async (values: typeof DEFAULT_VALUES) => {
		const flattened = flattenObject(storedData);
		const valuesSchema = schema.cast(values); // Strip invalid values

		// Compare what's changed and set it to resultObject
		let resultObject = {};
		Object.entries(flattened)?.map((entry) => {
			const [key, oldVal] = entry;
			const newVal = get(valuesSchema, key);
			// Skip values the schema strips, as they can't be sent
			if (newVal !== undefined && !isSameSetting(newVal, oldVal)) {
				set(resultObject, key, newVal);
			}
		});
		sanitizeData(resultObject);
		if (
			Object.keys(resultObject).length > 0 &&
			!(await WebApi.setAddonsOptions(resultObject))
		) {
			reportSave('failed');
			return;
		}
		setStoredData(JSON.parse(JSON.stringify(values))); // Update to reflect saved data
		const { addonSaves } = useAddonSaveStore.getState();
		const orderedSaves = Object.entries(addonSaves)
			.sort(([a], [b]) => addonSaveOrder(a) - addonSaveOrder(b))
			.map(([, addonSave]) => addonSave);
		const failedParts: string[] = [];
		for (const { label, dirty, save } of orderedSaves) {
			if (!dirty) continue;
			let saved = false;
			try {
				saved = await save();
			} catch (error) {
				console.error(error);
			}
			if (!saved) {
				failedParts.push(label);
				break;
			}
		}
		reportSave(failedParts.length > 0 ? 'failed' : 'saved', failedParts);
		// Loading the pins hides the settings the Wii save reads, so do this last
		updateUsedPins();
	};

	return (
		<Formik
			enableReinitialize={true}
			validationSchema={schema}
			onSubmit={onSuccess}
			initialValues={DEFAULT_VALUES}
		>
			{({ handleSubmit, handleChange, values, errors, setFieldValue }) => (
				<Form noValidate onSubmit={handleSubmit}>
					<h1>{t('AddonsConfig:header-text')}</h1>
					<p>{t('AddonsConfig:sub-header-text')}</p>
					{ADDONS.map((Addon, index) => (
						<Addon
							key={`addon-${index}`}
							values={values}
							errors={errors}
							handleChange={handleChange}
							handleCheckbox={(name: keyof typeof DEFAULT_VALUES) => {
								setFieldValue(name, values[name] === 1 ? 0 : 1);
							}}
							setFieldValue={setFieldValue}
						/>
					))}
					<FormContext setStoredData={setStoredData} />
					<FormikHeaderSave schema={schema} dirty={addonsDirty} />
				</Form>
			)}
		</Formik>
	);
}
