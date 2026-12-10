import { useContext, useEffect, useMemo, useRef, useState } from 'react';
import { Alert, Button, Col, Form, Modal, Row } from 'react-bootstrap';

import { AppContext } from '../Contexts/AppContext';
import { getButtonLabels } from '../Data/Buttons';
import WebApi from '../Services/WebApi';

import Section from './Section';

const baseUrl = import.meta.env.VITE_API_URL || '';

// GpioAction -> [label key, screen element type, mask] for the buttons we ask the user to press
const ACTION_INFO = {
	1: ['Up', 3, 1 << 0],
	2: ['Down', 3, 1 << 1],
	3: ['Left', 3, 1 << 2],
	4: ['Right', 3, 1 << 3],
	5: ['B1', 2, 1 << 0],
	6: ['B2', 2, 1 << 1],
	7: ['B3', 2, 1 << 2],
	8: ['B4', 2, 1 << 3],
	9: ['L1', 2, 1 << 4],
	10: ['R1', 2, 1 << 5],
};
const CHECK_ORDER = [5, 8, 1, 10, 6, 3];
const NONE = -10;
const CUSTOM = 'custom';

// GpioAction -> [screen element type, mask]: a custom device's layout lights up by what a
// button does, not by which pin it's wired to, so it fits any wiring
const ACTION_ELEMENT = {
	1: [3, 1 << 0], 2: [3, 1 << 1], 3: [3, 1 << 2], 4: [3, 1 << 3],
	5: [2, 1 << 0], 6: [2, 1 << 1], 7: [2, 1 << 2], 8: [2, 1 << 3],
	9: [2, 1 << 4], 10: [2, 1 << 5], 11: [2, 1 << 6], 12: [2, 1 << 7],
	13: [2, 1 << 8], 14: [2, 1 << 9], 15: [2, 1 << 12], 16: [2, 1 << 13],
	17: [2, 1 << 10], 18: [2, 1 << 11],
};

// another device's layout turned into a wiring-free one
const toCustomLayout = (device, layout = []) =>
	layout.flatMap((e) => {
		if (e[0] !== 4 && e[0] !== 9) return [e];
		const action = device.pins?.[`pin${String(e[7]).padStart(2, '0')}`];
		const target = ACTION_ELEMENT[action];
		if (!target) return [];
		const copy = [...e];
		copy[0] = target[0];
		copy[7] = target[1];
		return [copy];
	});

const pinNumber = (key) => parseInt(key.replace('pin', ''), 10);

const getJson = async (path) => (await fetch(`${baseUrl}${path}`)).json();

// [type, x1, y1, x2, y2, stroke, fill, value, shape, angleStart, angleEnd, closed]
const layoutText = (layout = []) => layout.map((e) => e.join(',')).join(';');

const CUSTOM_DEFINED_A = 42;
const CUSTOM_DEFINED_B = 48;
// the custom layout editor's stored form: 12 bytes per element, base64 (same as the firmware)
const customLayoutBase64 = (layout = []) => {
	const bytes = [];
	layout.slice(0, 24).forEach((e) => {
		const [type, x1, y1, x2, y2, stroke, fill, value, shape, aStart, aEnd, closed] = e;
		bytes.push(
			type & 0xff, x1 & 0xff, y1 & 0xff, x2 & 0xff, y2 & 0xff,
			(stroke & 1) | ((fill & 3) << 1) | ((shape & 7) << 3) | ((closed & 1) << 6),
			value & 0xff, (value >> 8) & 0xff,
			aStart & 0xff, (aStart >> 8) & 0xff,
			aEnd & 0xff, (aEnd >> 8) & 0xff,
		);
	});
	return btoa(String.fromCharCode(...bytes));
};

const postJson = async (path, body) =>
	(
		await fetch(`${baseUrl}${path}`, {
			method: 'POST',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(body),
		})
	).json();

const pickCheckPins = (device) => {
	const byAction = {};
	Object.entries(device.pins || {}).forEach(([key, action]) => {
		if (ACTION_INFO[action] && byAction[action] === undefined)
			byAction[action] = pinNumber(key);
	});
	return CHECK_ORDER.filter((a) => byAction[a] !== undefined)
		.slice(0, 4)
		.map((action) => ({ action, pin: byAction[action] }));
};

