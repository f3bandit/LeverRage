/*
 * SPDX-License-Identifier: MIT
 */

#include "profilelibrary.h"

#include <new>
#include <string.h>
#include <hardware/flash.h>
#include "pb_encode.h"
#include "pb_decode.h"
#include "CRC32.h"

// Firmware must end below the library area (checked at runtime in init(), see note there)
extern char __flash_binary_end;

namespace {

constexpr uint32_t LIB_MAGIC = 0x4C505047; // "GPPL"
constexpr uint8_t LIB_VERSION = 1;

// First sector of each profile starts with this header; the encoded ProfileRecord follows it
// and may continue into the next sectors (the data is contiguous in flash).
struct __attribute__((packed)) SectorHeader {
	uint32_t magic;
	uint8_t version;
	uint8_t sectorCount;
	uint8_t flags;
	uint8_t reserved0;
	uint16_t id;
	uint16_t reserved1;
	uint32_t dataLength;
	uint32_t dataCrc;
	uint32_t sequence;
	char label[PROFILE_LIBRARY_LABEL_LEN + 1];
	uint8_t pad[3];
	uint32_t headerCrc;
};
static_assert(sizeof(SectorHeader) == 64, "SectorHeader must stay 64 bytes");

inline const uint8_t* sectorPtr(uint32_t sector)
{
	return reinterpret_cast<const uint8_t*>(PROFILE_LIBRARY_ADDRESS_START + sector * FLASH_SECTOR_SIZE);
}

inline uint32_t sectorOffset(uint32_t sector)
{
	return (PROFILE_LIBRARY_ADDRESS_START - XIP_BASE) + sector * FLASH_SECTOR_SIZE;
}

uint32_t crcOf(const uint8_t* data, uint32_t length)
{
	CRC32 crc;
	for (uint32_t i = 0; i < length; i++) crc.update(data[i]);
	return crc.finalize();
}

bool headerValid(const SectorHeader& h, uint32_t sector)
{
	if (h.magic != LIB_MAGIC || h.version != LIB_VERSION) return false;
	if (h.sectorCount == 0 || sector + h.sectorCount > PROFILE_LIBRARY_SECTORS) return false;
	if (h.dataLength > h.sectorCount * FLASH_SECTOR_SIZE - sizeof(SectorHeader)) return false;
	if (h.id == 0) return false;
	return crcOf(reinterpret_cast<const uint8_t*>(&h), sizeof(SectorHeader) - sizeof(uint32_t)) == h.headerCrc;
}

void eraseSectors(uint32_t first, uint32_t count)
{
	for (uint32_t s = first; s < first + count; s++) {
		// Skip sectors that are already blank
		const uint32_t* words = reinterpret_cast<const uint32_t*>(sectorPtr(s));
		bool blank = true;
		for (uint32_t i = 0; i < FLASH_SECTOR_SIZE / 4; i++) {
			if (words[i] != 0xFFFFFFFF) { blank = false; break; }
		}
		if (!blank)
			FlashPROM::programSector(sectorOffset(s), nullptr);
	}
}

// Streams bytes into consecutive library sectors through one 4 KB buffer.
struct SectorStream {
	uint8_t* buffer;
	uint32_t sector;   // current sector being filled
	uint32_t fill;     // bytes in buffer

	void flush()
	{
		if (fill < FLASH_SECTOR_SIZE)
			memset(buffer + fill, 0xFF, FLASH_SECTOR_SIZE - fill);
		if (memcmp(buffer, sectorPtr(sector), FLASH_SECTOR_SIZE) != 0)
			FlashPROM::programSector(sectorOffset(sector), buffer);
		sector++;
		fill = 0;
	}

	void put(const uint8_t* data, size_t size)
	{
		while (size > 0) {
			size_t chunk = FLASH_SECTOR_SIZE - fill;
			if (chunk > size) chunk = size;
			memcpy(buffer + fill, data, chunk);
			fill += chunk;
			data += chunk;
			size -= chunk;
			if (fill == FLASH_SECTOR_SIZE)
				flush();
		}
	}
};

} // namespace

void ProfileLibrary::init()
{
	// Refuse to use the area if the firmware image ever grows into it
	if (reinterpret_cast<uintptr_t>(&__flash_binary_end) > PROFILE_LIBRARY_ADDRESS_START) {
		entryCount = 0;
		return;
	}
	rebuildIndex();
}

