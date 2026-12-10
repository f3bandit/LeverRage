import {
	FormEvent,
	memo,
	useCallback,
	useContext,
	useEffect,
	useState,
} from 'react';
import { NavLink } from 'react-router-dom';
import { useShallow } from 'zustand/react/shallow';
import {
	Alert,
	Button,
	Col,
	Form,
	FormCheck,
	Nav,
	OverlayTrigger,
	Row,
	Tab,
	Tooltip,
} from 'react-bootstrap';
import { Trans, useTranslation } from 'react-i18next';
import invert from 'lodash/invert';
import omit from 'lodash/omit';

import { AppContext } from '../Contexts/AppContext';
import useProfilesStore, {
	getProfilePins,
	MaskPayload,
	MAX_PROFILES,
	previewProfileSectors,
} from '../Store/useProfilesStore';

import Section from '../Components/Section';
import CustomSelect from '../Components/CustomSelect';
import CaptureButton from '../Components/CaptureButton';

import { BUTTON_MASKS, DPAD_MASKS, getButtonLabels } from '../Data/Buttons';
import { BUTTON_ACTIONS, PinActionKeys, PinActionValues } from '../Data/Pins';
import './PinMapping.scss';
import { MultiValue, SingleValue } from 'react-select';
import InfoCircle from '../Icons/InfoCircle';
import WebApi, { baseUrl } from '../Services/WebApi';
import {
	ADVANCED_SOCD_SLOTS,
	getAdvancedSOCDLabel,
	getEnabledAdvancedSOCDSlots,
} from '../Components/AdvancedSOCD';
import useLedsPreview from '../Hooks/useLedsPreview';
import { useRememberedTab } from '../Hooks/useRememberedTab';

type OptionType = {
	label: string;
	value: PinActionValues;
	type: string;
	customButtonMask: number;
	customDpadMask: number;
};

const disabledOptions = [
	BUTTON_ACTIONS.RESERVED,
	BUTTON_ACTIONS.ASSIGNED_TO_ADDON,
] as PinActionValues[];

const getMask = (maskArr: { label: string; value: number }[], key: string) =>
	maskArr.find(
		({ label }) => label?.toUpperCase() === key.split('BUTTON_PRESS_')?.pop(),
	);

const isNonSelectable = (action: PinActionValues) =>
	[
		BUTTON_ACTIONS.NONE,
		BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO,
		...disabledOptions,
	].includes(action);

const isDisabled = (action: PinActionValues) =>
	disabledOptions.includes(action);

const options = Object.entries(BUTTON_ACTIONS)
	.filter(([, value]) => !isNonSelectable(value))
	.map(([key, value]) => {
		const buttonMask = getMask(BUTTON_MASKS, key);
		const dpadMask = getMask(DPAD_MASKS, key);

		return {
			label: key,
			value,
			type: buttonMask
				? 'customButtonMask'
				: dpadMask
					? 'customDpadMask'
					: 'action',
			customButtonMask: buttonMask?.value || 0,
			customDpadMask: dpadMask?.value || 0,
		};
	});

const groupedOptions = [
	{
		label: 'Buttons',
		options: options.filter(({ type }) => type !== 'action'),
	},
	{
		label: 'Actions',
		options: options.filter(({ type }) => type === 'action'),
	},
];

const getMultiValue = (pinData: MaskPayload) => {
	if (pinData.action === BUTTON_ACTIONS.NONE) return;
	if (isDisabled(pinData.action)) {
		const actionKey = invert(BUTTON_ACTIONS)[pinData.action];
		return [
			{
				label: actionKey,
				value: pinData.action,
				type: 'action',
				customButtonMask: pinData.customButtonMask,
				customDpadMask: pinData.customDpadMask,
			},
		];
	}

	return pinData.action === BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO
		? options.filter(
				({ type, customButtonMask, customDpadMask }) =>
					(pinData.customButtonMask & customButtonMask &&
						type === 'customButtonMask') ||
					(pinData.customDpadMask & customDpadMask &&
						type === 'customDpadMask'),
			)
		: options.filter((option) => option.value === pinData.action);
};