// The device's own screen layout, with the button to press lit up
const DevicePreview = ({ device, highlight }) => {
	const elements = [...(device.layoutA || []), ...(device.layoutB || [])];
	if (!elements.length) return null;
	const info = highlight ? ACTION_INFO[highlight.action] : null;
	const isLit = (e) => {
		if (!highlight) return false;
		if (e[0] === 4 || e[0] === 9) return e[7] === highlight.pin;
		return info && e[0] === info[1] && e[7] === info[2];
	};
	return (
		<svg
			viewBox="0 0 128 64"
			className="w-100 border rounded mb-2"
			style={{ maxWidth: 384, background: '#0e0e10' }}
		>
			{elements
				.filter((e) => [2, 3, 4, 9].includes(e[0]))
				.map((e, i) => {
					const lit = isLit(e);
					const props = {
						key: i,
						fill: lit ? '#ffb347' : 'none',
						stroke: lit ? '#ffb347' : '#8d8a85',
						strokeWidth: 0.6,
					};
					if (e[8] === 0)
						return <ellipse cx={e[1]} cy={e[2]} rx={e[3]} ry={e[4]} {...props} />;
					if (e[8] === 1 && e[3] > e[1] && e[4] > e[2])
						return (
							<rect
								x={e[1]}
								y={e[2]}
								width={e[3] - e[1]}
								height={e[4] - e[2]}
								{...props}
							/>
						);
					return <circle cx={e[1]} cy={e[2]} r={4} {...props} />;
				})}
		</svg>
	);
};