void ProfileLibrary::rebuildIndex()
{
	entryCount = 0;
	lastSequence = 0;

	struct Seen { uint16_t id; uint8_t first; uint8_t count; uint8_t flags; uint32_t seq; };
	Seen seen[PROFILE_LIBRARY_MAX_PROFILES];
	uint16_t seenCount = 0;

	for (uint32_t s = 0; s < PROFILE_LIBRARY_SECTORS; s++) {
		const SectorHeader& h = *reinterpret_cast<const SectorHeader*>(sectorPtr(s));
		if (!headerValid(h, s))
			continue;
		if (crcOf(sectorPtr(s) + sizeof(SectorHeader), h.dataLength) != h.dataCrc)
			continue;

		if (h.sequence > lastSequence) lastSequence = h.sequence;

		// A profile written twice (power lost between writing the new copy and erasing the
		// old one): keep the newer copy, erase the older.
		bool replaced = false;
		for (uint16_t i = 0; i < seenCount; i++) {
			if (seen[i].id != h.id) continue;
			if (h.sequence > seen[i].seq) {
				eraseSectors(seen[i].first, seen[i].count);
				seen[i] = { h.id, (uint8_t)s, h.sectorCount, h.flags, h.sequence };
			} else {
				eraseSectors(s, h.sectorCount);
			}
			replaced = true;
			break;
		}
		if (!replaced && seenCount < PROFILE_LIBRARY_MAX_PROFILES)
			seen[seenCount++] = { h.id, (uint8_t)s, h.sectorCount, h.flags, h.sequence };

		s += h.sectorCount - 1;
	}

	// Sort by id (insertion sort, at most 64 entries)
	for (uint16_t i = 0; i < seenCount; i++) {
		Entry e = { seen[i].id, seen[i].first, seen[i].count, seen[i].flags };
		uint16_t j = entryCount;
		while (j > 0 && entryList[j - 1].id > e.id) { entryList[j] = entryList[j - 1]; j--; }
		entryList[j] = e;
		entryCount++;
	}
}

const ProfileLibrary::Entry* ProfileLibrary::find(uint16_t id) const
{
	for (uint16_t i = 0; i < entryCount; i++)
		if (entryList[i].id == id) return &entryList[i];
	return nullptr;
}

const char* ProfileLibrary::label(uint16_t id) const
{
	const Entry* e = find(id);
	if (e == nullptr) return "";
	return reinterpret_cast<const SectorHeader*>(sectorPtr(e->firstSector))->label;
}

uint16_t ProfileLibrary::nextFreeId() const
{
	uint16_t id = 1;
	for (uint16_t i = 0; i < entryCount; i++)
		if (entryList[i].id == id) id++;
	return id;
}

uint16_t ProfileLibrary::nextId(uint16_t id) const
{
	if (entryCount == 0) return id;
	for (uint16_t i = 0; i < entryCount; i++)
		if (entryList[i].id > id) return entryList[i].id;
	return entryList[0].id;
}

uint16_t ProfileLibrary::previousId(uint16_t id) const
{
	if (entryCount == 0) return id;
	for (int i = entryCount - 1; i >= 0; i--)
		if (entryList[i].id < id) return entryList[i].id;
	return entryList[entryCount - 1].id;
}

uint32_t ProfileLibrary::sectorsFor(size_t encodedSize)
{
	return (sizeof(SectorHeader) + encodedSize + FLASH_SECTOR_SIZE - 1) / FLASH_SECTOR_SIZE;
}

uint32_t ProfileLibrary::freeSectors() const
{
	uint32_t used = 0;
	for (uint16_t i = 0; i < entryCount; i++) used += entryList[i].sectorCount;
	return PROFILE_LIBRARY_SECTORS - used;
}

bool ProfileLibrary::load(uint16_t id, ProfileRecord& record) const
{
	const Entry* e = find(id);
	if (e == nullptr) return false;
	const SectorHeader& h = *reinterpret_cast<const SectorHeader*>(sectorPtr(e->firstSector));
	record = ProfileRecord ProfileRecord_init_default;
	// The data is contiguous in flash, so it decodes straight from XIP with no RAM copy.
	pb_istream_t stream = pb_istream_from_buffer(sectorPtr(e->firstSector) + sizeof(SectorHeader), h.dataLength);
	return pb_decode(&stream, ProfileRecord_fields, &record);
}