const ProfileLabel = memo(function ProfileLabel({
	profileIndex,
}: {
	profileIndex: number;
}) {
	const { t } = useTranslation('');
	const setProfileLabel = useProfilesStore((state) => state.setProfileLabel);
	const profileLabel = useProfilesStore(
		(state) => state.profiles[profileIndex].profileLabel,
	);

	const onLabelChange = useCallback(
		(event: React.ChangeEvent<HTMLInputElement>) =>
			setProfileLabel(
				profileIndex,
				event.target.value.replace(/[^\x20-\x7e]/g, ''),
			),
		[],
	);

	return (
		<div>
			<Form.Label>{t('PinMapping:profile-label-title')}</Form.Label>
			<Form.Control
				type="text"
				value={profileLabel}
				placeholder={t('PinMapping:profile-label-default', {
					profileNumber: profileIndex + 1,
				})}
				onChange={onLabelChange}
				maxLength={32}
				pattern="[\x20-\x7e]+"
			/>
			<Form.Text muted>{t('PinMapping:profile-label-description')}</Form.Text>
		</div>
	);
});

// Short device name for auto-naming tournament profiles, e.g. "COSMOX C16":
// the device picked in Settings > Your device (the build's board until one is picked)
const useDeviceName = () => {
	const [deviceName, setDeviceName] = useState('');
	useEffect(() => {
		fetch(`${baseUrl}/api/getDevice`)
			.then((res) => res.json())
			.then((data) => {
				const label: string = data?.label ?? '';
				setDeviceName(label.includes('|') ? label.split('|').pop()!.trim() : label);
			})
			.catch(() => {});
	}, []);
	return deviceName;
};

// The device picked in Settings > Your device (or the build's board) with its default pins
const useDeviceDefaults = () => {
	const [device, setDevice] = useState<{
		label: string;
		pins: Record<string, number>;
	} | null>(null);
	useEffect(() => {
		(async () => {
			try {
				const current = await (await fetch(`${baseUrl}/api/getDevice`)).json();
				const { default: list } = await import('../Data/Devices.json');
				const found = (list as any[]).find((d) => d.id === current?.id);
				if (found) setDevice({ label: found.label.replace('|', ' '), pins: found.pins });
			} catch {
				// no device data: no button
			}
		})();
	}, []);
	return device;
};

const DeviceDefaultsButton = ({ profileIndex }: { profileIndex: number }) => {
	const device = useDeviceDefaults();
	const setProfilePin = useProfilesStore((state) => state.setProfilePin);
	if (!device) return null;
	const load = () => {
		const profile = useProfilesStore.getState().profiles[profileIndex] as any;
		for (let pin = 0; pin < 30; pin++) {
			const key = `pin${String(pin).padStart(2, '0')}`;
			const current = profile?.[key]?.action;
			const action = device.pins[key];
			// add-on and reserved pins stay as they are (screen, LEDs, USB)
			if (current === BUTTON_ACTIONS.ASSIGNED_TO_ADDON || current === BUTTON_ACTIONS.RESERVED)
				continue;
			if (action === BUTTON_ACTIONS.ASSIGNED_TO_ADDON) continue;
			setProfilePin(profileIndex, key, {
				action: (action ?? BUTTON_ACTIONS.NONE) as PinActionValues,
				customButtonMask: 0,
				customDpadMask: 0,
			});
		}
	};
	return (
		<Button variant="secondary" onClick={load}>
			Load {device.label} pins
		</Button>
	);
};

const TournamentSettings = memo(function TournamentSettings({
	profileIndex,
}: {
	profileIndex: number;
}) {
	const setTournament = useProfilesStore((state) => state.setTournament);
	const profile = useProfilesStore((state) => state.profiles[profileIndex]);
	const deviceName = useDeviceName();
	const enabled = !!profile.tournament;

	return (
		<div className="mt-3">
			<FormCheck
				type="switch"
				id={`tournament-${profileIndex}`}
				label="Tournament profile"
				checked={enabled}
				onChange={(e) =>
					setTournament(
						profileIndex,
						e.target.checked
							? {
									tournament: true,
									tournamentSocdMode: profile.tournamentSocdMode ?? 1,
									profileLabel: `${deviceName || 'Device'} Tournament`.slice(0, 32),
								}
							: { tournament: false },
					)
				}
			/>
			<Form.Text muted>
				While this profile is active: macros, turbo, D-pad mode switching and
				the extra function keys are off (and not loaded), duplicate buttons are
				cut, SOCD is forced to the rule below, and TOURNAMENT shows in the
				status bar.
			</Form.Text>
			{enabled && (
				<>
					<Form.Label className="mt-2">Tournament SOCD rule</Form.Label>
					<Form.Select
						value={profile.tournamentSocdMode ?? 1}
						onChange={(e) =>
							setTournament(profileIndex, {
								tournamentSocdMode: Number(e.target.value),
							})
						}
					>
						<option value={1}>Neutral (Capcom Pro Tour)</option>
						<option value={0}>Up priority (allowed at 2XKO events)</option>
					</Form.Select>
					<Form.Label className="mt-2">Leave this profile from</Form.Label>
					<Form.Select
						value={profile.tournamentExitWebConfigOnly ? 1 : 0}
						onChange={(e) =>
							setTournament(profileIndex, {
								tournamentExitWebConfigOnly: e.target.value === '1',
							})
						}
					>
						<option value={0}>Profile picker, with a confirm on screen</option>
						<option value={1}>Web-config only</option>
					</Form.Select>
				</>
			)}
		</div>
	);
});

