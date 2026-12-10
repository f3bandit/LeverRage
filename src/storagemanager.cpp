/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

#include "storagemanager.h"

#include "BoardConfig.h"
#include "FlashPROM.h"
#include "drivermanager.h"
#include "eventmanager.h"
#include "peripheralmanager.h"
#include "hardware/gpio.h"
#include "config.pb.h"
#include "hardware/watchdog.h"
#include "profilelibrary.h"

#include <memory>
#include <new>
#include "CRC32.h"
#include "types.h"

// Check for saves
#include "ps4/PS4Driver.h"
#include "ps5/PS5ModeDriver.h"

#include "config_utils.h"

void Storage::init() {
	systemFlashSize = System::getPhysicalFlash(); // System Flash Size must be called once
	EEPROM.start();
	ConfigUtils::load(config);

	ProfileLibrary::getInstance().init();
	migrateProfileLibrary();
	if (!loadLibraryProfile(config.gamepadOptions.profileNumber)) {
		config.gamepadOptions.profileNumber = 1;
		loadLibraryProfile(1);
	}
}

// First boot with the profile library: copy the base profile and every alternate profile
// into the library, each with its own copy of the current macro list (so every profile
// keeps working exactly as before; unneeded macros can then be removed per profile).
void Storage::migrateProfileLibrary()
{
	ProfileLibrary& library = ProfileLibrary::getInstance();
	if (library.count() > 0) {
		if (!config.migrations.profileLibraryMigrated) {
			config.migrations.has_profileLibraryMigrated = true;
			config.migrations.profileLibraryMigrated = true;
		}
		return;
	}

	std::unique_ptr<ProfileRecord> record(new (std::nothrow) ProfileRecord);
	if (!record) return;
	const MacroOptions& macroOptions = config.addonOptions.macroOptions;

	auto fill = [&](const GpioMappings& mappings) {
		*record = ProfileRecord ProfileRecord_init_default;
		record->has_mappings = true;
		record->mappings = mappings;
		record->macros_count = macroOptions.macroList_count;
		for (pb_size_t i = 0; i < macroOptions.macroList_count; i++)
			record->macros[i] = macroOptions.macroList[i];
	};

	fill(config.gpioMappings);
	library.save(1, *record, config.gpioMappings.profileLabel);
	for (pb_size_t i = 0; i < config.profileOptions.gpioMappingsSets_count; i++) {
		fill(config.profileOptions.gpioMappingsSets[i]);
		library.save(i + 2, *record, config.profileOptions.gpioMappingsSets[i].profileLabel);
	}

	config.migrations.has_profileLibraryMigrated = true;
	config.migrations.profileLibraryMigrated = (library.count() > 0);
}

// Load one profile from the library into the RAM working copy.
bool Storage::loadLibraryProfile(uint16_t id)
{
	ProfileLibrary& library = ProfileLibrary::getInstance();
	if (!library.exists(id)) return false;

	std::unique_ptr<ProfileRecord> record(new (std::nothrow) ProfileRecord);
	if (!record || !library.load(id, *record)) return false;

	if (id >= 2) {
		config.profileOptions.gpioMappingsSets[0] = record->mappings;
		config.profileOptions.gpioMappingsSets[0].enabled = true;
		config.profileOptions.gpioMappingsSets_count = 1;
	} else {
		config.profileOptions.gpioMappingsSets_count = 0;
	}

	MacroOptions& macroOptions = config.addonOptions.macroOptions;
	const pb_size_t count = record->tournament ? 0 : record->macros_count;
	const pb_size_t slots = sizeof(macroOptions.macroList) / sizeof(macroOptions.macroList[0]);
	for (pb_size_t i = 0; i < slots; i++)
	{
		if (i < count) {
			macroOptions.macroList[i] = record->macros[i];
		} else {
			// empty slot, same defaults ConfigUtils gives unused slots
			macroOptions.macroList[i] = Macro Macro_init_default;
			macroOptions.macroList[i].has_showFrames = true;
			macroOptions.macroList[i].showFrames = true;
		}
	}
	macroOptions.macroList_count = count;

	activeTournament = record->tournament;
	activeDeviceId = record->deviceId;
	activeTournamentSocd = record->tournamentSocdMode;
	activeTournamentExitWebConfigOnly = record->tournamentExitWebConfigOnly;
	activeLibraryId = id;
	return true;
}

