import { create } from 'zustand';
import omit from 'lodash/omit';
import WebApi from '../Services/WebApi';
import { PinActionValues } from '../Data/Pins';

// Max number of profiles that can be created, including the base profile
export const MAX_PROFILES = 6;

type CustomMasks = {
	customButtonMask: number;
	customDpadMask: number;
};

export type MaskPayload = {
	action: PinActionValues;
} & CustomMasks;

export type PinsType = {
	pin00: MaskPayload;
	pin01: MaskPayload;
	pin02: MaskPayload;
	pin03: MaskPayload;
	pin04: MaskPayload;
	pin05: MaskPayload;
	pin06: MaskPayload;
	pin07: MaskPayload;
	pin08: MaskPayload;
	pin09: MaskPayload;
	pin10: MaskPayload;
	pin11: MaskPayload;
	pin12: MaskPayload;
	pin13: MaskPayload;
	pin14: MaskPayload;
	pin15: MaskPayload;
	pin16: MaskPayload;
	pin17: MaskPayload;
	pin18: MaskPayload;
	pin19: MaskPayload;
	pin20: MaskPayload;
	pin21: MaskPayload;
	pin22: MaskPayload;
	pin23: MaskPayload;
	pin24: MaskPayload;
	pin25: MaskPayload;
	pin26: MaskPayload;
	pin27: MaskPayload;
	pin28: MaskPayload;
	pin29: MaskPayload;
	profileLabel: string;
	enabled: boolean;
	pinInversionEnabled: boolean;
	invertedPins: number[];
	socdModeOverride: boolean;
	socdMode: number;
};

export const getProfilePins = (profile: PinsType) =>
	omit(profile, [
		'profileLabel',
		'enabled',
		'pinInversionEnabled',
		'invertedPins',
		'socdModeOverride',
		'socdMode',
	]);

type State = {
	profiles: PinsType[];
	// Last loaded or saved profiles, for spotting unsaved edits
	savedProfiles: PinsType[];
	loadingProfiles: boolean;
};

export type SetProfilePinType = (
	profileIndex: number,
	pin: string,
	{ action, customButtonMask, customDpadMask }: MaskPayload,
) => void;

type Actions = {
	addProfile: () => void;
	copyBaseProfile: (profileIndex: number) => void;
	fetchProfiles: () => void;
	saveProfiles: () => Promise<object>;
	setProfileLabel: (profileIndex: number, profileLabel: string) => void;
	setProfilePin: SetProfilePinType;
	setPinInversionEnabled: (profileIndex: number, enabled: boolean) => void;
	setProfileSOCDMode: (profileIndex: number, socdMode: number) => void;
	togglePinInverted: (profileIndex: number, pin: number) => void;
	toggleProfileEnabled: (profileIndex: number) => void;
};

const INITIAL_STATE: State = {
	profiles: [
		// Profiles will be populated dynamically
	],
	savedProfiles: [],
	loadingProfiles: false,
};

const useProfilesStore = create<State & Actions>()((set, get) => ({
	...INITIAL_STATE,
	addProfile: () => {
		if (get().profiles.length < MAX_PROFILES) {
			set((state) => ({
				profiles: [
					...state.profiles,
					{
						...state.profiles[0],
						profileLabel: '',
						enabled: true,
					},
				],
			}));
		}
	},
	fetchProfiles: async () => {
		set({ loadingProfiles: true });

		// TODO, unify baseProfile with other profiles when done in web api
		const baseProfile = await WebApi.getPinMappings();
		const profiles = await WebApi.getProfileOptions();

		set((state) => ({
			...state,
			profiles: [baseProfile, ...profiles],
			savedProfiles: [baseProfile, ...profiles],
			loadingProfiles: false,
		}));
	},
	copyBaseProfile: (profileIndex) =>
		set((state) => ({
			...state,
			profiles: state.profiles.map((profile, index) =>
				index === profileIndex
					? {
							...profile,
							...state.profiles[0],
							profileLabel: profile.profileLabel,
						}
					: profile,
			),
		})),
	setProfilePin: (
		profileIndex,
		pin,
		{ action, customButtonMask = 0, customDpadMask = 0 },
	) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				[pin]: {
					action,
					customButtonMask,
					customDpadMask,
				},
			};
			return { profiles };
		}),
	setProfileLabel: (profileIndex, profileLabel) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = { ...profiles[profileIndex], profileLabel };
			return { profiles };
		}),
	saveProfiles: async () => {
		const savedProfiles = get().profiles;
		const [baseProfile, ...profiles] = savedProfiles;
		await WebApi.setPinMappings(baseProfile);
		const response = await WebApi.setProfileOptions(profiles);
		set({ savedProfiles });
		return response;
	},
	setPinInversionEnabled: (profileIndex, pinInversionEnabled) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				pinInversionEnabled,
			};
			return { profiles };
		}),
	setProfileSOCDMode: (profileIndex, socdMode) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				socdModeOverride: socdMode >= 0,
				socdMode: socdMode >= 0 ? socdMode : profiles[profileIndex].socdMode,
			};
			return { profiles };
		}),
	togglePinInverted: (profileIndex, pin) =>
		set((state) => {
			const profiles = [...state.profiles];
			const invertedPins = profiles[profileIndex].invertedPins ?? [];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				invertedPins: invertedPins.includes(pin)
					? invertedPins.filter((invertedPin) => invertedPin !== pin)
					: [...invertedPins, pin],
			};
			return { profiles };
		}),
	toggleProfileEnabled: (profileIndex) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				enabled: !profiles[profileIndex].enabled,
			};
			return { ...state, profiles };
		}),
}));

export default useProfilesStore;