export default function DeviceSection() {
	const { buttonLabels } = useContext(AppContext);
	const names = getButtonLabels(
		buttonLabels?.buttonLabelType,
		buttonLabels?.swapTpShareLabels,
	);

	const [devices, setDevices] = useState([]);
	const [current, setCurrent] = useState(null);
	const [selected, setSelected] = useState('');
	const [showApply, setShowApply] = useState(false);
	const [step, setStep] = useState('changes'); // changes | backup | verify | apply | done
	const [backedUp, setBackedUp] = useState(false);
	const [checkIndex, setCheckIndex] = useState(0);
	const [checkResults, setCheckResults] = useState([]);
	const [log, setLog] = useState([]);
	const [busy, setBusy] = useState(false);
	const [customName, setCustomName] = useState('');
	const [customBase, setCustomBase] = useState('');
	const [customMessage, setCustomMessage] = useState('');
	const [builtIn, setBuiltIn] = useState({ left: {}, right: {} });
	const [halves, setHalves] = useState({ left: '', right: '' });
	const [builtInLayout, setBuiltInLayout] = useState(null);
	const [unified, setUnified] = useState(false);
	const [fresh, setFresh] = useState(false);
	const polling = useRef(null);

	useEffect(() => {
		(async () => {
			const [{ default: list }, firmware, device, boardDefaults, defs] = await Promise.all([
				import('../Data/Devices.json'),
				getJson('/api/getFirmwareVersion').catch(() => ({})),
				getJson('/api/getDevice').catch(() => null),
				getJson('/api/getBoardDefaults').catch(() => ({})),
				WebApi.getButtonLayoutDefs().catch(() => null),
			]);
			// one firmware per chip: picking a device can start fresh from its own settings
			setUnified(!!boardDefaults?.unified);
			setFresh(!!boardDefaults?.unified && !boardDefaults?.set);
			// built-in layouts (not the board-defined or custom ones) as custom starting layouts
			const keep = (map = {}, skip) =>
				Object.fromEntries(Object.entries(map).filter(([, id]) => !skip.includes(id)));
			setBuiltIn({
				left: keep(defs?.buttonLayout, [27, 34, 35, 36, 37, 38, 39, 40, 41, CUSTOM_DEFINED_A]),
				right: keep(defs?.buttonLayoutRight, [31, 40, 41, 42, 43, 44, 45, 46, 47, CUSTOM_DEFINED_B]),
			});
			const arch = String(firmware?.boardArchitecture || '').toLowerCase();
			// one firmware per chip: only devices with this firmware's chip
			const fits = list.filter((d) => !arch || !d.arch || arch.includes(d.arch));
			setDevices(fits.length ? fits : list);
			setCurrent(device);
			setSelected(device?.id || '');
			if (device?.id === CUSTOM) setCustomName(device.label || '');
		})();
		return () => clearInterval(polling.current);
	}, []);

	const device = useMemo(
		() => devices.find((d) => d.id === selected),
		[devices, selected],
	);
	const checks = useMemo(() => (device ? pickCheckPins(device) : []), [device]);
	const labelOf = (d) => (d?.label || '').replace('|', ' ');
	const withLayouts = useMemo(
		() => devices.filter((d) => d.layoutA?.length || d.layoutB?.length),
		[devices],
	);
	const baseDevice = customBase.startsWith('dev:')
		? devices.find((d) => d.id === customBase.slice(4))
		: null;

	// the built-in pair to start from
	useEffect(() => {
		if (customBase !== 'builtin' || halves.left === '' || halves.right === '') {
			setBuiltInLayout(null);
			return;
		}
		postJson('/api/getLayoutElements', {
			left: Number(halves.left),
			right: Number(halves.right),
		})
			.then((r) => setBuiltInLayout(r?.error ? null : r))
			.catch(() => setBuiltInLayout(null));
	}, [customBase, halves]);

	// the starting layout, wiring-free (lights up by what a button does)
	const startLayout = baseDevice
		? {
				layoutA: toCustomLayout(baseDevice, baseDevice.layoutA),
				layoutB: toCustomLayout(baseDevice, baseDevice.layoutB),
			}
		: builtInLayout;

	// a hand-wired build: its own name, and a starting layout from any device or a built-in
	// one, copied into the custom layout editor (or blank, to draw it there). Pins and LEDs
	// stay on their own pages.
	const saveCustom = async () => {
		const name = customName.trim();
		if (!name) {
			setCustomMessage('Give your device a name first.');
			return;
		}
		setBusy(true);
		setCustomMessage('');
		try {
			const display = await WebApi.getDisplayOptions();
			const next = {
				...display,
				buttonLayout: CUSTOM_DEFINED_A,
				buttonLayoutRight: CUSTOM_DEFINED_B,
			};
			if (startLayout) {
				next.customLayoutA = customLayoutBase64(startLayout.layoutA);
				next.customLayoutB = customLayoutBase64(startLayout.layoutB);
			}
			if (!(await WebApi.setDisplayOptions(next, false)))
				throw new Error('the screen layout was not stored');
			const result = await postJson('/api/setDevice', {
				id: CUSTOM,
				label: name,
				layoutA: '',
				layoutB: '',
			});
			if (!result?.success) throw new Error(result?.error || 'not stored');
			setCurrent(await getJson('/api/getDevice'));
			setCustomMessage(
				'Saved. Fine-tune the layout in Display Configuration (custom layout editor) and set your pins in Pin Mapping. Reboot to see it on the screen.',
			);
			window.dispatchEvent(new Event('gp2040:memory-refresh'));
		} catch (e) {
			setCustomMessage(`Couldn't save: ${e?.message || e}`);
		}
		setBusy(false);
	};

	const openApply = () => {
		setStep('changes');
		setBackedUp(false);
		setCheckIndex(0);
		setCheckResults([]);
		setLog([]);
		setShowApply(true);
	};

	const closeApply = () => {
		clearInterval(polling.current);
		setShowApply(false);
	};

	// everything the apply step changes, saved to a file first
	const downloadBackup = async () => {
		setBusy(true);
		try {
			const backup = {
				saved: new Date().toISOString(),
				device: await getJson('/api/getDevice'),
				baseProfile: await WebApi.getLibraryProfile(1),
				lights: await WebApi.getLightsDataOptions(),
				ledOptions: await getJson('/api/getLedOptions'),
				peripheralOptions: await getJson('/api/getPeripheralOptions'),
				displayOptions: await getJson('/api/getDisplayOptions'),
			};
			const blob = new Blob([JSON.stringify(backup, null, 2)], {
				type: 'application/json',
			});
			const a = document.createElement('a');
			a.href = URL.createObjectURL(blob);
			a.download = `gp2040-device-backup-${Date.now()}.json`;
			a.click();
			URL.revokeObjectURL(a.href);
			setBackedUp(true);
		} finally {
			setBusy(false);
		}
	};

	// light pin read every 250 ms: never blocks the controller
	const startCheck = (index) => {
		clearInterval(polling.current);
		setCheckIndex(index);
		if (index >= checks.length) return;
		const expected = checks[index].pin;
		let wrongSince = 0;
		let idle = null; // pins that read pressed with nothing held: ignored
		polling.current = setInterval(async () => {
			try {
				const { pressed: raw } = await getJson('/api/getPinState');
				if (idle === null) {
					idle = raw & ~(1 << expected);
					return;
				}
				const pressed = raw & ~idle;
				if (pressed & (1 << expected)) {
					clearInterval(polling.current);
					setCheckResults((r) => [...r, { ...checks[index], ok: true }]);
					setTimeout(() => startCheck(index + 1), 600);
				} else if (pressed) {
					wrongSince = wrongSince || Date.now();
					if (Date.now() - wrongSince > 1500) {
						clearInterval(polling.current);
						const got = [...Array(30).keys()].filter((p) => pressed & (1 << p));
						setCheckResults((r) => [...r, { ...checks[index], ok: false, got }]);
						setTimeout(() => startCheck(index + 1), 600);
					}
				} else wrongSince = 0;
			} catch {
				// controller busy: try again on the next tick
			}
		}, 250);
	};

	const checkDone = checkIndex >= checks.length && checkResults.length >= checks.length;
	const checkFailed = checkResults.some((r) => !r.ok);

	const apply = async () => {
		setBusy(true);
		setStep('apply');
		const out = [];
		const note = (text, ok = true) => {
			out.push({ text, ok });
			setLog([...out]);
		};
		try {
			if (unified && fresh) {
				const stored = await postJson('/api/setDevice', {
					id: device.id,
					label: device.label,
					layoutA: layoutText(device.layoutA),
					layoutB: layoutText(device.layoutB),
				});
				note('Screen button layouts and device name stored', !!stored?.success);
				const result = await postJson('/api/setBoardDefaults', {
					...(device.defaults || {}),
					reset: true,
				});
				note(
					`${labelOf(device)} settings stored; the controller restarts with them`,
					!!result?.success,
				);
				if (result?.success) {
					// back in web-config after the restart
					let back = false;
					for (let i = 0; i < 30 && !back; i++) {
						await new Promise((r) => setTimeout(r, 1000));
						back = await getJson('/api/getDevice').then(() => true, () => false);
					}
					note(back ? 'Restarted' : 'Still restarting: reload this page in a moment', back);
					if (back) setCurrent(await getJson('/api/getDevice'));
				}
				setBusy(false);
				setStep('done');
				return;
			}
			if (device.ledPin !== undefined && device.ledPin !== null) {
				const led = await getJson('/api/getLedOptions');
				const ok = await WebApi.setLedOptions({ ...led, dataPin: device.ledPin });
				note(`LED data pin set to GPIO ${device.ledPin}`, ok === true);
			}
			if (device.i2c && device.i2c.sda >= 0 && device.i2c.scl >= 0) {
				const peripheral = await WebApi.getPeripheralOptions(() => {});
				const block = `i2c${device.i2c.block}`;
				const next = {
					...peripheral,
					peripheral: {
						...peripheral.peripheral,
						[block]: {
							...(peripheral.peripheral?.[block] || {}),
							enabled: 1,
							sda: device.i2c.sda,
							scl: device.i2c.scl,
						},
					},
				};
				const ok = await WebApi.setPeripheralOptions(next);
				note(`Screen I2C${device.i2c.block} on GPIO ${device.i2c.sda}/${device.i2c.scl}`, ok);
			}

			const base = await WebApi.getLibraryProfile(1);
			const pins = {};
			for (let p = 0; p < 30; p++) {
				const key = `pin${String(p).padStart(2, '0')}`;
				const action = device.pins?.[key];
				pins[key] = {
					action: action === undefined ? NONE : action,
					customButtonMask: 0,
					customDpadMask: 0,
				};
			}
			const pinResult = await WebApi.setLibraryProfile({
				...base,
				...pins,
				id: 1,
			});
			note('Base profile buttons set to this device', !pinResult?.error);

			if (device.lights?.length) {
				const r = await WebApi.setLightsDataOptions({
					LightData: { Lights: device.lights },
				});
				note(`LED button positions (${device.lights.length} lights)`, !r?.data?.error);
			}

			const deviceResponse = await fetch(`${baseUrl}/api/setDevice`, {
					method: 'POST',
					headers: { 'Content-Type': 'application/json' },
					body: JSON.stringify({
						id: device.id,
						label: device.label,
						layoutA: layoutText(device.layoutA),
						layoutB: layoutText(device.layoutB),
						useBoardLayout: true,
					}),
				});
			const stored = await deviceResponse.json();
			note('Screen button layouts and device name stored', !!stored?.success);
			// kept for a later "start fresh"; on one-firmware-per-chip builds these are the
			// settings a reset starts from
			const defaults = await postJson('/api/setBoardDefaults', {
				...(device.defaults || {}),
				reset: false,
			});
			note('Device first-boot settings stored', !!defaults?.success);
			setCurrent(await getJson('/api/getDevice'));
			window.dispatchEvent(new Event('gp2040:memory-refresh'));
		} catch (e) {
			note(`Stopped: ${e?.message || e}`, false);
		}
		setBusy(false);
		setStep('done');
	};

	const pinChanges = device
		? Object.values(device.pins || {}).filter((a) => a > 0).length
		: 0;

	return (
		<Section title="Your device">
			{current && !current.set && (
				<Alert variant="warning">
					Pick the device this controller is. Its buttons, screen layouts and
					LED positions come from this choice.
				</Alert>
			)}
			<Row className="mb-2 align-items-end">
				<Col sm={6}>
					<Form.Label>Device</Form.Label>
					<Form.Select
						value={selected}
						onChange={(e) => setSelected(e.target.value)}
					>
						<option value={CUSTOM}>
							{current?.id === CUSTOM
								? `Custom: ${current.label}`
								: 'Custom (hand-wired)...'}
						</option>
						{selected !== CUSTOM && !devices.some((d) => d.id === selected) && (
							<option value={selected}>{labelOf(current) || selected}</option>
						)}
						{devices.map((d) => (
							<option key={d.id} value={d.id}>
								{labelOf(d)}
							</option>
						))}
					</Form.Select>
				</Col>
				<Col sm={6}>
					{selected !== CUSTOM && (
						<Button
							variant="primary"
							disabled={!device}
							onClick={openApply}
						>
							Apply this device...
						</Button>
					)}
				</Col>
			</Row>
			{selected === CUSTOM && (
				<div className="mb-3">
					<Row className="mb-2">
						<Col sm={6}>
							<Form.Label>Name</Form.Label>
							<Form.Control
								value={customName}
								maxLength={47}
								placeholder="e.g. My Hitbox"
								onChange={(e) => setCustomName(e.target.value)}
							/>
						</Col>
						<Col sm={6}>
							<Form.Label>Starting button layout</Form.Label>
							<Form.Select
								value={customBase}
								onChange={(e) => setCustomBase(e.target.value)}
							>
								<option value="">Blank: I'll draw it in the custom layout editor</option>
								<option value="builtin">Built-in layout (pick the left and right half)</option>
								<optgroup label="A device's layout">
									{withLayouts.map((d) => (
										<option key={d.id} value={`dev:${d.id}`}>
											{labelOf(d)}
										</option>
									))}
								</optgroup>
							</Form.Select>
						</Col>
					</Row>
					{customBase === 'builtin' && (
						<Row className="mb-2">
							{['left', 'right'].map((side) => (
								<Col sm={6} key={side}>
									<Form.Label>{side === 'left' ? 'Left half' : 'Right half'}</Form.Label>
									<Form.Select
										value={halves[side]}
										onChange={(e) => setHalves({ ...halves, [side]: e.target.value })}
									>
										<option value="">Pick one</option>
										{Object.entries(builtIn[side]).map(([label, id]) => (
											<option key={id} value={id}>
												{label}
											</option>
										))}
									</Form.Select>
								</Col>
							))}
						</Row>
					)}
					{startLayout && <DevicePreview device={startLayout} />}
					<Button onClick={saveCustom} disabled={busy}>
						Save custom device
					</Button>
					{customMessage && (
						<Alert variant="info" className="mt-2 mb-0">
							{customMessage}
						</Alert>
					)}
				</div>
			)}
			<div className="small text-muted">
				Currently: {labelOf(current) || 'unknown'}
				{current && !current.set ? ' (from the firmware build)' : ''}
			</div>

			<Modal show={showApply} onHide={busy ? undefined : closeApply} size="lg">
				<Modal.Header closeButton={!busy}>
					<Modal.Title>Apply {labelOf(device)}</Modal.Title>
				</Modal.Header>
				<Modal.Body>
					{device && step === 'changes' && (
						<>
							<p>This replaces these settings with the {labelOf(device)} defaults:</p>
							<ul>
								<li>Base profile buttons ({pinChanges} pins)</li>
								<li>
									Screen button layouts ({device.layoutA?.length || 0} left /{' '}
									{device.layoutB?.length || 0} right elements)
								</li>
								{device.lights?.length > 0 && (
									<li>LED button positions ({device.lights.length} lights)</li>
								)}
								{device.ledPin !== undefined && device.ledPin !== null && (
									<li>LED data pin: GPIO {device.ledPin}</li>
								)}
								{device.i2c && device.i2c.sda >= 0 && (
									<li>
										Screen I2C{device.i2c.block}: SDA GPIO {device.i2c.sda}, SCL GPIO{' '}
										{device.i2c.scl}
									</li>
								)}
							</ul>
							{unified && (
								<Form.Check
									type="switch"
									id="device-fresh"
									className="mb-2"
									label={`Start fresh with all of the ${labelOf(device)}'s own settings (input modes, hotkeys, display, LEDs, add-ons), like a new controller`}
									checked={fresh}
									onChange={(e) => setFresh(e.target.checked)}
								/>
							)}
							<p className="mb-0">
								Your other profiles and macros are not touched.
							</p>
						</>
					)}
					{step === 'backup' && (
						<>
							<p>
								Save a backup of the settings this will change, so you can
								put them back.
							</p>
							<Button onClick={downloadBackup} disabled={busy}>
								Download backup
							</Button>
							{backedUp && (
								<Alert variant="success" className="mt-3 mb-0">
									Backup saved.
								</Alert>
							)}
						</>
					)}
					{device && step === 'verify' && (
						<>
							<p>
								Check this really is a {labelOf(device)}: press and hold each
								lit button.
							</p>
							<DevicePreview
								device={device}
								highlight={checkDone ? null : checks[checkIndex]}
							/>
							{!checkDone && checks[checkIndex] && (
								<h5>
									Press and hold{' '}
									<span className="text-primary">
										{names[ACTION_INFO[checks[checkIndex].action][0]] ||
											ACTION_INFO[checks[checkIndex].action][0]}
									</span>{' '}
									({checkIndex + 1} of {checks.length})
								</h5>
							)}
							<ul className="list-unstyled mb-0">
								{checkResults.map((r, i) => (
									<li key={i} className={r.ok ? 'text-success' : 'text-danger'}>
										{names[ACTION_INFO[r.action][0]] || ACTION_INFO[r.action][0]}:{' '}
										{r.ok
											? 'matches'
											: r.got[0] === 'skipped'
												? 'not checked'
												: `expected GPIO ${r.pin}, got GPIO ${r.got.join(', ')}`}
									</li>
								))}
							</ul>
							{checkDone && checkFailed && (
								<Alert variant="danger" className="mt-3 mb-0">
									The buttons don't match this device's wiring. This is
									probably not a {labelOf(device)}: applying it will leave
									buttons that don't work.
								</Alert>
							)}
							{checkDone && !checkFailed && (
								<Alert variant="success" className="mt-3 mb-0">
									All buttons match.
								</Alert>
							)}
						</>
					)}
					{(step === 'apply' || step === 'done') && (
						<ul className="list-unstyled mb-0">
							{log.map((l, i) => (
								<li key={i} className={l.ok ? 'text-success' : 'text-danger'}>
									{l.ok ? 'Done: ' : 'Failed: '}
									{l.text}
								</li>
							))}
							{step === 'done' && !(unified && fresh) && (
								<li className="mt-3">
									Reboot the controller to use the new settings.
								</li>
							)}
						</ul>
					)}
				</Modal.Body>
				<Modal.Footer>
					{step === 'changes' && (
						<Button onClick={() => setStep('backup')}>Next</Button>
					)}
					{step === 'backup' && (
						<Button
							disabled={!backedUp}
							onClick={() => {
								setStep('verify');
								setCheckResults([]);
								startCheck(0);
							}}
						>
							Next
						</Button>
					)}
					{step === 'verify' && (
						<>
							{!checkDone && (
								<Button
									variant="secondary"
									onClick={() => {
										clearInterval(polling.current);
										setCheckIndex(checks.length);
										setCheckResults((r) => [
											...r,
											...checks.slice(r.length).map((c) => ({
												...c,
												ok: false,
												got: ['skipped'],
											})),
										]);
									}}
								>
									Skip check
								</Button>
							)}
							<Button
								variant={checkDone && !checkFailed ? 'primary' : 'danger'}
								disabled={!checkDone || busy}
								onClick={apply}
							>
								{checkFailed ? 'Apply anyway' : 'Apply'}
							</Button>
						</>
					)}
					{step === 'done' && (
						<>
							<Button variant="secondary" onClick={closeApply}>
								Close
							</Button>
							<Button
								onClick={() => {
									closeApply();
									WebApi.reboot(1);
								}}
							>
								Reboot
							</Button>
						</>
					)}
				</Modal.Footer>
			</Modal>
		</Section>
	);
}
