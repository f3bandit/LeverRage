/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2021 Jason Skuby (mytechtoybox.com)
 */

#include "FlashPROM.h"

#include <new>
#include <hardware/sync.h>

static_assert(EEPROM_SIZE_BYTES % FLASH_SECTOR_SIZE == 0, "FlashPROM size must be a whole number of flash sectors");

void FlashPROM::start()
{
	// Nothing to cache: settings are read straight from flash (XIP) and written sector by sector.
}

// Erase + program one 4 KB sector. Core 1 is paused only if it is running
// (writes can happen during boot, before core 1 starts).
void FlashPROM::programSector(uint32_t flashOffset, const uint8_t* data)
{
	const bool pauseCore1 = multicore_lockout_victim_is_initialized(1);
	if (pauseCore1)
		multicore_lockout_start_blocking();
	const uint32_t interrupts = save_and_disable_interrupts();

	flash_range_erase(flashOffset, FLASH_SECTOR_SIZE);
	if (data != nullptr)
		flash_range_program(flashOffset, data, FLASH_SECTOR_SIZE);

	restore_interrupts(interrupts);
	if (pauseCore1)
		multicore_lockout_end_blocking();
}

void FlashPROM::flushSector()
{
	const uint32_t sectorIndex = (writePos - 1) / FLASH_SECTOR_SIZE;
	const uint32_t sectorAddress = EEPROM_ADDRESS_START + sectorIndex * FLASH_SECTOR_SIZE;

	// Leave sectors that already hold this content alone (no erase, no wear, no stall).
	if (memcmp(sectorBuffer, reinterpret_cast<const uint8_t*>(sectorAddress), FLASH_SECTOR_SIZE) == 0)
		return;

	const uint32_t flashOffset = sectorAddress - XIP_BASE;

	FlashPROM::programSector(flashOffset, sectorBuffer);
}

bool FlashPROM::beginWrite()
{
	if (sectorBuffer != nullptr)
		return false;

	sectorBuffer = new (std::nothrow) uint8_t[FLASH_SECTOR_SIZE];
	if (sectorBuffer == nullptr)
		return false;

	writePos = 0;
	writeFailed = false;
	return true;
}

void FlashPROM::write(const uint8_t* data, size_t size)
{
	if (sectorBuffer == nullptr)
		return;

	while (size > 0) {
		if (writePos >= EEPROM_SIZE_BYTES) {
			writeFailed = true;
			return;
		}
		const uint32_t inSector = writePos % FLASH_SECTOR_SIZE;
		size_t chunk = FLASH_SECTOR_SIZE - inSector;
		if (chunk > size) chunk = size;

		memcpy(sectorBuffer + inSector, data, chunk);
		writePos += chunk;
		data += chunk;
		size -= chunk;

		if (writePos % FLASH_SECTOR_SIZE == 0)
			flushSector();
	}
}

void FlashPROM::fill(uint8_t value, size_t size)
{
	if (sectorBuffer == nullptr)
		return;

	while (size > 0) {
		if (writePos >= EEPROM_SIZE_BYTES) {
			writeFailed = true;
			return;
		}
		const uint32_t inSector = writePos % FLASH_SECTOR_SIZE;
		size_t chunk = FLASH_SECTOR_SIZE - inSector;
		if (chunk > size) chunk = size;

		memset(sectorBuffer + inSector, value, chunk);
		writePos += chunk;
		size -= chunk;

		if (writePos % FLASH_SECTOR_SIZE == 0)
			flushSector();
	}
}

bool FlashPROM::endWrite()
{
	if (sectorBuffer == nullptr)
		return false;

	// Pad and flush a partly filled last sector
	if (writePos % FLASH_SECTOR_SIZE != 0)
		fill(0, FLASH_SECTOR_SIZE - (writePos % FLASH_SECTOR_SIZE));

	delete[] sectorBuffer;
	sectorBuffer = nullptr;

	return !writeFailed && writePos == EEPROM_SIZE_BYTES;
}

void FlashPROM::reset()
{
	if (!beginWrite())
		return;
	fill(0, EEPROM_SIZE_BYTES);
	endWrite();
}
