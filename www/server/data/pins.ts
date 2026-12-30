import type { z } from '@hono/zod-openapi';
import type * as S from '../schemas';

export const peripheralOptions: z.input<typeof S.PeripheralOptions> = {
	peripheral: {
		i2c0: {
			enabled: true,
			sda: 0,
			scl: 1,
			speed: 400000,
		},
		i2c1: {
			enabled: false,
			sda: -1,
			scl: -1,
			speed: 400000,
		},
		spi0: {
			enabled: true,
			rx: 16,
			cs: 17,
			sck: 18,
			tx: 19,
		},
		spi1: {
			enabled: false,
			rx: -1,
			cs: -1,
			sck: -1,
			tx: -1,
		},
		usb0: {
			enabled: true,
			dp: 28,
			enable5v: -1,
			order: 0,
			disablePulldowns: false,
		},
	},
};

export const expansionPins: z.input<typeof S.ExpansionPins> = {
	pins: {
		pcf8575: [
			{
				pin00: { option: 2, direction: 0 },
				pin01: { option: -10, direction: 0 },
				pin02: { option: -10, direction: 0 },
				pin03: { option: -10, direction: 0 },
				pin04: { option: -10, direction: 0 },
				pin05: { option: -10, direction: 0 },
				pin06: { option: -10, direction: 0 },
				pin07: { option: -10, direction: 0 },
				pin08: { option: -10, direction: 0 },
				pin09: { option: -10, direction: 0 },
				pin10: { option: -10, direction: 0 },
				pin11: { option: -10, direction: 0 },
				pin12: { option: -10, direction: 0 },
				pin13: { option: -10, direction: 0 },
				pin14: { option: -10, direction: 0 },
				pin15: { option: -10, direction: 0 },
			},
		],
	},
};

export const bootModeOptions: z.input<typeof S.BootModeOptions> = {
	enabled: false,
	webConfigPinMask: 1,
	usbModePinMask: 14,
	inputModeMappings: [
		{
			pinMask: 2,
			inputMode: 4,
			profileNumber: 1,
		},
		{
			pinMask: 8,
			inputMode: 3,
			profileNumber: 0,
		},
	],
};
