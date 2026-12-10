import { useEffect, useRef, useState } from 'react';
import { Button, Modal } from 'react-bootstrap';
import { useTranslation } from 'react-i18next';
import WebApi from '../Services/WebApi';

type CaptureButtonTypes = {
	labels: string[];
	onChange: (label: string, pin: number) => void;
	small?: boolean;
	buttonLabel?: string;
};

const POLL_MS = 100;

const lowestPin = (mask: number) => {
	for (let pin = 0; pin < 32; pin++) if (mask & (1 << pin)) return pin;
	return -1;
};

// Asks for one button at a time and reads which pin goes down. The controller is only
// asked "what is pressed right now" every 100 ms, so it keeps running the whole time.
const CaptureButton = ({
	labels,
	onChange,
	small = false,
	buttonLabel,
}: CaptureButtonTypes) => {
	const { t } = useTranslation('');
	const timer = useRef<ReturnType<typeof setInterval> | null>(null);
	const [showModal, setShowModal] = useState(false);
	const [labelIndex, setLabelIndex] = useState(0);

	const stopPolling = () => {
		if (timer.current) clearInterval(timer.current);
		timer.current = null;
	};

	useEffect(() => stopPolling, []);

	const close = () => {
		stopPolling();
		setShowModal(false);
		setLabelIndex(0);
	};

	const capture = (index: number) => {
		stopPolling();
		if (index >= labels.length) return close();
		setLabelIndex(index);
		setShowModal(true);

		let idle: number | null = null; // pins already low when this button was asked for
		let held = -1;
		let busy = false;
		timer.current = setInterval(async () => {
			if (busy) return;
			busy = true;
			try {
				const { pressed } = await WebApi.getPinState();
				if (idle === null) {
					idle = pressed;
				} else if (held < 0) {
					held = lowestPin(pressed & ~idle);
				} else if (!(pressed & (1 << held))) {
					// released: that pin is this button
					onChange(labels[index], held);
					capture(index + 1);
				}
			} catch {
				// controller busy: ask again on the next tick
			} finally {
				busy = false;
			}
		}, POLL_MS);
	};

	const currentLabel = labels[labelIndex] || '';
	const hasNext = Boolean(labels[labelIndex + 1]);

	return (
		<>
			<Modal centered show={showModal} onHide={close}>
				<Modal.Header closeButton>
					<Modal.Title className="me-auto">{`${t(
						'CaptureButton:capture-button-modal-title',
					)} ${currentLabel}`}</Modal.Title>
				</Modal.Header>
				<Modal.Body className="row">
					<span className="col-sm-10">
						{t('CaptureButton:capture-button-modal-content')}
					</span>
					<span className="col-sm-1">
						<span className="spinner-border" />
					</span>
				</Modal.Body>
				<Modal.Footer>
					{hasNext && (
						<Button onClick={() => capture(labelIndex + 1)}>
							{t('CaptureButton:capture-button-modal-skip')}
						</Button>
					)}
					<Button variant="danger" onClick={close}>
						{t('CaptureButton:capture-button-modal-stop')}
					</Button>
				</Modal.Footer>
			</Modal>
			<Button onClick={() => capture(0)}>
				{small
					? '🎮'
					: `${
							buttonLabel
								? buttonLabel
								: t('CaptureButton:capture-button-button-label')
						} 🎮`}
			</Button>
		</>
	);
};

export default CaptureButton;
