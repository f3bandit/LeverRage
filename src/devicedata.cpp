/*
 * SPDX-License-Identifier: MIT
 */

#include "devicedata.h"

#include <new>
#include <string.h>
#include <hardware/flash.h>
#include "FlashPROM.h"
#include "CRC32.h"

namespace {

constexpr uint32_t DEVICE_MAGIC = 0x56445047; // "GPDV"
constexpr uint8_t DEVICE_VERSION = 1;

struct __attribute__((packed)) PackedElement {
	uint8_t elementType;
	uint8_t pad;
	uint16_t params[11];
};
static_assert(sizeof(PackedElement) == 24, "PackedElement must stay 24 bytes");

struct __attribute__((packed)) DeviceSector {
	uint32_t magic;
	uint8_t version;
	uint8_t countA;
	uint8_t countB;
	uint8_t reserved;
	char id[DEVICE_DATA_ID_LEN];
	char label[DEVICE_DATA_LABEL_LEN];
	PackedElement elements[DEVICE_DATA_MAX_ELEMENTS * 2];
	uint32_t crc; // over everything before it
};
static_assert(sizeof(DeviceSector) <= FLASH_SECTOR_SIZE, "device data must fit one sector");

inline const DeviceSector& stored()
{
	return *reinterpret_cast<const DeviceSector*>(DEVICE_DATA_ADDRESS_START);
}

uint32_t crcOf(const uint8_t* data, size_t length)
{
	CRC32 crc;
	for (size_t i = 0; i < length; i++) crc.update(data[i]);
	return crc.finalize();
}

bool valid()
{
	const DeviceSector& s = stored();
	if (s.magic != DEVICE_MAGIC || s.version != DEVICE_VERSION) return false;
	if (s.countA > DEVICE_DATA_MAX_ELEMENTS || s.countB > DEVICE_DATA_MAX_ELEMENTS) return false;
	return crcOf(reinterpret_cast<const uint8_t*>(&s), offsetof(DeviceSector, crc)) == s.crc;
}

} // namespace

bool DeviceData::isSet() const { return valid(); }
const char* DeviceData::id() const { return valid() ? stored().id : ""; }
const char* DeviceData::label() const { return valid() ? stored().label : ""; }
bool DeviceData::hasLayoutA() const { return valid() && stored().countA > 0; }
bool DeviceData::hasLayoutB() const { return valid() && stored().countB > 0; }
LayoutManager::LayoutList DeviceData::layoutA() const { return layout(false); }
LayoutManager::LayoutList DeviceData::layoutB() const { return layout(true); }

LayoutManager::LayoutList DeviceData::layout(bool sideB) const
{
	LayoutManager::LayoutList list;
	if (!valid()) return list;
	const DeviceSector& s = stored();
	const uint8_t first = sideB ? s.countA : 0;
	const uint8_t count = sideB ? s.countB : s.countA;
	for (uint8_t i = 0; i < count; i++) {
		const PackedElement& e = s.elements[first + i];
		GPButtonLayout item;
		item.elementType = (GPElement)e.elementType;
		item.parameters = {e.params[0], e.params[1], e.params[2], e.params[3], e.params[4],
			e.params[5], e.params[6], e.params[7], e.params[8], e.params[9], e.params[10]};
		list.push_back(item);
	}
	return list;
}

bool DeviceData::save(const char* idText, const char* labelText,
	const std::vector<GPButtonLayout>& a, const std::vector<GPButtonLayout>& b)
{
	if (a.size() > DEVICE_DATA_MAX_ELEMENTS || b.size() > DEVICE_DATA_MAX_ELEMENTS) return false;
	uint8_t* buffer = new (std::nothrow) uint8_t[FLASH_SECTOR_SIZE];
	if (buffer == nullptr) return false;
	memset(buffer, 0xFF, FLASH_SECTOR_SIZE);
	DeviceSector& s = *reinterpret_cast<DeviceSector*>(buffer);
	memset(&s, 0, sizeof(s));
	s.magic = DEVICE_MAGIC;
	s.version = DEVICE_VERSION;
	s.countA = (uint8_t)a.size();
	s.countB = (uint8_t)b.size();
	strncpy(s.id, idText ? idText : "", DEVICE_DATA_ID_LEN - 1);
	strncpy(s.label, labelText ? labelText : "", DEVICE_DATA_LABEL_LEN - 1);
	auto pack = [](PackedElement& out, const GPButtonLayout& in) {
		out.elementType = (uint8_t)in.elementType;
		const GPButtonParameters& p = in.parameters;
		const uint16_t values[11] = {p.x1, p.y1, p.x2, p.y2, p.stroke, p.fill, p.value, p.shape, p.angleStart, p.angleEnd, p.closed};
		memcpy(out.params, values, sizeof(values));
	};
	for (size_t i = 0; i < a.size(); i++) pack(s.elements[i], a[i]);
	for (size_t i = 0; i < b.size(); i++) pack(s.elements[a.size() + i], b[i]);
	s.crc = crcOf(reinterpret_cast<const uint8_t*>(&s), offsetof(DeviceSector, crc));

	if (memcmp(buffer, reinterpret_cast<const uint8_t*>(DEVICE_DATA_ADDRESS_START), FLASH_SECTOR_SIZE) != 0)
		FlashPROM::programSector(DEVICE_DATA_ADDRESS_START - XIP_BASE, buffer);
	delete[] buffer;
	return valid();
}

bool DeviceData::clear()
{
	FlashPROM::programSector(DEVICE_DATA_ADDRESS_START - XIP_BASE, nullptr);
	return !valid();
}
