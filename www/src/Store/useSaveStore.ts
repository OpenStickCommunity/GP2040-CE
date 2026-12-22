import { create } from 'zustand';

export type SaveResult = 'saved' | 'failed' | 'invalid';

type State = {
	// The open page's save, or null on a page with nothing to save
	save: (() => Promise<void>) | null;
	dirty: boolean;
	// The save in progress, which can be from a page that has closed
	runningSave: State['save'];
	result: SaveResult | null;
	// The settings to check, or the part that failed to save
	resultNames: string[];
	// Counts the results, so a repeated result shows again
	resultCount: number;
	// Counts successful saves, so forms can take the saved values as unchanged
	savedCount: number;
};

type Actions = {
	register: (save: () => Promise<void>) => void;
	unregister: () => void;
	setDirty: (dirty: boolean) => void;
	runSave: () => Promise<void>;
	reportSave: (result: SaveResult, resultNames?: string[]) => void;
	clearResult: () => void;
};

const INITIAL_STATE: State = {
	save: null,
	dirty: false,
	runningSave: null,
	result: null,
	resultNames: [],
	resultCount: 0,
	savedCount: 0,
};

const useSaveStore = create<State & Actions>()((set, get) => ({
	...INITIAL_STATE,
	register: (save) => set({ save, dirty: false, result: null }),
	unregister: () => set({ save: null, dirty: false, result: null }),
	setDirty: (dirty) => set({ dirty }),
	runSave: async () => {
		const { save, runningSave } = get();
		if (!save || runningSave) return;
		set({ runningSave: save, result: null });
		try {
			await save();
		} catch (error) {
			console.error(error);
			get().reportSave('failed');
		} finally {
			set({ runningSave: null });
		}
	},
	reportSave: (result, resultNames = []) =>
		set((state) => {
			// Ignore a result from a page that has closed
			if (state.runningSave && state.runningSave !== state.save) return state;
			return {
				result,
				resultNames,
				resultCount: state.resultCount + 1,
				savedCount:
					result === 'saved' ? state.savedCount + 1 : state.savedCount,
			};
		}),
	clearResult: () => set({ result: null }),
}));

export default useSaveStore;