const SOCD_MODES = [
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.up-priority', value: 0 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.neutral', value: 1 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.last-win', value: 2 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.first-win', value: 3 },
	{ labelKey: 'SettingsPage:socd-cleaning-mode-options.off', value: 4 },
];

const ADVANCED_SOCD_PIN_ACTIONS = [
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_1,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_2,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_3,
	BUTTON_ACTIONS.SUSTAIN_SOCD_MODE_ADVANCED_4,
] as PinActionValues[];

const getAdvancedSOCDPinSlot = (action: PinActionValues) =>
	ADVANCED_SOCD_SLOTS[ADVANCED_SOCD_PIN_ACTIONS.indexOf(action)];

const ProfileSOCDMode = memo(function ProfileSOCDMode({
	profileIndex,
	gamepadOptions,
}: {
	profileIndex: number;
	gamepadOptions: Record<string, any>;
}) {
	const { t } = useTranslation('');
	const setProfileSOCDMode = useProfilesStore(
		(state) => state.setProfileSOCDMode,
	);
	const socdModeOverride = useProfilesStore(
		(state) => state.profiles[profileIndex].socdModeOverride,
	);
	const socdMode = useProfilesStore(
		(state) => state.profiles[profileIndex].socdMode,
	);
	const advancedSlots = ADVANCED_SOCD_SLOTS.filter(
		(slot) =>
			getEnabledAdvancedSOCDSlots(gamepadOptions).includes(slot) ||
			(socdModeOverride && socdMode === slot.value),
	);

	return (
		<div className="mt-3">
			<Form.Label>{t('PinMapping:profile-socd-mode-label')}</Form.Label>
			<Form.Select
				value={socdModeOverride ? socdMode : -1}
				onChange={(e) =>
					setProfileSOCDMode(profileIndex, Number(e.target.value))
				}
			>
				<option value={-1}>{t('PinMapping:profile-socd-mode-global')}</option>
				{SOCD_MODES.map(({ labelKey, value }) => (
					<option key={value} value={value}>
						{t(labelKey)}
					</option>
				))}
				{advancedSlots.map((slot) => (
					<option key={slot.value} value={slot.value}>
						{getAdvancedSOCDLabel(gamepadOptions, slot)}
					</option>
				))}
			</Form.Select>
			<Form.Text muted>
				{t('PinMapping:profile-socd-mode-description')}
			</Form.Text>
		</div>
	);
});

