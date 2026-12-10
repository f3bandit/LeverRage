/*
 * SPDX-License-Identifier: MIT
 *
 * The device the controller is (picked once in web-config). Kept in one 4 KB flash sector just
 * below the profile library: the device id and name plus its board-defined screen layouts, so one
 * firmware per chip can draw any device's real button positions.
 */

#ifndef DEVICEDATA_H_
#define DEVICEDATA_H_

#include <stdint.h>
#include <stddef.h>
#include <vector>
#include "layoutmanager.h"
#include "profilelibrary.h"

#ifndef DEVICE_DATA_ADDRESS_START
#define DEVICE_DATA_ADDRESS_START (PROFILE_LIBRARY_ADDRESS_START - FLASH_SECTOR_SIZE)
#endif
#define DEVICE_DATA_ID_LEN    40
#define DEVICE_DATA_LABEL_LEN 48
#define DEVICE_DATA_MAX_ELEMENTS 70   // per side (A / B)

class DeviceData
{
public:
	static DeviceData& getInstance()
	{
		static DeviceData instance;
		return instance;
	}

	bool isSet() const;
	const char* id() const;      // "" when not set
	const char* label() const;   // "" when not set
	bool hasLayoutA() const;
	bool hasLayoutB() const;
	LayoutManager::LayoutList layoutA() const;
	LayoutManager::LayoutList layoutB() const;

	// elements: [elementType, x1, y1, x2, y2, stroke, fill, value, shape, angleStart, angleEnd, closed]
	bool save(const char* id, const char* label,
		const std::vector<GPButtonLayout>& a, const std::vector<GPButtonLayout>& b);
	bool clear();

private:
	DeviceData() {}
	LayoutManager::LayoutList layout(bool sideB) const;
};

#endif
