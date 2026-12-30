import { create } from 'zustand';
import Api from '../Services/Api';

type State = {
	boardDefinition: {
		minPin: number;
		maxPin: number;
		analogPins: Array<number>;
		availablePins: {};
		usedPins: {};
	};
	loading: boolean;
	error: boolean;
};

type Actions = {
	getBoardDefinition: () => void;
};

const INITIAL_STATE: State = {
	boardDefinition: {
		minPin: -1,
		maxPin: -1,
		analogPins: [],
		availablePins: [],
		usedPins: {},
	},
	loading: false,
	error: false,
};

const useBoardDefinition = create<State & Actions>()((set) => ({
	...INITIAL_STATE,
	getBoardDefinition: async () => {
		set({ loading: true });

		try {
			const { data } = await Api.get('getBoardDefinition');

			set({ boardDefinition: data.pico });
		} catch (error) {
			set({ error: true, loading: false });
		}
	},
}));

export default useBoardDefinition;
