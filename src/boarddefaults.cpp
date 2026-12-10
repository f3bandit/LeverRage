/*
 * SPDX-License-Identifier: MIT
 */

#include "boarddefaults.h"

#include <new>
#include <string.h>
#include <hardware/flash.h>
#include "FlashPROM.h"
#include "CRC32.h"

namespace {

constexpr uint32_t MAGIC = 0x44425047; // "GPBD"
constexpr uint8_t VERSION = 1;
enum : uint8_t { KIND_NUM = 0, KIND_STR = 1, KIND_BLOB = 2 };

// header, then entries, then the data area (strings and blobs)
struct __attribute__((packed)) Header {
	uint32_t magic;
	uint8_t version;
	uint8_t reserved;
	uint16_t count;
	uint16_t dataStart;
	uint16_t used;     // bytes used in total
	uint32_t crc;      // over bytes [sizeof(Header), used)
};

struct __attribute__((packed)) Entry {
	uint32_t id;
	uint8_t kind;
	uint8_t pad;
	uint16_t size;     // strings and blobs: length in the data area
	int32_t value;     // numbers: the value; strings and blobs: offset from the start
};

inline const uint8_t* base() { return reinterpret_cast<const uint8_t*>(BOARD_DEFAULTS_ADDRESS_START); }
inline const Header& header() { return *reinterpret_cast<const Header*>(base()); }

uint32_t crcOf(const uint8_t* data, size_t length)
{
	CRC32 crc;
	for (size_t i = 0; i < length; i++) crc.update(data[i]);
	return crc.finalize();
}

bool validAt(const uint8_t* p)
{
	const Header& h = *reinterpret_cast<const Header*>(p);
	if (h.magic != MAGIC || h.version != VERSION) return false;
	if (h.used < sizeof(Header) || h.used > BOARD_DEFAULTS_SIZE) return false;
	if (sizeof(Header) + (size_t)h.count * sizeof(Entry) > h.dataStart || h.dataStart > h.used) return false;
	return crcOf(p + sizeof(Header), h.used - sizeof(Header)) == h.crc;
}

// checked once per boot; the sector only changes through commit/clear, which update it
int8_t cachedValid = -1;
bool ledPinCached = false;
int32_t ledPin = 0;
bool valid()
{
	if (cachedValid < 0) cachedValid = validAt(base()) ? 1 : 0;
	return cachedValid == 1;
}

const Entry* find(uint32_t id, uint8_t kind)
{
	if (!valid()) return nullptr;
	const Entry* entries = reinterpret_cast<const Entry*>(base() + sizeof(Header));
	// entries are sorted by id
	int lo = 0, hi = (int)header().count - 1;
	while (lo <= hi) {
		const int mid = (lo + hi) / 2;
		if (entries[mid].id == id) return entries[mid].kind == kind ? &entries[mid] : nullptr;
		if (entries[mid].id < id) lo = mid + 1; else hi = mid - 1;
	}
	return nullptr;
}

} // namespace

