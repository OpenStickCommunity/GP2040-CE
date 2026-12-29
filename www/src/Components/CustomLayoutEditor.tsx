import { useEffect, useState } from 'react';
import { Accordion, Alert, Button, Form, Row } from 'react-bootstrap';
import { useTranslation } from 'react-i18next';
import { GPElement, GPLever_Mode, GPShape_Type } from '@proto/enums';

import FormControl from './FormControl';
import FormSelect from './FormSelect';
import { BUTTON_MASKS, DPAD_MASKS } from '../Data/Buttons';
import {
	DEFAULT_MAX_PIN,
	LayoutElement,
	MAX_ANGLE,
	MAX_CUSTOM_LAYOUT_ELEMENTS,
	MAX_HE_SENSOR,
	MAX_POLYGON_SIDES,
	generateLayoutCode,
	parseLayoutCode,
} from '../Services/CustomLayout';

const KEY = 'DisplayConfig:form.custom-layout-editor';

const TYPES = [
	GPElement.GP_ELEMENT_BTN_BUTTON,
	GPElement.GP_ELEMENT_DIR_BUTTON,
	GPElement.GP_ELEMENT_PIN_BUTTON,
	GPElement.GP_ELEMENT_HE_BUTTON,
	GPElement.GP_ELEMENT_LEVER,
	GPElement.GP_ELEMENT_SHAPE,
];

const SHAPES = [
	GPShape_Type.GP_SHAPE_ELLIPSE,
	GPShape_Type.GP_SHAPE_SQUARE,
	GPShape_Type.GP_SHAPE_PILL,
	GPShape_Type.GP_SHAPE_POLYGON,
	GPShape_Type.GP_SHAPE_ARC,
	GPShape_Type.GP_SHAPE_LINE,
];

const LEVER_MODES = [
	GPLever_Mode.GP_LEVER_MODE_DPAD,
	GPLever_Mode.GP_LEVER_MODE_DIGITAL,
	GPLever_Mode.GP_LEVER_MODE_LEFT_ANALOG,
	GPLever_Mode.GP_LEVER_MODE_RIGHT_ANALOG,
];

const SIZE = 6;

const NEW_ELEMENT: LayoutElement = {
	type: GPElement.GP_ELEMENT_BTN_BUTTON,
	value: BUTTON_MASKS[0].value,
	x1: 64,
	y1: 32,
	x2: SIZE,
	y2: SIZE,
	stroke: 1,
	fill: 1,
	shape: GPShape_Type.GP_SHAPE_ELLIPSE,
	angleStart: 0,
	angleEnd: 0,
	closed: 0,
};

const defaultValue = (type: number) => {
	switch (type) {
		case GPElement.GP_ELEMENT_BTN_BUTTON:
			return BUTTON_MASKS[0].value;
		case GPElement.GP_ELEMENT_DIR_BUTTON:
			return DPAD_MASKS[0].value;
		case GPElement.GP_ELEMENT_LEVER:
			return GPLever_Mode.GP_LEVER_MODE_DPAD;
		default:
			return 0;
	}
};

function shapeDefaults(shape: number, x: number, y: number) {
	const base = { shape, x1: x, y1: y, angleStart: 0, angleEnd: 0, closed: 0 };
	const radius = Math.min(SIZE, x, y);
	switch (shape) {
		case GPShape_Type.GP_SHAPE_SQUARE:
			return { ...base, x2: x + SIZE * 2, y2: y + SIZE * 2 };
		case GPShape_Type.GP_SHAPE_PILL:
			return { ...base, x2: x + SIZE * 3, y2: y + SIZE * 2 };
		case GPShape_Type.GP_SHAPE_LINE:
			return { ...base, x2: x + SIZE * 2, y2: y };
		case GPShape_Type.GP_SHAPE_POLYGON:
			return { ...base, x2: radius, y2: 6 };
		case GPShape_Type.GP_SHAPE_ARC:
			return {
				...base,
				x2: radius,
				y2: radius,
				angleStart: 180,
				angleEnd: 360,
			};
		default:
			return { ...base, x2: SIZE, y2: SIZE };
	}
}