const PinSelectList = memo(function PinSelectList({
	profileIndex,
	gamepadOptions,
}: {
	profileIndex: number;
	gamepadOptions: Record<string, any>;
}) {
	const setProfilePin = useProfilesStore((state) => state.setProfilePin);
	const { activateLedsOnId, turnOffLedTestModes } = useLedsPreview();
	const togglePinInverted = useProfilesStore(
		(state) => state.togglePinInverted,
	);
	const pins = useProfilesStore(
		useShallow((state) => getProfilePins(state.profiles[profileIndex])),
	);
	const pinInversionEnabled = useProfilesStore(
		(state) => state.profiles[profileIndex].pinInversionEnabled,
	);
	const invertedPins = useProfilesStore(
		(state) => state.profiles[profileIndex].invertedPins,
	);
	const { t } = useTranslation('');
	const { buttonLabels } = useContext(AppContext);
	const { buttonLabelType, swapTpShareLabels } = buttonLabels;
	const CURRENT_BUTTONS = getButtonLabels(buttonLabelType, swapTpShareLabels);
	const buttonNames = omit(CURRENT_BUTTONS, ['label', 'value']);

	const onChange = useCallback(
		(pin: string) =>
			(selected: MultiValue<OptionType> | SingleValue<OptionType>) => {
				// Handle clearing
				if (!selected || (Array.isArray(selected) && !selected.length)) {
					setProfilePin(profileIndex, pin, {
						action: BUTTON_ACTIONS.NONE,
						customButtonMask: 0,
						customDpadMask: 0,
					});
				} else if (Array.isArray(selected) && selected.length > 1) {
					const lastSelected = selected[selected.length - 1];
					// Revert to single option if choosing action type
					if (lastSelected.type === 'action') {
						setProfilePin(profileIndex, pin, {
							action: lastSelected.value,
							customButtonMask: 0,
							customDpadMask: 0,
						});
					} else {
						setProfilePin(
							profileIndex,
							pin,
							selected.reduce(
								(masks, option) => ({
									...masks,
									customButtonMask:
										option.type === 'customButtonMask'
											? masks.customButtonMask ^ option.customButtonMask
											: masks.customButtonMask,
									customDpadMask:
										option.type === 'customDpadMask'
											? masks.customDpadMask ^ option.customDpadMask
											: masks.customDpadMask,
								}),
								{
									action: BUTTON_ACTIONS.CUSTOM_BUTTON_COMBO,
									customButtonMask: 0,
									customDpadMask: 0,
								},
							),
						);
					}
				} else {
					setProfilePin(profileIndex, pin, {
						action: selected[0].value,
						customButtonMask: 0,
						customDpadMask: 0,
					});
				}
			},
		[],
	);

	const enabledAdvancedSlots = getEnabledAdvancedSOCDSlots(gamepadOptions);
	const selectableOptions = groupedOptions.map((group) => ({
		...group,
		options: group.options.filter(
			({ value }) =>
				!getAdvancedSOCDPinSlot(value) ||
				enabledAdvancedSlots.includes(getAdvancedSOCDPinSlot(value)),
		),
	}));

	const getOptionLabel = useCallback(
		(option: OptionType) => {
			const advancedSlot = getAdvancedSOCDPinSlot(option.value);
			if (advancedSlot)
				return t('SettingsPage:advanced-socd-action-label', {
					name: getAdvancedSOCDLabel(gamepadOptions, advancedSlot),
				});
			const labelKey = option.label?.split('BUTTON_PRESS_')?.pop();
			// Need to fallback as some button actions are not part of button names
			return (
				(labelKey && buttonNames[labelKey]) ||
				t(`Proto:GpioAction.${option.label}`)
			);
		},
		[buttonNames, gamepadOptions],
	);

	return (
		<div
			className="pin-grid gap-3 mt-2"
			style={{ '--pin-count': Object.entries(pins).length > 32 ? 12 : 15 }}
		>
			{Object.entries(pins).map(([pin, pinData], index) => (
				<div key={`select-${index}`} className="d-flex align-items-center">
					<div
						className="d-flex flex-shrink-0 align-items-center gap-1"
						style={{ width: pinInversionEnabled ? '4.5rem' : '3.5rem' }}
					>
						{pinInversionEnabled && (
							<FormCheck
								className="mb-0"
								id={`invert-${profileIndex}-${pin}`}
								aria-label={t('PinMapping:pin-invert-label', { pin: index })}
								title={t('PinMapping:pin-invert-label', { pin: index })}
								checked={invertedPins?.includes(index) ?? false}
								disabled={isDisabled(pinData.action)}
								onChange={() => togglePinInverted(profileIndex, index)}
							/>
						)}
						<label>GP{index}</label>
					</div>
					<CustomSelect
						isClearable
						isMulti={!isDisabled(pinData.action)}
						options={selectableOptions}
						isDisabled={isDisabled(pinData.action)}
						getOptionLabel={getOptionLabel}
						onChange={onChange(pin)}
						value={getMultiValue(pinData)}
						onFocus={() => activateLedsOnId(index)}
						onBlur={turnOffLedTestModes}
					/>
				</div>
			))}
		</div>
	);
});

