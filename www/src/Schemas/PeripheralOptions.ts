import * as z from 'zod/mini';
import { formBoolean, formNumber } from '../Services/FormSchema';
import type { basePeripheralMapping } from '../Services/WebApi';

type Blocks = typeof basePeripheralMapping.peripheral;
type Fields<Block extends keyof Blocks> = Record<
	keyof Blocks[Block],
	z.ZodMiniType
>;

const i2cBlock = (label: string) =>
	z.object({
		enabled: formBoolean(`${label} Enabled`),
		sda: formNumber('sda Pin'),
		scl: formNumber('scl Pin'),
		speed: formNumber(`${label} speed Setting`),
	} satisfies Fields<'i2c0' | 'i2c1'>);

const spiBlock = (label: string) =>
	z.object({
		enabled: formBoolean(`${label} Enabled`),
		rx: formNumber('rx Pin'),
		cs: formNumber('cs Pin'),
		sck: formNumber('sck Pin'),
		tx: formNumber('tx Pin'),
	} satisfies Fields<'spi0' | 'spi1'>);

const usbBlock = z
	.object({
		enabled: formBoolean('usb0 Enabled'),
		dp: formNumber('dp Pin'),
		dm: formNumber('dm Pin'),
		enable5v: formNumber('enable5v Pin'),
		order: formNumber('usb0 order'),
		disablePulldowns: z._default(formBoolean('disablePulldowns'), false),
	} satisfies Fields<'usb0'>)
	.check(
		z.refine(
			({ enabled, dp = -1, dm = -1 }) =>
				!enabled || (dp >= 0 && dm >= 0 && Math.abs(dp - dm) === 1),
			{
				path: ['dm'],
				message: 'PeripheralMapping:usb-pins-consecutive',
				when: () => true,
			},
		),
	);

export const peripheralOptionsSchema = z.object({
	peripheral: z.object({
		i2c0: i2cBlock('i2c0'),
		i2c1: i2cBlock('i2c1'),
		spi0: spiBlock('spi0'),
		spi1: spiBlock('spi1'),
		usb0: usbBlock,
	} satisfies Record<keyof Blocks, z.ZodMiniType>),
});
