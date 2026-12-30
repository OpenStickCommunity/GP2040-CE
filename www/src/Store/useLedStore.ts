import { create } from 'zustand';
import WebApi from '../Services/WebApi';
import {
	ANIMATION_NON_PRESSED_EFFECTS,
	ANIMATION_PRESSED_EFFECTS,
} from '../Data/Animations';

export const MAX_CUSTOM_COLORS = 8;
// Must match MAX_NON_BUTTON_LIGHT_COLOR_INDEXES in animationstation.h
export const MAX_NON_BUTTON_LIGHT_COLOR_INDEXES = 32;
export const MAX_LIGHTS = 100;
export const MAX_ANIMATION_PROFILES = 4;

export type AnimationProfile = {
	bEnabled: 0 | 1;
	bUseCaseLightsInPressedAnimations: 0 | 1;
	baseCaseEffect: (typeof ANIMATION_NON_PRESSED_EFFECTS)[keyof typeof ANIMATION_NON_PRESSED_EFFECTS];
	baseNonPressedEffect: (typeof ANIMATION_NON_PRESSED_EFFECTS)[keyof typeof ANIMATION_NON_PRESSED_EFFECTS];
	basePressedEffect: (typeof ANIMATION_PRESSED_EFFECTS)[keyof typeof ANIMATION_PRESSED_EFFECTS];
	buttonPressFadeOutTimeInMs: number;
	buttonPressHoldTimeInMs: number;
	nonButtonStaticColors: number[];
	nonPressedSpecialColor: number;
	notPressedStaticColors: number[];
	pressedSpecialColor: number;
	pressedStaticColors: number[];
	extNotPressedStaticColors?: number[];
	extPressedStaticColors?: number[];
	caseSpecialColor: number;
	bNonPressedSpecialColorIsRainbow: 0 | 1;
	bPressedSpecialColorIsRainbow: 0 | 1;
	bCaseSpecialColorIsRainbow: 0 | 1;
	nonPressedContextParam: number;
	pressedContextParam: number;
	caseContextParam: number;
	baseCycleTime: number;
	basePressedCycleTime: number;
	baseCaseCycleTime: number;
};

export type Light = {
	GPIOPinOrNonButtonIndex: number;
	firstLedIndex: number;
	lightType: number;
	inputSource?: number;
	numLedsOnLight: number;
	xCoord: number;
	yCoord: number;
};

export type AnimationOptions = {
	brightness: number;
	baseProfileIndex: number;
	customColors: number[];
	profiles: AnimationProfile[];
	idletimeout: number;
};

export type LedOptions = {
	dataPin: number;
	ledFormat: number;
	turnOffWhenSuspended: boolean;
	brightnessMaximum: number;
	pledType: number;
	pledPin1: number;
	pledPin2: number;
	pledPin3: number;
	pledPin4: number;
};

type State = {
	ledOptions: LedOptions;
	AnimationOptions: AnimationOptions;
	Lights: Light[];
	selectedProfile: number;
	loading: boolean;
	initialized: boolean;
};

type Actions = {
	fetchLedOptions: () => void;
	clearLedOptions: () => void;
	setSelectedProfile: (selectedProfile: number) => void;
	saveAnimationOptions: (AnimationOptions: AnimationOptions) => Promise<object>;
	saveLightOptions: (Lights: Light[]) => Promise<object>;
	saveLedOptions: (ledOptions: LedOptions) => Promise<boolean>;
};

const INITIAL_STATE: State = {
	ledOptions: {
		dataPin: -1,
		ledFormat: 0,
		turnOffWhenSuspended: false,
		brightnessMaximum: 0,
		pledType: -1,
		pledPin1: -1,
		pledPin2: -1,
		pledPin3: -1,
		pledPin4: -1,
	},
	AnimationOptions: {
		brightness: 0,
		idletimeout: 0,
		baseProfileIndex: 0,
		customColors: [],
		profiles: [],
	},
	Lights: [],
	selectedProfile: 0,
	loading: false,
	initialized: false,
};

const useLedStore = create<State & Actions>()((set, get) => ({
	...INITIAL_STATE,
	fetchLedOptions: async () => {
		set({ loading: true });

		const { AnimationOptions } = await WebApi.getAnimationOptions();
		const { LightData } = await WebApi.getLightsDataOptions();
		const ledOptions = await WebApi.getLedOptions();

		// Cleared while loading, as the page was left
		if (!get().loading) return;

		set((state) => ({
			...state,
			ledOptions,
			AnimationOptions: {
				...AnimationOptions,
				customColors: [
					...AnimationOptions.customColors,
					...Array(
						Math.max(
							0,
							MAX_CUSTOM_COLORS - AnimationOptions.customColors.length,
						),
					).fill(0),
				],
			},
			Lights: LightData?.Lights || [],
			// The index is -1 while the LEDs are off
			selectedProfile: Math.max(AnimationOptions.baseProfileIndex, 0),
			loading: false,
			initialized: true,
		}));
	},
	clearLedOptions: () => set(INITIAL_STATE),
	setSelectedProfile: (selectedProfile: number) => set({ selectedProfile }),
	saveAnimationOptions: async (AnimationOptions: AnimationOptions) => {
		return WebApi.setAnimationOptions({ AnimationOptions });
	},
	saveLightOptions: async (Lights: Light[]) => {
		return WebApi.setLightsDataOptions({ LightData: { Lights } });
	},
	saveLedOptions: async (ledOptions: LedOptions) => {
		return WebApi.setLedOptions(ledOptions);
	},
}));

export default useLedStore;
