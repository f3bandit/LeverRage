/*
 * SPDX-License-Identifier: MIT
 *
 * One firmware for every RP2040 device. The device is picked in web-config
 * (Settings > Your device), which stores its first-boot settings in flash.
 */

#ifndef UNIFIED_RP2040_CONFIG_H_
#define UNIFIED_RP2040_CONFIG_H_

#include "enums.pb.h"

#define GP2040_UNIFIED 1
#include "unified_board.h"

#define BOARD_CONFIG_LABEL BoardDefaults::str(BD_ID("BOARD_CONFIG_LABEL"), "GP2040-CE (RP2040)")
#define LIGHT_DATA_NAME_DEFAULT BoardDefaults::str(BD_ID("LIGHT_DATA_NAME_DEFAULT"), "")

#endif
