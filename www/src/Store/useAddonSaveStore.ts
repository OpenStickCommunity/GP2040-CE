import { create } from 'zustand';
import omit from 'lodash/omit';

// An add-on saved by its own request, after the add-on options
export type AddonSave = {
	label: string;
	dirty: boolean;
	// Resolves false, or rejects, if the save failed
	save: () => Promise<boolean>;
};

type State = {
	addonSaves: { [key: string]: AddonSave };
};

type Actions = {
	setAddonSave: (key: string, addonSave: AddonSave) => void;
	removeAddonSave: (key: string) => void;
};

const useAddonSaveStore = create<State & Actions>()((set) => ({
	addonSaves: {},
	setAddonSave: (key, addonSave) =>
		set((state) => ({
			addonSaves: { ...state.addonSaves, [key]: addonSave },
		})),
	removeAddonSave: (key) =>
		set((state) => ({ addonSaves: omit(state.addonSaves, key) })),
}));

export default useAddonSaveStore;
