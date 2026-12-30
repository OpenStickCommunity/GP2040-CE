import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';

export const rapidoc = readFileSync(
	createRequire(import.meta.url).resolve('rapidoc'),
	'utf8',
);

export const docsPage = `<!doctype html>
<html lang="en">
	<head>
		<meta charset="utf-8" />
		<meta name="viewport" content="width=device-width, initial-scale=1" />
		<title>GP2040-CE web config API</title>
		<script type="module" src="/rapidoc.js"></script>
	</head>
	<body>
		<rapi-doc
			spec-url="/schema"
			render-style="focused"
			schema-style="table"
			show-header="false"
			show-method-in-nav-bar="as-colored-block"
			use-path-in-nav-bar="true"
			allow-authentication="false"
			allow-server-selection="false"
		></rapi-doc>
		<script>
			const dark = matchMedia('(prefers-color-scheme: dark)').matches;
			document.querySelector('rapi-doc').setAttribute('theme', dark ? 'dark' : 'light');
		</script>
	</body>
</html>`;
