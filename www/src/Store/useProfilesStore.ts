import { create } from 'zustand';
import omit from 'lodash/omit';
import WebApi from '../Services/WebApi';
import { PinActionValues } from '../Data/Pins';

// Max number of profiles, including the base profile: the profile library holds one
// profile per 4 KB flash sector at best (a profile with many macros takes up to 3)
export const MAX_PROFILES = 64;

type CustomMasks = {
	customButtonMask: number;
	customDpadMask: number;
};

export type MaskPayload = {
	action: PinActionValues;
} & CustomMasks;

export type PinsType = {
	pin00: MaskPayload;
	pin01: MaskPayload;
	pin02: MaskPayload;
	pin03: MaskPayload;
	pin04: MaskPayload;
	pin05: MaskPayload;
	pin06: MaskPayload;
	pin07: MaskPayload;
	pin08: MaskPayload;
	pin09: MaskPayload;
	pin10: MaskPayload;
	pin11: MaskPayload;
	pin12: MaskPayload;
	pin13: MaskPayload;
	pin14: MaskPayload;
	pin15: MaskPayload;
	pin16: MaskPayload;
	pin17: MaskPayload;
	pin18: MaskPayload;
	pin19: MaskPayload;
	pin20: MaskPayload;
	pin21: MaskPayload;
	pin22: MaskPayload;
	pin23: MaskPayload;
	pin24: MaskPayload;
	pin25: MaskPayload;
	pin26: MaskPayload;
	pin27: MaskPayload;
	pin28: MaskPayload;
	pin29: MaskPayload;
	profileLabel: string;
	enabled: boolean;
	pinInversionEnabled: boolean;
	invertedPins: number[];
	socdModeOverride: boolean;
	socdMode: number;
	// profile library
	id?: number; // 0 / undefined = not stored yet
	tournament?: boolean;
	tournamentSocdMode?: number;
	tournamentExitWebConfigOnly?: boolean;
};

export const getProfilePins = (profile: PinsType) =>
	omit(profile, [
		'profileLabel',
		'enabled',
		'pinInversionEnabled',
		'invertedPins',
		'socdModeOverride',
		'socdMode',
		'id',
		'tournament',
		'tournamentSocdMode',
		'tournamentExitWebConfigOnly',
	]);

type State = {
	profiles: PinsType[];
	loadingProfiles: boolean;
	deletedIds: number[];
	freeSectors: number;
	totalSectors: number;
	sectorsById: Record<number, number>;
};

// Flash blocks the profile list would use once saved: stored blocks, minus removed
// profiles, plus new ones (a new profile copies the base profile's macros, so it takes
// as many blocks as the base profile does)
export const previewProfileSectors = (state: State) => {
	const used = state.totalSectors - state.freeSectors;
	const freed = state.deletedIds.reduce(
		(sum, id) => sum + (state.sectorsById[id] ?? 0),
		0,
	);
	const baseSectors = state.sectorsById[1] ?? 1;
	const added = state.profiles.filter((profile) => !profile.id).length * baseSectors;
	return used - freed + added;
};

export type SetProfilePinType = (
	profileIndex: number,
	pin: string,
	{ action, customButtonMask, customDpadMask }: MaskPayload,
) => void;

type Actions = {
	addProfile: () => void;
	copyBaseProfile: (profileIndex: number) => void;
	fetchProfiles: () => void;
	saveProfiles: () => Promise<object>;
	setProfileLabel: (profileIndex: number, profileLabel: string) => void;
	setProfilePin: SetProfilePinType;
	setPinInversionEnabled: (profileIndex: number, enabled: boolean) => void;
	setProfileSOCDMode: (profileIndex: number, socdMode: number) => void;
	togglePinInverted: (profileIndex: number, pin: number) => void;
	toggleProfileEnabled: (profileIndex: number) => void;
	removeProfile: (profileIndex: number) => void;
	cloneProfile: (profileIndex: number, label: string) => Promise<void>;
	setTournament: (
		profileIndex: number,
		values: Partial<
			Pick<
				PinsType,
				| 'tournament'
				| 'tournamentSocdMode'
				| 'tournamentExitWebConfigOnly'
				| 'profileLabel'
			>
		>,
	) => void;
};

const INITIAL_STATE: State = {
	profiles: [
		// Profiles will be populated dynamically
	],
	loadingProfiles: false,
	deletedIds: [],
	freeSectors: 0,
	totalSectors: 0,
	sectorsById: {},
};