// Write the RAM working copy of the active profile (pins + macros) back to the library.
bool Storage::syncActiveProfileToLibrary()
{
	if (activeLibraryId == 0) return false;
	std::unique_ptr<ProfileRecord> record(new (std::nothrow) ProfileRecord);
	if (!record) return false;
	*record = ProfileRecord ProfileRecord_init_default;

	const GpioMappings& mappings = (activeLibraryId >= 2 && config.profileOptions.gpioMappingsSets_count > 0)
		? config.profileOptions.gpioMappingsSets[0] : config.gpioMappings;
	record->has_mappings = true;
	record->mappings = mappings;
	const MacroOptions& macroOptions = config.addonOptions.macroOptions;
	if (activeTournament) {
		std::unique_ptr<ProfileRecord> stored(new (std::nothrow) ProfileRecord);
		if (stored && ProfileLibrary::getInstance().load(activeLibraryId, *stored)) {
			record->macros_count = stored->macros_count;
			for (pb_size_t i = 0; i < stored->macros_count; i++) record->macros[i] = stored->macros[i];
		}
	} else {
		record->macros_count = macroOptions.macroList_count;
		for (pb_size_t i = 0; i < macroOptions.macroList_count; i++)
			record->macros[i] = macroOptions.macroList[i];
	}
	record->has_tournament = true;
	record->tournament = activeTournament;
	record->has_deviceId = true;
	record->deviceId = activeDeviceId;
	record->has_tournamentSocdMode = true;
	record->tournamentSocdMode = activeTournamentSocd;
	record->has_tournamentExitWebConfigOnly = true;
	record->tournamentExitWebConfigOnly = activeTournamentExitWebConfigOnly;
	return ProfileLibrary::getInstance().save(activeLibraryId, *record, mappings.profileLabel);
}

// The original profile page API works on "alternative profiles" 2..6: serve them from the library.
void Storage::fillProfileOptionsFromLibrary(ProfileOptions& out)
{
	out = ProfileOptions ProfileOptions_init_default;
	ProfileLibrary& library = ProfileLibrary::getInstance();
	std::unique_ptr<ProfileRecord> record(new (std::nothrow) ProfileRecord);
	if (!record) return;
	const pb_size_t maxSets = sizeof(out.gpioMappingsSets) / sizeof(out.gpioMappingsSets[0]);
	for (uint16_t id = 2; id < 2 + maxSets; id++) {
		if (!library.load(id, *record)) break;
		out.gpioMappingsSets[out.gpioMappingsSets_count] = record->mappings;
		out.gpioMappingsSets[out.gpioMappingsSets_count].enabled = true;
		out.gpioMappingsSets_count++;
	}
}

// Store alternative profiles 2..N from the original profile page, keeping each profile's macros.
bool Storage::storeProfileOptionsToLibrary(const ProfileOptions& in)
{
	ProfileLibrary& library = ProfileLibrary::getInstance();
	std::unique_ptr<ProfileRecord> record(new (std::nothrow) ProfileRecord);
	if (!record) return false;
	bool ok = true;
	const pb_size_t maxSets = sizeof(in.gpioMappingsSets) / sizeof(in.gpioMappingsSets[0]);
	for (pb_size_t i = 0; i < in.gpioMappingsSets_count; i++) {
		const uint16_t id = i + 2;
		if (!library.load(id, *record)) {
			// New profile: start with the base profile's macros
			*record = ProfileRecord ProfileRecord_init_default;
			std::unique_ptr<ProfileRecord> base(new (std::nothrow) ProfileRecord);
			if (base && library.load(1, *base)) {
				record->macros_count = base->macros_count;
				for (pb_size_t m = 0; m < base->macros_count; m++) record->macros[m] = base->macros[m];
			}
		}
		record->has_mappings = true;
		record->mappings = in.gpioMappingsSets[i];
		ok = library.save(id, *record, in.gpioMappingsSets[i].profileLabel) && ok;
	}
	// Profiles removed on that page (only the range that page manages)
	for (uint16_t id = in.gpioMappingsSets_count + 2; id < 2 + maxSets; id++)
		library.remove(id);

	// Refresh the RAM copy if the active profile was touched
	if (activeLibraryId >= 2) {
		if (!loadLibraryProfile(activeLibraryId)) {
			config.gamepadOptions.profileNumber = 1;
			loadLibraryProfile(1);
		}
	}
	return ok;
}

