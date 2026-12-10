/*
 * SPDX-License-Identifier: MIT
 *
 * A device's first-boot settings, picked in web-config (Settings > Your device). They used to
 * be built into a separate firmware for every device; now one firmware per chip reads them
 * from flash. Two 4 KB sectors just below the device data sector.
 *
 * Values are keyed by a hash of the setting's name (the name a device config #defines).
 */

#ifndef BOARDDEFAULTS_H_
#define BOARDDEFAULTS_H_

#include <stdint.h>
#include <stddef.h>
#include "profilelibrary.h"

#ifndef DEVICE_DATA_ADDRESS_START
#define DEVICE_DATA_ADDRESS_START (PROFILE_LIBRARY_ADDRESS_START - FLASH_SECTOR_SIZE)
#endif

#define BOARD_DEFAULTS_SECTORS 2
#define BOARD_DEFAULTS_ADDRESS_START (DEVICE_DATA_ADDRESS_START - BOARD_DEFAULTS_SECTORS * FLASH_SECTOR_SIZE)
#define BOARD_DEFAULTS_SIZE (BOARD_DEFAULTS_SECTORS * FLASH_SECTOR_SIZE)

// FNV-1a of a setting name, usable at compile time
constexpr uint32_t boardDefaultId(const char* name, uint32_t hash = 2166136261u)
{
	return *name == 0 ? hash : boardDefaultId(name + 1, (hash ^ (uint8_t)*name) * 16777619u);
}
#define BD_ID(name) (std::integral_constant<uint32_t, boardDefaultId(name)>::value)

#include <type_traits>

namespace BoardDefaults
{
	bool isSet();
	int32_t num(uint32_t id, int32_t fallback);
// The on-board LED pin, looked up once and kept: it is read every time that LED changes
int32_t boardLedPin(int32_t fallback);
	const char* str(uint32_t id, const char* fallback);
	// raw bytes (splash image, light data); nullptr when the device has none
	const uint8_t* blob(uint32_t id, uint16_t& size);

	// building a new set, then writing it to flash in one go
	struct Builder;
	Builder* begin();
	bool addNum(Builder* b, const char* name, int32_t value);
	bool addStr(Builder* b, const char* name, const char* value);
	bool addBlob(Builder* b, const char* name, const uint8_t* data, uint16_t size);
	bool commit(Builder* b); // frees the builder
	void discard(Builder* b);
	bool clear();
}

#endif
