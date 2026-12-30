import { createContext, useEffect, useState } from 'react';

import WebApi, {
	basePeripheralMapping,
	baseBoardDefinitions,
} from '../Services/WebApi';
import { PERIPHERAL_DEVICES } from '../Data/Peripherals';
import { setPinCheck } from '../Services/FormSchema';

export const AppContext = createContext(/** @type {any} */ (null));

let checkPeripherals = basePeripheralMapping;
let checkExpansionPins = null;

const parseBoolean = (bool) => String(bool).toLowerCase() === 'true';

export const AppContextProvider = ({ children, ...props }) => {
	const localValue = localStorage.getItem('buttonLabelType') || 'gp2040';
	const localValue2 =
		parseBoolean(localStorage.getItem('swapTpShareLabels')) || false;
	const [buttonLabels, _setButtonLabels] = useState({
		swapTpShareLabels: localValue2,
		buttonLabelType: localValue,
	});
	const setButtonLabels = ({
		buttonLabelType: newType,
		swapTpShareLabels: newSwap,
	}) => {
		newType && localStorage.setItem('buttonLabelType', newType);
		newSwap !== undefined &&
			localStorage.setItem('swapTpShareLabels', parseBoolean(newSwap));
		_setButtonLabels(({ buttonLabelType, swapTpShareLabels }) => ({
			buttonLabelType: newType || buttonLabelType,
			swapTpShareLabels: parseBoolean(
				newSwap !== undefined ? newSwap : swapTpShareLabels,
			),
		}));
	};

	const updateButtonLabels = (e) => {
		const { key, newValue } = e;
		if (key === 'swapTpShareLabels') {
			_setButtonLabels(({ buttonLabelType }) => ({
				buttonLabelType,
				swapTpShareLabels: parseBoolean(newValue),
			}));
		}
		if (key === 'buttonLabelType') {
			_setButtonLabels(({ swapTpShareLabels }) => ({
				buttonLabelType: newValue,
				swapTpShareLabels: parseBoolean(swapTpShareLabels),
			}));
		}
	};

	useEffect(() => {
		_setButtonLabels({
			buttonLabelType: buttonLabels.buttonLabelType,
			swapTpShareLabels: parseBoolean(buttonLabels.swapTpShareLabels),
		});
		window.addEventListener('storage', updateButtonLabels);
		return () => {
			window.removeEventListener('storage', updateButtonLabels);
		};
	}, []);

	const [usedPins, setUsedPins] = useState([]);
	const [availablePeripherals, setAvailablePeripherals] = useState(
		basePeripheralMapping,
	);
	const [expansionPins, setExpansionPins] = useState({});
	const [boardDefinition, setBoardDefinition] = useState(
		baseBoardDefinitions.pico,
	);

	const [HETriggerCalibrations, setHETriggerCalibrations] = useState({});

	const updateBoardDefinition = async () => {
		const data = await WebApi.getBoardDefinition();
		setBoardDefinition(data);
		return data;
	};

	const updateUsedPins = async () => {
		const data = await WebApi.getUsedPins(setLoading);
		setUsedPins(data.usedPins);
		return data;
	};

	const updateExpansionPins = async () => {
		const data = await WebApi.getExpansionPins(setLoading);
		setExpansionPins(data);
		return data;
	};

	const updateHETriggerCalibrations = async () => {
		const data = await WebApi.getHETriggerCalibrations(setLoading);
		setHETriggerCalibrations(data);
		return data;
	};

	const updatePeripherals = async () => {
		const peripherals = await WebApi.getPeripheralOptions(setLoading);
		setAvailablePeripherals(peripherals);
	};

	useEffect(() => {
		updateUsedPins();
		updateExpansionPins();
		updateHETriggerCalibrations();
		updatePeripherals();
		updateBoardDefinition();
	}, []);

	useEffect(() => {
		setPinCheck((value) => {
			const hasValue = value > -1;
			const isValid =
				value === undefined ||
				value === -1 ||
				(hasValue &&
					value <= boardDefinition.maxPin &&
					(usedPins || []).indexOf(value) === -1);
			return isValid;
		});
	}, [boardDefinition.maxPin, usedPins]);

	useEffect(() => {}, [
		expansionPins,
		setExpansionPins,
		HETriggerCalibrations,
		setHETriggerCalibrations,
	]);

	const getAvailablePeripherals = (device) => {
		// gymnastics to make sure the device is defined before trusting config value
		let peripherals = Object.keys(availablePeripherals.peripheral)
			.filter(
				(p) =>
					PERIPHERAL_DEVICES.find((d) => d.label == device)
						.blocks.map(({ label }) => label)
						.indexOf(p) > -1,
			)
			.filter((label) => availablePeripherals.peripheral[label].enabled)
			.map((l) => ({
				label: l,
				value: PERIPHERAL_DEVICES.find((d) => d.label == device).blocks.find(
					({ label }) => label == l,
				).value,
			}));
		return peripherals.length > 0 ? peripherals : false;
	};

	const getSelectedPeripheral = (device, block) => {
		let peripheral =
			availablePeripherals.peripheral[
				Object.keys(availablePeripherals.peripheral)
					.filter(
						(p) =>
							PERIPHERAL_DEVICES.find((d) => d.label == device)
								.blocks.map(({ label }) => label)
								.indexOf(p) > -1,
					)
					.filter((label) => availablePeripherals.peripheral[label].enabled)
					.map((l) => ({
						label: l,
						value: PERIPHERAL_DEVICES.find(
							(d) => d.label == device,
						).blocks.find(({ label }) => label == l).value,
					}))
					.find((p) => p.value == block).label
			];
		return peripheral;
	};

	useEffect(() => {}, [availablePeripherals, setAvailablePeripherals]);

	const [savedColorScheme, _setSavedColorScheme] = useState(
		localStorage.getItem('savedColorScheme') || 'auto',
	);
	const setSavedColorScheme = (savedColorScheme) => {
		localStorage.setItem('savedColorScheme', savedColorScheme);
		_setSavedColorScheme(savedColorScheme);
	};

	const [savedLanguage, _setSavedLanguage] = useState(
		localStorage.getItem('i18next') || 'en-GB',
	);
	const setSavedLanguage = (savedLanguage) => {
		localStorage.setItem('i18next', savedLanguage);
		_setSavedLanguage(savedLanguage);
	};

	const [loading, setLoading] = useState(false);

	return (
		<AppContext.Provider
			{...props}
			value={{
				buttonLabels,
				usedPins,
				availablePeripherals,
				getAvailablePeripherals,
				expansionPins,
				HETriggerCalibrations,
				boardDefinition,
				getSelectedPeripheral,
				setButtonLabels,
				setUsedPins,
				setExpansionPins,
				setHETriggerCalibrations,
				updateHETriggerCalibrations,
				setAvailablePeripherals,
				updatePeripherals,
				updateUsedPins,
				updateExpansionPins,
				updateBoardDefinition,
				savedColorScheme,
				setSavedColorScheme,
				savedLanguage,
				setSavedLanguage,
				loading,
				setLoading,
			}}
		>
			{children}
		</AppContext.Provider>
	);
};