namespace BoardDefaults {

struct Builder {
	static constexpr uint16_t MAX_ENTRIES = 400;
	Entry entries[MAX_ENTRIES];
	uint16_t count = 0;
	uint8_t data[BOARD_DEFAULTS_SIZE];
	uint16_t dataUsed = 0;
};

bool isSet() { return valid(); }

int32_t boardLedPin(int32_t fallback)
{
	if (!ledPinCached) {
		ledPin = num(boardDefaultId("BOARD_LED_PIN"), fallback);
		ledPinCached = true;
	}
	return ledPin;
}

int32_t num(uint32_t id, int32_t fallback)
{
	const Entry* e = find(id, KIND_NUM);
	return e ? e->value : fallback;
}

const char* str(uint32_t id, const char* fallback)
{
	const Entry* e = find(id, KIND_STR);
	return e ? reinterpret_cast<const char*>(base() + e->value) : fallback;
}

const uint8_t* blob(uint32_t id, uint16_t& size)
{
	const Entry* e = find(id, KIND_BLOB);
	size = e ? e->size : 0;
	return e ? base() + e->value : nullptr;
}

Builder* begin() { return new (std::nothrow) Builder(); }
void discard(Builder* b) { delete b; }

static bool add(Builder* b, const char* name, uint8_t kind, int32_t value, const uint8_t* data, uint16_t size)
{
	if (!b || b->count >= Builder::MAX_ENTRIES) return false;
	Entry& e = b->entries[b->count];
	e.id = boardDefaultId(name);
	e.kind = kind;
	e.pad = 0;
	e.size = size;
	e.value = value;
	if (kind != KIND_NUM) {
		if ((size_t)b->dataUsed + size > sizeof(b->data)) return false;
		memcpy(b->data + b->dataUsed, data, size);
		e.value = b->dataUsed; // made absolute in commit()
		b->dataUsed += size;
	}
	b->count++;
	return true;
}

bool addNum(Builder* b, const char* name, int32_t value) { return add(b, name, KIND_NUM, value, nullptr, 0); }

bool addStr(Builder* b, const char* name, const char* value)
{
	const size_t len = strlen(value) + 1; // keep the terminator
	return len <= 0xFFFF && add(b, name, KIND_STR, 0, reinterpret_cast<const uint8_t*>(value), (uint16_t)len);
}

bool addBlob(Builder* b, const char* name, const uint8_t* data, uint16_t size) { return add(b, name, KIND_BLOB, 0, data, size); }

bool commit(Builder* b)
{
	if (!b) return false;
	// sort by id (insertion sort; a few hundred entries)
	for (uint16_t i = 1; i < b->count; i++) {
		Entry key = b->entries[i];
		int j = i - 1;
		while (j >= 0 && b->entries[j].id > key.id) { b->entries[j + 1] = b->entries[j]; j--; }
		b->entries[j + 1] = key;
	}
	const size_t dataStart = sizeof(Header) + (size_t)b->count * sizeof(Entry);
	const size_t used = dataStart + b->dataUsed;
	if (used > BOARD_DEFAULTS_SIZE) { delete b; return false; }

	uint8_t* sector = new (std::nothrow) uint8_t[FLASH_SECTOR_SIZE];
	if (!sector) { delete b; return false; }

	// assemble the image piece by piece, one sector at a time, so only 4 KB is needed on the heap
	Header h{};
	h.magic = MAGIC; h.version = VERSION; h.count = b->count;
	h.dataStart = (uint16_t)dataStart; h.used = (uint16_t)used;
	for (uint16_t i = 0; i < b->count; i++)
		if (b->entries[i].kind != KIND_NUM) b->entries[i].value += (int32_t)dataStart;
	auto byteAt = [&](size_t offset) -> uint8_t {
		if (offset < sizeof(Header)) return reinterpret_cast<const uint8_t*>(&h)[offset];
		if (offset < dataStart) return reinterpret_cast<const uint8_t*>(b->entries)[offset - sizeof(Header)];
		if (offset < used) return b->data[offset - dataStart];
		return 0xFF;
	};
	CRC32 crc;
	for (size_t i = sizeof(Header); i < used; i++) crc.update(byteAt(i));
	h.crc = crc.finalize();

	for (uint32_t s = 0; s < BOARD_DEFAULTS_SECTORS; s++) {
		for (size_t i = 0; i < FLASH_SECTOR_SIZE; i++) sector[i] = byteAt(s * FLASH_SECTOR_SIZE + i);
		const uint8_t* current = base() + s * FLASH_SECTOR_SIZE;
		if (memcmp(sector, current, FLASH_SECTOR_SIZE) != 0)
			FlashPROM::programSector(BOARD_DEFAULTS_ADDRESS_START - XIP_BASE + s * FLASH_SECTOR_SIZE, sector);
	}
	delete[] sector;
	delete b;
	cachedValid = -1;
	ledPinCached = false;
	return valid();
}

bool clear()
{
	for (uint32_t s = 0; s < BOARD_DEFAULTS_SECTORS; s++)
		FlashPROM::programSector(BOARD_DEFAULTS_ADDRESS_START - XIP_BASE + s * FLASH_SECTOR_SIZE, nullptr);
	cachedValid = -1;
	ledPinCached = false;
	return !valid();
}

} // namespace BoardDefaults
