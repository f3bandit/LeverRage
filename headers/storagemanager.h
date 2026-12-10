 /*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef STORAGE_H_
#define STORAGE_H_

#include <stdint.h>
#include "NeoPico.h"
#include "FlashPROM.h"

#include "enums.h"
#include "helper.h"
#include "gamepad.h"

#include "config.pb.h"
#include <atomic>
#include "pico/critical_section.h"
#include "eventmanager.h"
#include "GPStorageSaveEvent.h"

// Storage manager for board, LED options, and thread-safe settings
class Storage {
public:
	Storage(Storage const&) = delete;
	void operator=(Storage const&)  = delete;
	static Storage& getInstance() // Thread-safe storage ensures cross-thread talk
	{
		static Storage instance;
		return instance;
	}

	Config& getConfig() { return config; }
	GamepadOptions& getGamepadOptions() { return config.gamepadOptions; }
	HotkeyOptions& getHotkeyOptions() { return config.hotkeyOptions; }
	ForcedSetupOptions& getForcedSetupOptions() { return config.forcedSetupOptions; }
	PinMappings& getDeprecatedPinMappings() { return config.deprecatedPinMappings; }
	GpioMappings& getGpioMappings() { return config.gpioMappings; }
	KeyboardMapping& getKeyboardMapping() { return config.keyboardMapping; }
	KeyboardMapping& getActiveKeyboardMapping() { return *activeKeyboardMapping; }
	GpioMappings& getActiveProfileMappings() { return *activeProfileMappings; }
	DisplayOptions& getDisplayOptions() { return config.displayOptions; }
	LEDOptions& getLedOptions() { return config.ledOptions; }
	AddonOptions& getAddonOptions() { return config.addonOptions; }
	AnimationOptions& getAnimationOptions() { return config.animationOptions; }
	ProfileOptions& getProfileOptions() { return config.profileOptions; }
	GpioMappingInfo* getProfilePinMappings() { return functionalPinMappings; }
	Mask_t getPressedGpios() const;
	PeripheralOptions& getPeripheralOptions() { return config.peripheralOptions; }
	BootModeOptions& getBootModeOptions() { return config.bootModeOptions; }

	void init();
	bool save();
	bool save(const bool force);

	void SetGamepad(Gamepad *); 		// MPGS Gamepad Get/Set
	Gamepad * GetGamepad();

	void SetProcessedGamepad(Gamepad *); // MPGS Processed Gamepad Get/Set
	Gamepad * GetProcessedGamepad();

	bool setProfile(const uint32_t);		// profile support for multiple mappings
	void nextProfile();
	void previousProfile();
	void setFunctionalPinMappings();
	void setBootModeFunctionalPinMappings();
	char* currentProfileLabel();

	// Profile library: every profile (pins + its own macros) lives in flash; only the
	// active one is loaded into RAM (base pins stay in config.gpioMappings, an active
	// alternate profile is loaded into profileOptions.gpioMappingsSets[0]).
	bool loadLibraryProfile(uint16_t id);
	bool syncActiveProfileToLibrary();
	void fillProfileOptionsFromLibrary(ProfileOptions& out);
	bool storeProfileOptionsToLibrary(const ProfileOptions& in);
	uint16_t getActiveLibraryId() const { return activeLibraryId; }
	bool isTournamentProfile() const { return activeTournament; }
	SOCDMode getTournamentSocdMode() const { return activeTournamentSocd; }
	bool tournamentExitWebConfigOnly() const { return activeTournamentExitWebConfigOnly; }
	Mask_t getTournamentCutPins() const { return tournamentCutPins; }

	void ResetSettings(); 				// EEPROM Reset Feature

	uint32_t GetFlashSize() { return systemFlashSize; }

private:
	Storage() {}
	bool CONFIG_MODE = false; 			// Config mode (boot)
	Gamepad * gamepad = nullptr;    		// Gamepad data
	Gamepad * processedGamepad = nullptr; // Gamepad with ONLY processed data
	uint8_t featureData[32]; // USB X-Input Feature Data
	Config config;
	GpioMappingInfo functionalPinMappings[NUM_BANK0_GPIOS];
	KeyboardMapping* activeKeyboardMapping = &config.keyboardMapping;
	GpioMappings* activeProfileMappings = &config.gpioMappings;
	Mask_t invertedPins = 0;
	void setInvertedPins(const GpioMappings& mappings);
	uint32_t systemFlashSize;
	uint16_t activeLibraryId = 0;
	bool activeTournament = false;
	uint32_t activeDeviceId = 0;
	SOCDMode activeTournamentSocd = SOCD_MODE_NEUTRAL;
	bool activeTournamentExitWebConfigOnly = false;
	Mask_t tournamentCutPins = 0;
	void applyTournamentPinRules();
	void migrateProfileLibrary();
};

#endif
