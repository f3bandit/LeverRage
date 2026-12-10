/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2021 Jason Skuby (mytechtoybox.com)
 */

#ifndef FLASHPROM_H_
#define FLASHPROM_H_

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <pico/lock_core.h>
#include <pico/multicore.h>
#include <hardware/flash.h>
#include <hardware/timer.h>

#define EEPROM_SIZE_BYTES    0x8000           // Reserve 32k of flash memory (ensure this value is divisible by 256)
#define EEPROM_ADDRESS_START _u(0x101F8000) // The arduino-pico EEPROM lib starts here, so we'll do the same

/*
 * Settings are written straight to flash one 4 KB sector at a time.
 * No RAM copy of the whole settings block is kept: a single sector buffer
 * is allocated for the duration of a write and freed afterwards.
 * Sectors whose content did not change are not erased or programmed.
 */
class FlashPROM
{
	public:
		void start();
		void reset();

		// Begin a write of the block. Bytes are then fed with write() in order from
		// the start of the block; anything not written stays as the erased/zero fill.
		bool beginWrite();
		void write(const uint8_t* data, size_t size);
		void fill(uint8_t value, size_t size);
		bool endWrite();   // flushes the last sector, frees the buffer

		// Erase one 4 KB sector at a flash offset and program it with data (nullptr = leave erased).
		static void programSector(uint32_t flashOffset, const uint8_t* data);

	private:
		void flushSector();

		uint8_t* sectorBuffer = nullptr;
		uint32_t writePos = 0;
		bool writeFailed = false;
};

inline FlashPROM EEPROM;

#endif