const useProfilesStore = create<State & Actions>()((set, get) => ({
	...INITIAL_STATE,
	addProfile: () => {
		if (get().profiles.length < MAX_PROFILES) {
			set((state) => ({
				profiles: [
					...state.profiles,
					{
						...state.profiles[0],
						profileLabel: `Profile ${state.profiles.length + 1}`,
						enabled: true,
						id: 0,
						tournament: false,
					},
				],
			}));
		}
	},
	fetchProfiles: async () => {
		set({ loadingProfiles: true });

		// Every profile comes from the profile library, one request per profile
		const library = await WebApi.getProfileLibrary();
		const profiles: PinsType[] = [];
		for (const entry of library?.profiles ?? []) {
			const profile = await WebApi.getLibraryProfile(entry.id);
			if (profile && !profile.error) profiles.push(profile);
		}

		set((state) => ({
			...state,
			profiles,
			deletedIds: [],
			freeSectors: library?.freeSectors ?? 0,
			totalSectors: library?.totalSectors ?? 0,
			sectorsById: Object.fromEntries(
				(library?.profiles ?? []).map(
					(entry: { id: number; sectors: number }) => [entry.id, entry.sectors],
				),
			),
			loadingProfiles: false,
		}));
	},
	copyBaseProfile: (profileIndex) =>
		set((state) => ({
			...state,
			profiles: state.profiles.map((profile, index) =>
				index === profileIndex
					? {
							...profile,
							...state.profiles[0],
							profileLabel: profile.profileLabel,
						}
					: profile,
			),
		})),
	setProfilePin: (
		profileIndex,
		pin,
		{ action, customButtonMask = 0, customDpadMask = 0 },
	) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				[pin]: {
					action,
					customButtonMask,
					customDpadMask,
				},
			};
			return { profiles };
		}),
	setProfileLabel: (profileIndex, profileLabel) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = { ...profiles[profileIndex], profileLabel };
			return { profiles };
		}),
	saveProfiles: async () => {
		// never start a save that can't fit: nothing is written
		if (get().totalSectors > 0 && previewProfileSectors(get()) > get().totalSectors)
			throw new Error(
				'Not enough profile storage: remove a profile or some macros first',
			);
		// removed profiles first (frees space), then each profile on its own
		for (const id of get().deletedIds) {
			await WebApi.deleteLibraryProfile(id);
		}
		let lastResult: object = {};
		for (const profile of get().profiles) {
			const result = await WebApi.setLibraryProfile({
				...profile,
				id: profile.id ?? 0,
			});
			if (result?.error) throw new Error(result.error);
			lastResult = result;
		}
		await get().fetchProfiles();
		return lastResult;
	},
	removeProfile: (profileIndex) =>
		set((state) => {
			if (profileIndex === 0) return state; // the base profile stays
			const removed = state.profiles[profileIndex];
			return {
				...state,
				profiles: state.profiles.filter((_, index) => index !== profileIndex),
				deletedIds: removed?.id
					? [...state.deletedIds, removed.id]
					: state.deletedIds,
			};
		}),
	cloneProfile: async (profileIndex, label) => {
		const source = get().profiles[profileIndex];
		if (!source?.id) return;
		const result = await WebApi.cloneLibraryProfile(source.id, label);
		if (result?.error) throw new Error(result.error);
		await get().fetchProfiles();
	},
	setTournament: (profileIndex, values) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = { ...profiles[profileIndex], ...values };
			return { profiles };
		}),
	setPinInversionEnabled: (profileIndex, pinInversionEnabled) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				pinInversionEnabled,
			};
			return { profiles };
		}),
	setProfileSOCDMode: (profileIndex, socdMode) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				socdModeOverride: socdMode >= 0,
				socdMode: socdMode >= 0 ? socdMode : profiles[profileIndex].socdMode,
			};
			return { profiles };
		}),
	togglePinInverted: (profileIndex, pin) =>
		set((state) => {
			const profiles = [...state.profiles];
			const invertedPins = profiles[profileIndex].invertedPins ?? [];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				invertedPins: invertedPins.includes(pin)
					? invertedPins.filter((invertedPin) => invertedPin !== pin)
					: [...invertedPins, pin],
			};
			return { profiles };
		}),
	toggleProfileEnabled: (profileIndex) =>
		set((state) => {
			const profiles = [...state.profiles];
			profiles[profileIndex] = {
				...profiles[profileIndex],
				enabled: !profiles[profileIndex].enabled,
			};
			return { ...state, profiles };
		}),
}));

export default useProfilesStore;
