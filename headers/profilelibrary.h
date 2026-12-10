/*
 * SPDX-License-Identifier: MIT
 *
 * Profile library: every controller profile (its pins and its own macros) is kept in a
 * dedicated 256 KB flash area, one or more 4 KB sectors per profile. Only the active
 * profile is decoded into RAM; listing profiles reads the small headers straight from flash.
 */

#ifndef PROFILELIBRARY_H_
#define PROFILELIBRARY_H_

#include <stdint.h>
#include <stddef.h>
#include "config.pb.h"
#include "FlashPROM.h"

#define PROFILE_LIBRARY_SIZE_BYTES   0x40000                                          // 256 KB
#define PROFILE_LIBRARY_ADDRESS_START (EEPROM_ADDRESS_START - PROFILE_LIBRARY_SIZE_BYTES) // just below the settings block
#define PROFILE_LIBRARY_SECTORS      (PROFILE_LIBRARY_SIZE_BYTES / FLASH_SECTOR_SIZE)  // 64
#define PROFILE_LIBRARY_LABEL_LEN    32
#define PROFILE_LIBRARY_MAX_PROFILES PROFILE_LIBRARY_SECTORS

class ProfileLibrary
{
public:
	struct Entry {
		uint16_t id;           // profile number shown to the user (1 = base profile)
		uint8_t firstSector;
		uint8_t sectorCount;
		uint8_t flags;         // FLAG_*
	};

	static constexpr uint8_t FLAG_TOURNAMENT = 0x01;

	static ProfileLibrary& getInstance()
	{
		static ProfileLibrary instance;
		return instance;
	}

	// Scan the flash area and build the in-RAM index (a few bytes per profile).
	void init();

	uint16_t count() const { return entryCount; }
	const Entry* entries() const { return entryList; }   // sorted by id
	const Entry* find(uint16_t id) const;
	bool exists(uint16_t id) const { return find(id) != nullptr; }
	const char* label(uint16_t id) const;               // points into flash (XIP); "" if unknown
	uint16_t nextFreeId() const;
	uint16_t nextId(uint16_t id) const;                 // wraps
	uint16_t previousId(uint16_t id) const;             // wraps

	// Free space in sectors, and how many sectors a record of this size needs.
	uint32_t freeSectors() const;
	static uint32_t sectorsFor(size_t encodedSize);

	// Load / store one profile. record is caller-owned (allocate it on the heap: it is several KB).
	bool load(uint16_t id, ProfileRecord& record) const;
	bool save(uint16_t id, const ProfileRecord& record, const char* labelText);
	bool remove(uint16_t id);

private:
	ProfileLibrary() {}
	void rebuildIndex();

	Entry entryList[PROFILE_LIBRARY_MAX_PROFILES];
	uint16_t entryCount = 0;
	uint32_t lastSequence = 0;
};

#endif