const LEVER_INVERT =
	GPLever_Mode.GP_LEVER_MODE_INVERT_X | GPLever_Mode.GP_LEVER_MODE_INVERT_Y;

type Option = { value: number; label: string };

type NumberInputProps = {
	label: string;
	value: number;
	max: number;
	min?: number;
	className: string;
	onChange: (value: number) => void;
};

function NumberInput({
	label,
	value,
	max,
	min = 0,
	className,
	onChange,
}: NumberInputProps) {
	const [text, setText] = useState(String(value));
	useEffect(() => setText(String(value)), [value]);
	return (
		<FormControl
			type="number"
			label={label}
			groupClassName={`${className} mb-2`}
			className="form-control-sm"
			min={min}
			max={max}
			value={text}
			onChange={(event: React.ChangeEvent<HTMLInputElement>) => {
				setText(event.target.value);
				const parsed = parseInt(event.target.value, 10);
				if (!Number.isNaN(parsed))
					onChange(Math.min(Math.max(parsed, min), max));
			}}
			onBlur={() => setText(String(value))}
		/>
	);
}

type SelectInputProps = {
	label: string;
	value: number;
	options: Option[];
	className: string;
	onChange: (value: number) => void;
};

function SelectInput({
	label,
	value,
	options,
	className,
	onChange,
}: SelectInputProps) {
	return (
		<FormSelect
			label={label}
			groupClassName={`${className} mb-2`}
			className="form-select-sm"
			value={value}
			onChange={(event) => onChange(Number(event.target.value))}
		>
			{options.map((option) => (
				<option key={option.value} value={option.value}>
					{option.label}
				</option>
			))}
		</FormSelect>
	);
}

type ElementFieldsProps = {
	id: string;
	element: LayoutElement;
	maxPin: number;
	buttonName: (label: string) => string;
	onChange: (element: LayoutElement) => void;
};

