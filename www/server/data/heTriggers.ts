import type { z } from '@hono/zod-openapi';
import type * as S from '../schemas';

type Trigger = z.input<typeof S.HETriggerCalibrations>['triggers'][number];

const calibrated: Trigger[] = [
	{
		action: 2,
		idle: 120,
		pressed: 3500,
		active: 1500,
		is_polarized: false,
		noise: 30,
		rapidTrigger: false,
		rtPressSensitivity: 100,
		rtReleaseSensitivity: 150,
		rtSeparateSensitivity: false,
		rtContinuous: false,
	},
	{
		action: 3,
		idle: 3500,
		pressed: 120,
		active: 1500,
		is_polarized: true,
		noise: 30,
		rapidTrigger: false,
		rtPressSensitivity: 100,
		rtReleaseSensitivity: 150,
		rtSeparateSensitivity: false,
		rtContinuous: false,
	},
	{
		action: 4,
		idle: 120,
		pressed: 3500,
		active: 1500,
		is_polarized: false,
		noise: 30,
		rapidTrigger: true,
		rtPressSensitivity: 100,
		rtReleaseSensitivity: 150,
		rtSeparateSensitivity: true,
		rtContinuous: false,
	},
	{
		action: 5,
		idle: 3500,
		pressed: 120,
		active: 2000,
		is_polarized: true,
		noise: 30,
		rapidTrigger: true,
		rtPressSensitivity: 100,
		rtReleaseSensitivity: 150,
		rtSeparateSensitivity: true,
		rtContinuous: false,
	},
];

const unassigned: Trigger = {
	action: -10,
	idle: 100,
	active: 2000,
	pressed: 3500,
	is_polarized: false,
	noise: 30,
	rapidTrigger: false,
	rtPressSensitivity: 100,
	rtReleaseSensitivity: 150,
	rtSeparateSensitivity: false,
	rtContinuous: false,
};

export const heTriggerCalibrations: z.input<typeof S.HETriggerCalibrations> = {
	triggers: Array.from({ length: 32 }, (_, i) => calibrated[i] ?? unassigned),
};

// Simulates each trigger being pressed in turn so Quick Calibrate can be tried without hardware.
// Odd triggers read like a south-facing (polarized) magnet.
export const readHETriggerVoltages = (time: number) =>
	Array.from({ length: 32 }, (_, i) => {
		const phase = ((time / 1000 + i * 0.7) % 8) / 8;
		const press = phase < 0.15 ? Math.sin((phase / 0.15) * Math.PI) : 0;
		const noise = Math.floor(Math.random() * 20);
		return i % 2
			? 3500 - Math.floor(press * 3000) - noise
			: 150 + Math.floor(press * 3200) + noise;
	});