bool ProfileLibrary::save(uint16_t id, const ProfileRecord& record, const char* labelText)
{
	if (id == 0) return false;

	// Pass 1: size + CRC, nothing buffered
	struct SizeCrc { CRC32 crc; } sizeCrc;
	pb_ostream_t sizing = {
		[](pb_ostream_t* s, const pb_byte_t* buf, size_t count) -> bool {
			auto* st = static_cast<SizeCrc*>(s->state);
			for (size_t i = 0; i < count; i++) st->crc.update(buf[i]);
			return true;
		},
		&sizeCrc, SIZE_MAX, 0
	};
	if (!pb_encode(&sizing, ProfileRecord_fields, &record)) return false;
	const uint32_t dataLength = sizing.bytes_written;
	const uint32_t dataCrc = sizeCrc.crc.finalize();
	const uint8_t flags = record.tournament ? FLAG_TOURNAMENT : 0;

	// Nothing changed: leave the flash alone
	if (const Entry* current = find(id)) {
		const SectorHeader& ch = *reinterpret_cast<const SectorHeader*>(sectorPtr(current->firstSector));
		if (ch.dataLength == dataLength && ch.dataCrc == dataCrc && ch.flags == flags &&
				strncmp(ch.label, labelText ? labelText : "", PROFILE_LIBRARY_LABEL_LEN) == 0)
			return true;
	}

	const uint32_t needed = sectorsFor(dataLength);
	if (needed > 255) return false;

	// Find a free run of sectors. The old copy stays until the new one is written.
	bool used[PROFILE_LIBRARY_SECTORS] = {};
	for (uint16_t i = 0; i < entryCount; i++)
		for (uint8_t k = 0; k < entryList[i].sectorCount; k++)
			used[entryList[i].firstSector + k] = true;
	int32_t start = -1;
	for (uint32_t s = 0, run = 0; s < PROFILE_LIBRARY_SECTORS; s++) {
		run = used[s] ? 0 : run + 1;
		if (run == needed) { start = s - needed + 1; break; }
	}
	if (start < 0) return false; // library full (or too fragmented)

	SectorHeader h;
	memset(&h, 0, sizeof(h));
	h.magic = LIB_MAGIC;
	h.version = LIB_VERSION;
	h.sectorCount = (uint8_t)needed;
	h.flags = flags;
	h.id = id;
	h.dataLength = dataLength;
	h.dataCrc = dataCrc;
	h.sequence = ++lastSequence;
	if (labelText != nullptr) strncpy(h.label, labelText, PROFILE_LIBRARY_LABEL_LEN);
	h.headerCrc = crcOf(reinterpret_cast<const uint8_t*>(&h), sizeof(h) - sizeof(uint32_t));

	// Pass 2: stream header + data into the free sectors
	uint8_t* buffer = new (std::nothrow) uint8_t[FLASH_SECTOR_SIZE];
	if (buffer == nullptr) return false;
	SectorStream out = { buffer, (uint32_t)start, 0 };
	out.put(reinterpret_cast<const uint8_t*>(&h), sizeof(h));
	pb_ostream_t writing = {
		[](pb_ostream_t* s, const pb_byte_t* buf, size_t count) -> bool {
			static_cast<SectorStream*>(s->state)->put(buf, count);
			return true;
		},
		&out, dataLength, 0
	};
	const bool encoded = pb_encode(&writing, ProfileRecord_fields, &record);
	if (out.fill > 0) out.flush();
	delete[] buffer;
	if (!encoded) {
		eraseSectors(start, needed);
		rebuildIndex();
		return false;
	}

	// New copy is in place: drop the old one
	const Entry* old = find(id);
	if (old != nullptr)
		eraseSectors(old->firstSector, old->sectorCount);
	rebuildIndex();
	return find(id) != nullptr;
}

bool ProfileLibrary::remove(uint16_t id)
{
	const Entry* e = find(id);
	if (e == nullptr) return false;
	eraseSectors(e->firstSector, e->sectorCount);
	rebuildIndex();
	return true;
}
