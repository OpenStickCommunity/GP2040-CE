import { useContext } from 'react';
import { FormCheck, FormLabel } from 'react-bootstrap';
import { type AddonFields, formNumber } from '../Services/FormSchema';

import Section from '../Components/Section';

import { AppContext } from '../Contexts/AppContext';
import { AddonPropTypes } from '../Pages/AddonsConfigPage';

export const gamepadUSBHostScheme = {
	GamepadUSBHostAddonEnabled: formNumber('Gamepad USB Host Add-On Enabled', {
		required: true,
	}),
} satisfies AddonFields;

export const gamepadUSBHostState = {
	GamepadUSBHostAddonEnabled: 0,
};

const GamepadUSBHost = ({
	values,
	handleChange,
	handleCheckbox,
}: AddonPropTypes) => {
	const { getAvailablePeripherals } = useContext(AppContext);
	return (
		<Section
			title={
				<a
					href="https://gp2040-ce.info/add-ons/gamepad-usb-host"
					target="_blank"
					rel="noreferrer"
					className="text-reset text-decoration-none"
				>
					{'Gamepad USB Host Addon'}
				</a>
			}
		>
			<div
				id="GamepadUSBHostOptions"
				hidden={!values.GamepadUSBHostAddonEnabled}
			>
				<div className="alert alert-info" role="alert">
					Currently incompatible with Keyboard/Mouse Host addon.
				</div>
			</div>
			{getAvailablePeripherals('usb') ? (
				<FormCheck
					label="Enabled"
					type="switch"
					id="GamepadUSBHostAddonButton"
					reverse
					isInvalid={false}
					checked={Boolean(values.GamepadUSBHostAddonEnabled)}
					onChange={(e) => {
						handleCheckbox('GamepadUSBHostAddonEnabled');
						handleChange(e);
					}}
				/>
			) : (
				<FormLabel>USB host not enabled!</FormLabel>
			)}
		</Section>
	);
};

export default GamepadUSBHost;
