import { OpenAPIHono, z } from '@hono/zod-openapi';
import type { Context } from 'hono';

type Reply<T> = T | Promise<T>;

type GetRoute<R extends z.ZodType> = {
	summary: string;
	response?: R;
	reply: (c: Context) => Reply<z.input<R> | void>;
};

type PostRoute<B extends z.ZodType, R extends z.ZodType> = {
	summary: string;
	body: B;
	response?: R;
	strict?: boolean;
	reply?: (body: z.output<B>) => Reply<z.input<R>>;
};

const valueAt = (issue: z.core.$ZodIssue, body: unknown) =>
	issue.path.reduce<unknown>(
		(parent, key) => (parent as Record<PropertyKey, unknown>)?.[key],
		body,
	);

const isMissing = (issue: z.core.$ZodIssue, body: unknown) =>
	valueAt(issue, body) == null;

const isConvertedByFirmware = (issue: z.core.$ZodIssue, body: unknown) => {
	const value = valueAt(issue, body);
	const isNumeric =
		['boolean', 'number'].includes(typeof value) ||
		(typeof value === 'string' &&
			value.trim() !== '' &&
			Number.isFinite(Number(value)));

	if (issue.code === 'invalid_type')
		return ['number', 'int', 'boolean'].includes(issue.expected) && isNumeric;
	if (issue.code === 'invalid_value')
		return isNumeric && issue.values.includes(Number(value));
	// A button mask with the highest bit (E12) is negative in JavaScript
	if (issue.code === 'too_small')
		return issue.minimum === 0 && typeof value === 'number';
	return false;
};

const warn = (path: string, what: string, issues: z.core.$ZodIssue[]) => {
	if (!issues.length) return;
	console.warn(
		`${path}: ${what} does not match the schema\n${z.prettifyError({ issues } as z.ZodError)}`,
	);
};

/**
 * Registers routes both in the app and in the OpenAPI document.
 *
 * Mismatches are logged and, unless a route is strict, not refused: the firmware accepts partial and loosely typed bodies, and
 * the mock server should not fail where a board would not.
 */
export const createApi = (app: OpenAPIHono) => {
	const send = async (
		c: Context,
		schema: z.ZodType | undefined,
		reply: unknown,
	) => {
		const data = await reply;
		if (data === undefined) return c.body(null);
		const result = schema?.safeParse(data);
		if (result?.error) warn(c.req.path, 'mock response', result.error.issues);
		return c.json(data);
	};

	const responses = (schema?: z.ZodType) => ({
		200: schema
			? { description: 'OK', content: { 'application/json': { schema } } }
			: { description: 'OK, with an empty body' },
	});

	return {
		get<R extends z.ZodType = z.ZodVoid>(
			path: string,
			{ summary, response, reply }: GetRoute<R>,
		) {
			app.openAPIRegistry.registerPath({
				method: 'get',
				path,
				summary,
				responses: responses(response),
			});
			app.get(path, (c) => send(c, response, reply(c)));
		},

		post<B extends z.ZodType, R extends z.ZodType = B>(
			path: string,
			{ summary, body: schema, response, strict, reply }: PostRoute<B, R>,
		) {
			app.openAPIRegistry.registerPath({
				method: 'post',
				path,
				summary,
				request: { body: { content: { 'application/json': { schema } } } },
				responses: responses(response ?? schema),
			});
			app.post(path, async (c) => {
				const body = await c.req.json().catch(() => ({}));
				const result = schema.safeParse(body);
				const issues = (result.error?.issues ?? []).filter(
					(issue) =>
						!isConvertedByFirmware(issue, body) &&
						!(strict && isMissing(issue, body)),
				);
				warn(path, 'request', issues);
				if (strict && issues.length)
					return c.json({ error: 'invalid JSON document' }, 400);
				if (!reply) return c.json(body);

				return send(c, response, reply(body as z.output<B>));
			});
		},
	};
};
