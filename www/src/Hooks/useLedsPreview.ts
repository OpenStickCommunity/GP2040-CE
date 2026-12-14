import { useCallback } from 'react';
import WebApi from '../Services/WebApi';
import { AnimationProfile, Light } from '../Store/useLedStore';

const useLedsPreview = () => {
	// Turn off LEDs when the hook unmounts
	// Should we reset LEDs on unmount?
	// useEffect(() => {
	// 	return () => turnOffLeds();
	// }, []);

	const activateLedsOnId = useCallback(
		async (pin: number, isCase: boolean = false, inputSource: number = 0) => {
			await WebApi.setAnimationButtonTestMode({
				TestData: {
					testMode: 2,
				},
			});
			await WebApi.setAnimationButtonTestState({
				TestLight: {
					testID: pin,
					testIsNonButtonLight: isCase,
					// LIGHT_INPUT_SOURCES
					inputSource,
				},
			});
		},
		[],
	);

	const activateLedsProfile = useCallback(
		async (
			profile: AnimationProfile,
			bright: number,
			maxBright: number,
			customColors: number[],
		) => {
			WebApi.setAnimationButtonTestMode({
				TestData: {
					testMode: 4,
					testProfile: profile,
					overrideBrightness: bright,
					overrideMaxBrightness: maxBright,
					overrideCustomColors: customColors,
				},
			});
		},
		[],
	);

	const activateLedsLayout = useCallback(
		async (Lights: Light[], ledFormat: number) => {
			WebApi.setAnimationButtonTestLights({
				TestLights: { Lights, ledFormat },
			});
		},
		[],
	);

	const activateLedsChase = useCallback(async () => {
		WebApi.setAnimationButtonTestMode({
			TestData: {
				testMode: 3,
			},
		});
	}, []);

	const turnOffLeds = useCallback(() => {
		WebApi.setAnimationButtonTestMode({
			TestData: {
				testMode: 1,
			},
		});
	}, []);

	const turnOffLedTestModes = useCallback(() => {
		WebApi.clearAnimationButtonTestMode({
			TestData: {},
		});
	}, []);

	return {
		activateLedsOnId,
		activateLedsProfile,
		activateLedsLayout,
		activateLedsChase,
		turnOffLeds,
		turnOffLedTestModes,
	};
};

export default useLedsPreview;