const PinSection = memo(function PinSection({
	profileIndex,
}: {
	profileIndex: number;
}) {
	const { t } = useTranslation('');
	const copyBaseProfile = useProfilesStore((state) => state.copyBaseProfile);
	const setProfilePin = useProfilesStore((state) => state.setProfilePin);
	const saveProfiles = useProfilesStore((state) => state.saveProfiles);
	const removeProfile = useProfilesStore((state) => state.removeProfile);
	const cloneProfile = useProfilesStore((state) => state.cloneProfile);
	const profileId = useProfilesStore(
		(state) => state.profiles[profileIndex]?.id,
	);
	const setPinInversionEnabled = useProfilesStore(
		(state) => state.setPinInversionEnabled,
	);
	const pinInversionEnabled = useProfilesStore(
		(state) => state.profiles[profileIndex].pinInversionEnabled,
	);
	const profileLabel =
		useProfilesStore((state) => state.profiles[profileIndex].profileLabel) ||
		t('PinMapping:profile-label-default', {
			profileNumber: profileIndex + 1,
		});

	const [activeProfile, setActiveProfile] = useState(0);
	const [gamepadOptions, setGamepadOptions] = useState({});

	const { updateUsedPins, buttonLabels, setLoading } = useContext(AppContext);
	const { buttonLabelType, swapTpShareLabels } = buttonLabels;
	const CURRENT_BUTTONS = getButtonLabels(buttonLabelType, swapTpShareLabels);
	const buttonNames = omit(CURRENT_BUTTONS, ['label', 'value']);

	const [saveMessage, setSaveMessage] = useState('');
	const overLimit = useProfilesStore(
		(state) =>
			state.totalSectors > 0 &&
			previewProfileSectors(state) > state.totalSectors,
	);

	const handleSubmit = useCallback(async (e: FormEvent<HTMLFormElement>) => {
		e.preventDefault();
		e.stopPropagation();
		try {
			await saveProfiles();
			updateUsedPins();
			setSaveMessage(t('Common:saved-success-message'));
		} catch (error) {
			const message = error instanceof Error ? error.message : '';
			setSaveMessage(
				message.startsWith('Not enough')
					? message
					: t('Common:saved-error-message'),
			);
		}
	}, []);

	useEffect(() => {
		async function getActiveProfile() {
			const options = await WebApi.getGamepadOptions(setLoading);
			const ids = useProfilesStore.getState().profiles.map((p) => p.id);
			const index = ids.indexOf(options.profileNumber);
			setActiveProfile(index >= 0 ? index : options.profileNumber - 1);
			setGamepadOptions(options);
		}
		getActiveProfile();
	}, []);

	return (
		<>
			<div className="alert alert-warning">
				<Trans ns="PinMapping" i18nKey="alert-text">
					Mapping buttons to pins that aren&apos;t connected or available can
					leave the device in non-functional state. To clear the invalid
					configuration go to the{' '}
					<NavLink to="/reset-settings">Reset Settings</NavLink> page.
				</Trans>
				<br />
				<br />
				{t(`PinMapping:profile-pins-warning`)}
			</div>
			<Section
				title={t('PinMapping:profile-pin-mapping-title', {
					profileLabel,
				})}
			>
				<Form onSubmit={handleSubmit}>
					<Row>
						<Col md={7}>
							<ProfileLabel profileIndex={profileIndex} />
							<ProfileSOCDMode
								profileIndex={profileIndex}
								gamepadOptions={gamepadOptions}
							/>
							{profileIndex > 0 && (
								<TournamentSettings profileIndex={profileIndex} />
							)}
						</Col>
						<Col className="order-first order-md-last">
							<div className="d-flex gap-2 justify-content-end mb-2">
								<Button
									variant="secondary"
									size="sm"
									disabled={!profileId}
									title={profileId ? '' : 'Save first'}
									onClick={async () => {
										try {
											await cloneProfile(
												profileIndex,
												`${profileLabel} copy`.slice(0, 32),
											);
											setSaveMessage('Profile copied (pins and macros).');
										} catch (error) {
											setSaveMessage(String(error));
										}
									}}
								>
									Clone
								</Button>
								{profileIndex > 0 && (
									<Button
										variant="danger"
										size="sm"
										disabled={profileIndex === activeProfile}
										title={
											profileIndex === activeProfile
												? 'Switch to another profile first'
												: ''
										}
										onClick={() => {
											if (
												window.confirm(
													`Delete "${profileLabel}" and its macros? This happens when you press Save.`,
												)
											)
												removeProfile(profileIndex);
										}}
									>
										Delete
									</Button>
								)}
							</div>
							<FormCheck
								type="switch"
								reverse
								id={`pin-inversion-${profileIndex}`}
								checked={pinInversionEnabled ?? false}
								onChange={(e) =>
									setPinInversionEnabled(profileIndex, e.target.checked)
								}
								label={
									<OverlayTrigger
										overlay={
											<Tooltip>{t('PinMapping:pin-inversion-tooltip')}</Tooltip>
										}
									>
										<div className="d-flex gap-1">
											<label>{t('PinMapping:pin-inversion-label')}</label>
											<InfoCircle />
										</div>
									</OverlayTrigger>
								}
							/>
						</Col>
					</Row>
					<hr />

					<PinSelectList
						profileIndex={profileIndex}
						gamepadOptions={gamepadOptions}
					/>
					<div className="d-flex gap-3 my-3">
						<CaptureButton
							labels={Object.values(buttonNames)}
							onChange={(label, pin) =>
								setProfilePin(
									profileIndex,
									// Convert the captured pin number to setPinMappings format
									pin < 10 ? `pin0${pin}` : `pin${pin}`,
									{
										// Maps current mode buttons to actions
										action:
											BUTTON_ACTIONS[
												`BUTTON_PRESS_${invert(buttonNames)[
													label
												].toUpperCase()}` as PinActionKeys
											],
										customButtonMask: 0,
										customDpadMask: 0,
									},
								)
							}
						/>
						<DeviceDefaultsButton profileIndex={profileIndex} />
						{profileIndex > 0 && (
							<Button onClick={() => copyBaseProfile(profileIndex)}>
								{t(`PinMapping:profile-copy-base`)}
							</Button>
						)}
						<Button type="submit" disabled={overLimit}>
							{t('Common:button-save-label')}
						</Button>
					</div>
					{overLimit && (
						<Alert variant="danger">
							Not enough profile storage for these changes. Remove a profile
							(or some macros) before saving.
						</Alert>
					)}
					{saveMessage && <Alert variant="info">{saveMessage}</Alert>}
				</Form>
			</Section>
		</>
	);
});

