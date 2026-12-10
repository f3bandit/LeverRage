import { useEffect, useState } from 'react';
import { Button, Modal } from 'react-bootstrap';
import { useLocation, useNavigate } from 'react-router-dom';

const baseUrl = import.meta.env.VITE_API_URL || '';
const DISMISS_KEY = 'gp2040-device-prompt-dismissed';

const dismissed = () => {
	try {
		return window.localStorage.getItem(DISMISS_KEY) === '1';
	} catch {
		return false;
	}
};

// Asked once on a controller that has no device picked yet
export default function DevicePrompt() {
	const [show, setShow] = useState(false);
	const navigate = useNavigate();
	const location = useLocation();

	useEffect(() => {
		if (dismissed() || location.pathname === '/settings') return;
		fetch(`${baseUrl}/api/getDevice`)
			.then((res) => res.json())
			.then((device) => setShow(device && device.set === false))
			.catch(() => {});
	}, []);

	const close = () => {
		try {
			window.localStorage.setItem(DISMISS_KEY, '1');
		} catch {
			// storage unavailable: it will ask again next time
		}
		setShow(false);
	};

	return (
		<Modal show={show} onHide={close}>
			<Modal.Header closeButton>
				<Modal.Title>Which device is this?</Modal.Title>
			</Modal.Header>
			<Modal.Body>
				Pick your controller in Settings &gt; Your device. Button mapping, the
				screen layouts and the LED positions all follow it.
			</Modal.Body>
			<Modal.Footer>
				<Button variant="secondary" onClick={close}>
					Later
				</Button>
				<Button
					onClick={() => {
						close();
						navigate('/settings');
					}}
				>
					Pick my device
				</Button>
			</Modal.Footer>
		</Modal>
	);
}
