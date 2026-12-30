import { serve } from '@hono/node-server';
import { app } from './app';

const port = Number(process.env.PORT) || 8080;

serve({ fetch: app.fetch, port }, () => {
	console.log(`Dev app listening at http://localhost:${port}`);
	console.log(`OpenAPI schema at http://localhost:${port}/schema`);
	console.log(`API docs at http://localhost:${port}/docs`);
});