function ElementFields({
	id,
	element,
	maxPin,
	buttonName,
	onChange,
}: ElementFieldsProps) {
	const { t } = useTranslation('');
	const label = (key: string) => t(`${KEY}.${key}`);
	const typeName = (value: number) => t(`Proto:GPElement.${GPElement[value]}`);
	const shapeName = (value: number) =>
		t(`Proto:GPShape_Type.${GPShape_Type[value]}`);
	const leverModeName = (value: number) =>
		t(`Proto:GPLever_Mode.${GPLever_Mode[value]}`);
	const update = (changes: Partial<LayoutElement>) =>
		onChange({ ...element, ...changes });
	const { type, shape } = element;
	const lever = type === GPElement.GP_ELEMENT_LEVER;
	const centered =
		lever ||
		shape === GPShape_Type.GP_SHAPE_ELLIPSE ||
		shape === GPShape_Type.GP_SHAPE_ARC ||
		shape === GPShape_Type.GP_SHAPE_POLYGON;
	const radiusRoom =
		!lever &&
		(shape === GPShape_Type.GP_SHAPE_ARC ||
			shape === GPShape_Type.GP_SHAPE_POLYGON);

	const number = (
		key: keyof LayoutElement,
		fieldLabel: string,
		className: string,
		max = 255,
		min = 0,
	) => (
		<NumberInput
			key={key}
			label={fieldLabel}
			value={element[key]}
			min={min}
			max={max}
			className={className}
			onChange={(value) => update({ [key]: value })}
		/>
	);

	const toggle = (
		key: string,
		toggleLabel: string,
		checked: boolean,
		onToggle: (checked: boolean) => void,
	) => (
		<Form.Check
			key={key}
			inline
			type="switch"
			id={`${id}-${key}`}
			label={toggleLabel}
			checked={checked}
			onChange={(event) => onToggle(event.target.checked)}
		/>
	);

	const options = (list: Option[], value: number) =>
		list.some((option) => option.value === value)
			? list
			: [{ value, label: t(`${KEY}.value-combined`, { value }) }, ...list];

	const valueField = () => {
		switch (type) {
			case GPElement.GP_ELEMENT_BTN_BUTTON:
				return (
					<SelectInput
						label={typeName(type)}
						value={element.value}
						options={options(
							BUTTON_MASKS.map((mask) => ({
								value: mask.value,
								label: buttonName(mask.label),
							})),
							element.value,
						)}
						className="col-12"
						onChange={(value) => update({ value })}
					/>
				);
			case GPElement.GP_ELEMENT_DIR_BUTTON:
				return (
					<SelectInput
						label={typeName(type)}
						value={element.value}
						options={options(DPAD_MASKS, element.value)}
						className="col-12"
						onChange={(value) => update({ value })}
					/>
				);
			case GPElement.GP_ELEMENT_PIN_BUTTON:
				return number('value', typeName(type), 'col-12', maxPin);
			case GPElement.GP_ELEMENT_HE_BUTTON:
				return number('value', label('value-he'), 'col-12', MAX_HE_SENSOR);
			case GPElement.GP_ELEMENT_LEVER: {
				const mode = element.value & ~LEVER_INVERT;
				return (
					<SelectInput
						label={label('lever-mode')}
						value={mode}
						options={options(
							LEVER_MODES.map((value) => ({
								value,
								label: leverModeName(value),
							})),
							mode,
						)}
						className="col-12"
						onChange={(value) =>
							update({ value: value | (element.value & LEVER_INVERT) })
						}
					/>
				);
			}
			default:
				return null;
		}
	};

	const positionFields = () => {
		if (centered)
			return [
				number('x1', label('x'), 'col-4', 255, radiusRoom ? element.x2 : 0),
				number('y1', label('y'), 'col-4', 255, radiusRoom ? element.x2 : 0),
				number(
					'x2',
					label('radius'),
					'col-4',
					radiusRoom ? Math.min(element.x1, element.y1) : 255,
				),
			];
		if (shape === GPShape_Type.GP_SHAPE_LINE)
			return [
				number('x1', label('start-x'), 'col-6'),
				number('y1', label('start-y'), 'col-6'),
				number('x2', label('end-x'), 'col-6'),
				number('y2', label('end-y'), 'col-6'),
			];
		return [
			number('x1', label('left'), 'col-6'),
			number('y1', label('top'), 'col-6'),
			number('x2', label('right'), 'col-6'),
			number('y2', label('bottom'), 'col-6'),
			number('angleStart', label('rotation-degrees'), 'col-12', MAX_ANGLE),
		];
	};

	const shapeFields = () => {
		if (lever) return null;
		if (shape === GPShape_Type.GP_SHAPE_POLYGON)
			return [
				number('y2', label('sides'), 'col-6', MAX_POLYGON_SIDES, 1),
				number('angleStart', label('rotation-radians'), 'col-6', MAX_ANGLE),
			];
		if (shape === GPShape_Type.GP_SHAPE_ARC)
			return [
				number('angleStart', label('angle-start'), 'col-6', MAX_ANGLE),
				number('angleEnd', label('angle-end'), 'col-6', MAX_ANGLE),
			];
		return null;
	};

	const leverFlag = (bit: number) =>
		toggle(
			String(bit),
			leverModeName(bit),
			Boolean(element.value & bit),
			(on) =>
				update({ value: on ? element.value | bit : element.value & ~bit }),
		);

	return (
		<>
			<Row>
				<SelectInput
					label={label('type')}
					value={type}
					options={TYPES.map((value) => ({ value, label: typeName(value) }))}
					className={lever ? 'col-12' : 'col-6'}
					onChange={(value) =>
						update({ type: value, value: defaultValue(value) })
					}
				/>
				{!lever && (
					<SelectInput
						label={label('shape')}
						value={shape}
						options={SHAPES.map((value) => ({
							value,
							label: shapeName(value),
						}))}
						className="col-6"
						onChange={(value) =>
							update(shapeDefaults(value, element.x1, element.y1))
						}
					/>
				)}
				{valueField()}
				{positionFields()}
				{shapeFields()}
			</Row>
			<div className="mt-2">
				{toggle('stroke', label('stroke'), Boolean(element.stroke), (on) =>
					update({ stroke: on ? 1 : 0 }),
				)}
				{type === GPElement.GP_ELEMENT_SHAPE &&
					toggle('fill', label('fill'), Boolean(element.fill), (on) =>
						update({ fill: on ? 1 : 0 }),
					)}
				{!lever &&
					shape === GPShape_Type.GP_SHAPE_ARC &&
					toggle('closed', label('closed'), Boolean(element.closed), (on) =>
						update({ closed: on ? 1 : 0 }),
					)}
				{lever && [
					leverFlag(GPLever_Mode.GP_LEVER_MODE_INVERT_X),
					leverFlag(GPLever_Mode.GP_LEVER_MODE_INVERT_Y),
				]}
			</div>
			{!lever && type !== GPElement.GP_ELEMENT_SHAPE && (
				<Form.Text muted>{label('button-fill-hint')}</Form.Text>
			)}
		</>
	);
}

