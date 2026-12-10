import { useCallback, useEffect, useState } from 'react';
import { ProgressBar } from 'react-bootstrap';
import { useLocation } from 'react-router-dom';

import useProfilesStore, {
	previewProfileSectors,
} from '../Store/useProfilesStore';

import './MemoryFooter.scss';

const baseUrl = import.meta.env.VITE_API_URL || '';

type MemoryReport = {
	totalFlash: number;
	usedFlash: number;
	physicalFlash: number;
	staticAllocs: number;
	totalHeap: number;
	usedHeap: number;
};

const toKB = (bytes: number) => Math.round((bytes / 1024) * 10) / 10;

// amber, red from 90 %
const variantFor = (percent: number) => (percent >= 90 ? 'danger' : 'primary');

// Pages and saves can trigger a refresh by dispatching this event
export const MEMORY_REFRESH_EVENT = 'gp2040:memory-refresh';

export default function MemoryFooter() {
	const [report, setReport] = useState<MemoryReport | null>(null);
	const [library, setLibrary] = useState<{
		used: number;
		total: number;
	} | null>(null);
	const location = useLocation();
	// unsaved profile changes on the Profiles page show here before they are saved
	const storeTotal = useProfilesStore((state) => state.totalSectors);
	const storePreview = useProfilesStore(previewProfileSectors);

	const refresh = useCallback(async () => {
		try {
			const res = await fetch(`${baseUrl}/api/getMemoryReport`);
			setReport(await res.json());
			const lib = await (await fetch(`${baseUrl}/api/getProfileLibrary`)).json();
			if (lib?.totalSectors)
				setLibrary({
					used: lib.totalSectors - lib.freeSectors,
					total: lib.totalSectors,
				});
		} catch {
			// controller busy or rebooting: keep the last numbers
		}
	}, []);

	// One read per page change and after saves; no polling (keeps the controller free)
	useEffect(() => {
		refresh();
	}, [location.pathname, refresh]);

	useEffect(() => {
		window.addEventListener(MEMORY_REFRESH_EVENT, refresh);
		return () => window.removeEventListener(MEMORY_REFRESH_EVENT, refresh);
	}, [refresh]);

	if (!report) return null;

	const flashPercent = report.totalFlash
		? Math.round((report.usedFlash / report.totalFlash) * 1000) / 10
		: 0;
	// RAM = what is reserved at boot (static) + what is in use on the heap,
	// out of static + the whole heap (the RP2040's 264 KB)
	const ramTotal = report.staticAllocs + report.totalHeap;
	const ramUsed = report.staticAllocs + report.usedHeap;
	const ramPercent = ramTotal ? Math.round((ramUsed / ramTotal) * 1000) / 10 : 0;

	const onProfilesPage = location.pathname === '/pin-mapping' && storeTotal > 0;
	const profileTotal = onProfilesPage ? storeTotal : library?.total ?? 0;
	const profileUsed = onProfilesPage ? storePreview : library?.used ?? 0;
	const profileChanged = onProfilesPage && library && storePreview !== library.used;
	const profilePercent = profileTotal
		? Math.min(100, Math.round((profileUsed / profileTotal) * 1000) / 10)
		: 0;

	return (
		<footer className="memory-footer">
			<div className="container-lg memory-footer-inner">
				<div className="memory-footer-gauge">
					<span className="memory-footer-label">
						RAM {toKB(ramUsed)} / {toKB(ramTotal)} KB
					</span>
					<ProgressBar
						now={ramPercent}
						variant={variantFor(ramPercent)}
						label={`${ramPercent}%`}
					/>
				</div>
				<div className="memory-footer-gauge">
					<span className="memory-footer-label">
						Flash {toKB(report.usedFlash)} / {toKB(report.totalFlash)} KB
					</span>
					<ProgressBar
						now={flashPercent}
						variant={variantFor(flashPercent)}
						label={`${flashPercent}%`}
					/>
				</div>
				{profileTotal > 0 && (
					<div className="memory-footer-gauge">
						<span className="memory-footer-label">
							Profiles {profileUsed} / {profileTotal} blocks
							{profileChanged ? ' (after saving)' : ''}
							{profileUsed > profileTotal ? ' - too full to save' : ''}
						</span>
						<ProgressBar
							now={profilePercent}
							variant={
								profileUsed > profileTotal ? 'danger' : variantFor(profilePercent)
							}
							label={`${profilePercent}%`}
						/>
					</div>
				)}
			</div>
		</footer>
	);
}
