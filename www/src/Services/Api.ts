const API_URL =
	process.env.NODE_ENV === 'production'
		? '/api'
		: `${import.meta.env.VITE_DEV_BASE_URL}/api`;

type GetOptions = {
	cache?: RequestCache;
	headers?: Record<string, string>;
	signal?: AbortSignal;
};

class Api {
	async get(
		endpoint: string,
		{ cache, headers = {}, signal }: GetOptions = {},
	) {
		try {
			const response = await fetch(`${API_URL}/${endpoint}`, {
				method: 'GET',
				headers: {
					'Content-Type': 'application/json',
					...headers,
				},
				cache,
				signal,
			});

			const json = await response.json();
			return Promise.resolve({ data: json });
		} catch (err) {
			return Promise.reject(err);
		}
	}

	async post(endpoint: string, body: unknown, headers: object = {}) {
		try {
			const response = await fetch(`${API_URL}/${endpoint}`, {
				method: 'POST',
				headers: {
					'Content-Type': 'application/json',
					...headers,
				},
				body: JSON.stringify(body),
			});

			const json = await response.json();
			if (json.error) throw new Error(json.error);
			return Promise.resolve({ data: json });
		} catch (err) {
			return Promise.reject(err);
		}
	}

	async save(endpoint: string, body: unknown) {
		try {
			await this.post(endpoint, body);
			return true;
		} catch (err) {
			console.error(err);
			return false;
		}
	}
}

export default new Api();