/**
 * @brief Save the config, but only if it is safe to (as in USB host is not being used.)
 */
bool Storage::save()
{
	return save(false);
}

/**
 * @brief Save the config; if forcing a save is requested, or if USB host is not enabled, this will write to flash.
 */
bool Storage::save(const bool force) {
	// Conditions for saving:
	//   1. Force = True
	//   2. Input Mode NOT (PS4/PS5 with USB enabled)
	// Save will disconnect USB host, which is okay for gamepad and keyboard hosts
	if (!force && PeripheralManager::getInstance().isUSBEnabled(0)) {
		InputMode inputMode = DriverManager::getInstance().getInputMode();
		GPDriver * driver = DriverManager::getInstance().getDriver();
		if ((inputMode == INPUT_MODE_PS4 && ((PS4Driver*)driver)->getDongleAuthRequired()) ||
			(inputMode == INPUT_MODE_PS5 && ((PS5ModeDriver*)driver)->getDongleAuthRequired())) {
			return false;
		}
	}

	const bool saved = ConfigUtils::save(config);
	// Keep the active profile (its pins and macros) in the library in step
	syncActiveProfileToLibrary();
	return saved;
}

void Storage::ResetSettings()
{
	EEPROM.reset();
	watchdog_reboot(0, SRAM_END, 2000);
}

bool Storage::setProfile(const uint32_t profileNum)
{
	// Any profile in the library can be selected; the switch itself (loading its pins and
	// macros from flash) happens in setFunctionalPinMappings(), triggered from gp2040.cpp
	if (profileNum >= 1 && profileNum <= 0xFFFF && ProfileLibrary::getInstance().exists((uint16_t)profileNum)) {
		this->config.gamepadOptions.profileNumber = profileNum;
		return true;
	}
	// before the library exists (should not happen after init) only the base profile is valid
	if (profileNum == 1) {
		this->config.gamepadOptions.profileNumber = 1;
		return true;
	}
	return false;
}

void Storage::nextProfile()
{
	ProfileLibrary& library = ProfileLibrary::getInstance();
	setProfile(library.nextId((uint16_t)config.gamepadOptions.profileNumber));
}
void Storage::previousProfile()
{
	ProfileLibrary& library = ProfileLibrary::getInstance();
	setProfile(library.previousId((uint16_t)config.gamepadOptions.profileNumber));
}

/**
 * @brief Return the current profile label.
 */
char* Storage::currentProfileLabel() {
	if (activeLibraryId >= 2 && config.profileOptions.gpioMappingsSets_count > 0)
		return this->config.profileOptions.gpioMappingsSets[0].profileLabel;
	return this->config.gpioMappings.profileLabel;
}

void Storage::setInvertedPins(const GpioMappings& mappings)
{
	invertedPins = 0;
	if (!mappings.pinInversionEnabled)
		return;
	for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
		if (ConfigUtils::isPinInverted(mappings, pin) && functionalPinMappings[pin].action > 0)
			invertedPins |= Mask_t{1} << pin;
	}
}

Mask_t __not_in_flash_func(Storage::getPressedGpios)() const
{
	return ~gpio_get_all64() ^ invertedPins;
}