export default function PinMapping() {
	const [activeTab, setActiveTab] = useRememberedTab(
		'pinMappingTabs',
		'profile-0',
	);
	const fetchProfiles = useProfilesStore((state) => state.fetchProfiles);
	const addProfile = useProfilesStore((state) => state.addProfile);
	const profiles = useProfilesStore((state) => state.profiles);
	const loadingProfiles = useProfilesStore((state) => state.loadingProfiles);
	const freeSectors = useProfilesStore((state) => state.freeSectors);
	const totalSectors = useProfilesStore((state) => state.totalSectors);
	const previewSectors = useProfilesStore(previewProfileSectors);

	const [pressedPin, setPressedPin] = useState<number | null>(null);
	const { t } = useTranslation('');

	useEffect(() => {
		fetchProfiles();
	}, []);

	return (
		<Tab.Container activeKey={activeTab} onSelect={setActiveTab}>
			<Row>
				<Col md={3}>
					{loadingProfiles && (
						<div className="d-flex justify-content-center">
							<span className="spinner-border"></span>
						</div>
					)}
					<Nav variant="pills" className="flex-column">
						{profiles.map(({ profileLabel, tournament }, index) => (
							<Nav.Item key={`profile-${index}`}>
								<Nav.Link eventKey={`profile-${index}`}>
									{profileLabel ||
										t('PinMapping:profile-label-default', {
											profileNumber: index + 1,
										})}

									{!!tournament && (
										<span className="badge bg-primary ms-2">TOURNAMENT</span>
									)}
								</Nav.Link>
							</Nav.Item>
						))}
						{totalSectors > 0 && (
							<div className="small text-muted mt-2">
								Profile storage: {previewSectors} of {totalSectors} blocks
								{previewSectors !== totalSectors - freeSectors
									? ' after saving'
									: ' used'}
							</div>
						)}
						{profiles.length < MAX_PROFILES &&
							previewSectors < totalSectors && (
							<Button
								type="button"
								className="mt-1"
								variant="outline"
								onClick={addProfile}
							>
								{t('PinMapping:profile-add-button')}
							</Button>
						)}
					</Nav>
					<hr />
					<p className="text-center">{t('PinMapping:sub-header-text')}</p>
					<div className="d-flex justify-content-center pb-3">
						<CaptureButton
							buttonLabel={t('PinMapping:pin-viewer')}
							labels={['']}
							onChange={(_, pin) => setPressedPin(pin)}
						/>
					</div>
					{pressedPin !== null && (
						<div className="alert alert-info mt-3">
							<strong>{t('PinMapping:pin-pressed', { pressedPin })}</strong>
						</div>
					)}
				</Col>
				<Col md={9}>
					<Tab.Content>
						{profiles.map((_, index) => (
							<Tab.Pane key={`profile-${index}`} eventKey={`profile-${index}`}>
								<PinSection profileIndex={index} />
							</Tab.Pane>
						))}
					</Tab.Content>
				</Col>
			</Row>
		</Tab.Container>
	);
}