type Props = {
	name: string;
	label: string;
	code: string;
	setFieldValue: (name: string, value: string) => void;
	maxPin?: number;
	buttonLabels?: Record<string, string>;
};

export default function CustomLayoutEditor({
	name,
	label,
	code,
	setFieldValue,
	maxPin = DEFAULT_MAX_PIN,
	buttonLabels = {},
}: Props) {
	const { t } = useTranslation('');
	const [open, setOpen] = useState<number | null>(null);
	const { elements, error } = parseLayoutCode(code, maxPin);

	const buttonName = (mask: string) => buttonLabels[mask] || mask;

	const write = (next: LayoutElement[]) =>
		setFieldValue(name, generateLayoutCode(next));

	const describe = (element: LayoutElement) => {
		switch (element.type) {
			case GPElement.GP_ELEMENT_BTN_BUTTON: {
				const mask = BUTTON_MASKS.find((m) => m.value === element.value);
				return t(`${KEY}.list-button`, {
					label: mask ? buttonName(mask.label) : element.value,
				});
			}
			case GPElement.GP_ELEMENT_DIR_BUTTON: {
				const mask = DPAD_MASKS.find((m) => m.value === element.value);
				return t(`${KEY}.list-direction`, {
					label: mask?.label ?? element.value,
				});
			}
			case GPElement.GP_ELEMENT_PIN_BUTTON:
				return t(`${KEY}.list-pin`, { value: element.value });
			case GPElement.GP_ELEMENT_HE_BUTTON:
				return t(`${KEY}.list-he`, { value: element.value });
			default:
				return t(`Proto:GPElement.${GPElement[element.type]}`);
		}
	};

	if (error !== null)
		return (
			<div className="mb-3">
				<Form.Label>{label}</Form.Label>
				<Alert variant="warning">{t(`${KEY}.code-error`)}</Alert>
			</div>
		);

	return (
		<div className="mb-3">
			<Form.Label>{label}</Form.Label>
			{elements.length === 0 ? (
				<p className="text-muted">{t(`${KEY}.empty`)}</p>
			) : (
				<Accordion
					className="mb-2"
					activeKey={open === null ? null : String(open)}
					onSelect={(key) => setOpen(key == null ? null : Number(key))}
				>
					{elements.map((element, index) => (
						<Accordion.Item key={index} eventKey={String(index)}>
							<Accordion.Header>
								{index + 1}. {describe(element)}
							</Accordion.Header>
							<Accordion.Body>
								{open === index && (
									<>
										<ElementFields
											id={`custom-layout-${name}`}
											element={element}
											maxPin={maxPin}
											buttonName={buttonName}
											onChange={(changed) =>
												write(
													elements.map((other, i) =>
														i === index ? changed : other,
													),
												)
											}
										/>
										<div className="text-end mt-3">
											<Button
												variant="danger"
												onClick={() => {
													write(elements.filter((_, i) => i !== index));
													setOpen(null);
												}}
											>
												{t(`${KEY}.delete`)}
											</Button>
										</div>
									</>
								)}
							</Accordion.Body>
						</Accordion.Item>
					))}
				</Accordion>
			)}
			<Button
				variant="secondary"
				className="w-100"
				disabled={elements.length >= MAX_CUSTOM_LAYOUT_ELEMENTS}
				onClick={() => {
					write([...elements, NEW_ELEMENT]);
					setOpen(elements.length);
				}}
			>
				{t(`${KEY}.add`)}
			</Button>
		</div>
	);
}