void Storage::setFunctionalPinMappings()
{
	GpioMappings* profile = nullptr;

	// Switching profile: bring in its pins and macros from the library
	if (config.gamepadOptions.profileNumber != activeLibraryId) {
		if (!loadLibraryProfile((uint16_t)config.gamepadOptions.profileNumber)) {
			config.gamepadOptions.profileNumber = 1;
			loadLibraryProfile(1);
		}
	}

	if (config.gamepadOptions.profileNumber >= 2 &&
			config.profileOptions.gpioMappingsSets_count > 0 &&
			config.profileOptions.gpioMappingsSets[0].enabled) {
		profile = &config.profileOptions.gpioMappingsSets[0];
	}
	GpioMappingInfo* alts = profile ? profile->pins : nullptr;
	activeKeyboardMapping = profile ? &profile->keyboardMapping : &config.keyboardMapping;
	activeProfileMappings = profile ? profile : &config.gpioMappings;

	for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
		// assign the functional pin to the profile pin if:
		// 1: there was a profile to load
		// 2: the new action isn't RESERVED or ASSIGNED_TO_ADDON (profiles can't affect special addons)
		// 3: the old action isn't RESERVED or ASSIGNED_TO_ADDON (profiles can't affect special addons)
		// else use whatever is in the core mapping
		if (alts != nullptr &&
				alts[pin].action != GpioAction::RESERVED &&
				alts[pin].action != GpioAction::ASSIGNED_TO_ADDON &&
				this->config.gpioMappings.pins[pin].action != GpioAction::RESERVED &&
				this->config.gpioMappings.pins[pin].action != GpioAction::ASSIGNED_TO_ADDON) {
			functionalPinMappings[pin] = alts[pin];
		} else {
			functionalPinMappings[pin] = this->config.gpioMappings.pins[pin];
		}
	}
	applyTournamentPinRules();
	setInvertedPins(profile ? *profile : config.gpioMappings);
}

// Tournament profile: only plain buttons stay mapped (no turbo, macro, mode-switch or combo pins),
// and a button mapped to more than one pin keeps only its first pin. Cut pins are remembered
// so the screen can list them.
void Storage::applyTournamentPinRules()
{
	tournamentCutPins = 0;
	if (!activeTournament) return;

	auto isPlainButton = [](GpioAction a) {
		return (a >= GpioAction::BUTTON_PRESS_UP && a <= GpioAction::BUTTON_PRESS_R3) ||
			(a >= GpioAction::BUTTON_PRESS_DDI_UP && a <= GpioAction::BUTTON_PRESS_DDI_RIGHT) ||
			(a >= GpioAction::BUTTON_PRESS_A3 && a <= GpioAction::BUTTON_PRESS_E12);
	};

	uint64_t seenActions = 0; // one bit per plain-button action value (all < 64)
	for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
		const GpioAction action = functionalPinMappings[pin].action;
		if (action <= GpioAction::ASSIGNED_TO_ADDON) continue; // none / reserved / add-on pins
		if (!isPlainButton(action)) {
			functionalPinMappings[pin].action = GpioAction::NONE;
			tournamentCutPins |= Mask_t{1} << pin;
			continue;
		}
		const uint64_t bit = uint64_t{1} << (uint32_t)action;
		if (seenActions & bit) {
			functionalPinMappings[pin].action = GpioAction::NONE;
			tournamentCutPins |= Mask_t{1} << pin;
		} else {
			seenActions |= bit;
		}
	}
}

/**
 * @brief constructs a temporary pin-mapping in order to correctly initialize GPIO pins before
 * selecting input mode at boot
 */
void Storage::setBootModeFunctionalPinMappings()
{
	BootModeOptions& bootModeOptions = getBootModeOptions();
	if (!bootModeOptions.enabled) {
		return;
	}
	// Relying on the assumption that all profiles share same set of RESERVED/ASSIGNED_TO_ADDON pins
	GpioMappingInfo* pins = getGpioMappings().pins;

	Mask_t mask = bootModeOptions.webConfigPinMask | bootModeOptions.usbModePinMask;
	for (size_t i = 0; i < bootModeOptions.inputModeMappings_count; i++) {
		const InputModeMapping& mapping = bootModeOptions.inputModeMappings[i];
		if (mapping.pinMask <= 0) {
			continue;
		}
		mask |= static_cast<Mask_t>(mapping.pinMask);
	}

	for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
		if (pins[pin].action != GpioAction::RESERVED &&
			pins[pin].action != GpioAction::ASSIGNED_TO_ADDON &&
			(mask & (1ULL << pin)))
		{
			// Just setting an arbitrary non-zero action
			functionalPinMappings[pin].action = GpioAction::BUTTON_PRESS_A1;
		}
	}
	setInvertedPins(getGpioMappings());
}

void Storage::SetGamepad(Gamepad * newpad)
{
	gamepad = newpad;
}

Gamepad * __not_in_flash_func(Storage::GetGamepad)()
{
	return gamepad;
}

void Storage::SetProcessedGamepad(Gamepad * newpad)
{
	processedGamepad = newpad;
}

Gamepad * __not_in_flash_func(Storage::GetProcessedGamepad)()
{
	return processedGamepad;
}
