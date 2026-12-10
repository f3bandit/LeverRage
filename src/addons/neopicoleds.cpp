/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2021 Jason Skuby (mytechtoybox.com)
 */

#include "animationstation.h"
#include "storagemanager.h"
#include "NeoPico.h"
#include "pixel.h"
#include "playerleds.h"
#include "gp2040.h"
#include "addons/neopicoleds.h"
#include "addons/pleds.h"
#include "addons/turbo.h"
#include "usbdriver.h"
#include "enums.h"
#include "helper.h"
#include "hostlighting.h"
#include "animation.h"



static std::vector<uint8_t> EMPTY_VECTOR;

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//Player LEDs ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

// Move to Proto Enums
typedef enum
{
    XINPUT_PLED_OFF       = 0x00, // All off
    XINPUT_PLED_BLINKALL  = 0x01, // All blinking
    XINPUT_PLED_FLASH1    = 0x02, // 1 flashes, then on
    XINPUT_PLED_FLASH2    = 0x03, // 2 flashes, then on
    XINPUT_PLED_FLASH3    = 0x04, // 3 flashes, then on
    XINPUT_PLED_FLASH4    = 0x05, // 4 flashes, then on
    XINPUT_PLED_ON1       = 0x06, // 1 on
    XINPUT_PLED_ON2       = 0x07, // 2 on
    XINPUT_PLED_ON3       = 0x08, // 3 on
    XINPUT_PLED_ON4       = 0x09, // 4 on
    XINPUT_PLED_ROTATE    = 0x0A, // Rotating (e.g. 1-2-4-3)
    XINPUT_PLED_BLINK     = 0x0B, // Blinking*
    XINPUT_PLED_SLOWBLINK = 0x0C, // Slow blinking*
    XINPUT_PLED_ALTERNATE = 0x0D, // Alternating (e.g. 1+4-2+3), then back to previous*
} XInputPLEDPattern;

// TODO: Make this a helper function
// Animation Helper for Player LEDs
PLEDAnimationState getXInputAnimationNEOPICO(uint16_t ledState)
{
    PLEDAnimationState animationState =
    {
        .state = 0,
        .animation = PLED_ANIM_NONE,
        .speed = PLED_SPEED_OFF,
    };

    switch (ledState)
    {
        case XINPUT_PLED_BLINKALL:
        case XINPUT_PLED_ROTATE:
        case XINPUT_PLED_BLINK:
        case XINPUT_PLED_SLOWBLINK:
        case XINPUT_PLED_ALTERNATE:
            animationState.state = (PLED_STATE_LED1 | PLED_STATE_LED2 | PLED_STATE_LED3 | PLED_STATE_LED4);
            animationState.animation = PLED_ANIM_BLINK;
            animationState.speed = PLED_SPEED_FAST;
            break;

        case XINPUT_PLED_FLASH1:
        case XINPUT_PLED_ON1:
            animationState.state = PLED_STATE_LED1;
            animationState.animation = PLED_ANIM_SOLID;
            animationState.speed = PLED_SPEED_OFF;
            break;

        case XINPUT_PLED_FLASH2:
        case XINPUT_PLED_ON2:
            animationState.state = PLED_STATE_LED2;
            animationState.animation = PLED_ANIM_SOLID;
            animationState.speed = PLED_SPEED_OFF;
            break;

        case XINPUT_PLED_FLASH3:
        case XINPUT_PLED_ON3:
            animationState.state = PLED_STATE_LED3;
            animationState.animation = PLED_ANIM_SOLID;
            animationState.speed = PLED_SPEED_OFF;
            break;

        case XINPUT_PLED_FLASH4:
        case XINPUT_PLED_ON4:
            animationState.state = PLED_STATE_LED4;
            animationState.animation = PLED_ANIM_SOLID;
            animationState.speed = PLED_SPEED_OFF;
            break;

        default:
            break;
    }

    return animationState;
}

PLEDAnimationState getXBoneAnimationNEOPICO(Gamepad * gamepad)
{
    PLEDAnimationState animationState =
    {
        .state = (PLED_STATE_LED1 | PLED_STATE_LED2 | PLED_STATE_LED3 | PLED_STATE_LED4),
        .animation = PLED_ANIM_OFF
    };

    if ( gamepad->auxState.playerID.ledValue == 1 ) {
        animationState.animation = PLED_ANIM_SOLID;
    }

    return animationState;
}

PLEDAnimationState getPS3AnimationNEOPICO(uint16_t ledState)
{
    const uint8_t ps3LEDs[10][4] = {
        { 0x01, 0x00, 0x00, 0x00 },
        { 0x00, 0x01, 0x00, 0x00 },
        { 0x00, 0x00, 0x01, 0x00 },
        { 0x00, 0x00, 0x00, 0x01 },
        { 0x01, 0x00, 0x00, 0x01 },
        { 0x00, 0x01, 0x00, 0x01 },
        { 0x00, 0x00, 0x01, 0x01 },
        { 0x01, 0x00, 0x01, 0x01 },
        { 0x00, 0x01, 0x01, 0x01 },
        { 0x01, 0x01, 0x01, 0x01 }
    };

    PLEDAnimationState animationState =
    {
        .state = 0,
        .animation = PLED_ANIM_NONE,
        .speed = PLED_SPEED_OFF,
    };

    uint8_t ledNumber = ledState & 0x0F;
    if (ledNumber > 0 && ledNumber <= 10) {
        if (ps3LEDs[ledNumber-1][0] == 0x01) animationState.state |= PLED_STATE_LED1;
        if (ps3LEDs[ledNumber-1][1] == 0x01) animationState.state |= PLED_STATE_LED2;
        if (ps3LEDs[ledNumber-1][2] == 0x01) animationState.state |= PLED_STATE_LED3;
        if (ps3LEDs[ledNumber-1][3] == 0x01) animationState.state |= PLED_STATE_LED4;
    }

    if (animationState.state != 0) {
        animationState.animation = PLED_ANIM_SOLID;
        animationState.speed = PLED_SPEED_OFF;
    } else {
        animationState.state = 0;
        animationState.animation = PLED_ANIM_OFF;
        animationState.speed = PLED_SPEED_OFF;
    }

    return animationState;
}

PLEDAnimationState getPS4AnimationNEOPICO(uint32_t flashOn, uint32_t flashOff)
{
    PLEDAnimationState animationState =
    {
        .state = (PLED_STATE_LED1 | PLED_STATE_LED2 | PLED_STATE_LED3 | PLED_STATE_LED4),
        .animation = PLED_ANIM_SOLID,
        .speed = PLED_SPEED_OFF,
    };

    if (flashOn > 0 || flashOff > 0) {
        animationState.animation = PLED_ANIM_BLINK_CUSTOM;
        animationState.speedOn = flashOn;
        animationState.speedOff = flashOff;
    }

    return animationState;
}

PLEDAnimationState getSwitchProAnimationNEOPICO(uint16_t ledState)
{
    PLEDAnimationState animationState =
    {
        .state = 0,
        .animation = PLED_ANIM_NONE,
        .speed = PLED_SPEED_OFF,
    };

    if (ledState != 0) {
        uint8_t ledNumber = ledState & 0x0F;
        if (ledNumber & 0x01) animationState.state |= PLED_STATE_LED1;
        if (ledNumber & 0x02) animationState.state |= PLED_STATE_LED2;
        if (ledNumber & 0x04) animationState.state |= PLED_STATE_LED3;
        if (ledNumber & 0x08) animationState.state |= PLED_STATE_LED4;
    }

    if (animationState.state != 0) {
        animationState.animation = PLED_ANIM_SOLID;
        animationState.speed = PLED_SPEED_OFF;
    } else {
        animationState.state = 0;
        animationState.animation = PLED_ANIM_OFF;
        animationState.speed = PLED_SPEED_OFF;
    }

    return animationState;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//END Player LEDs ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//RBG LEDs ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////
//GP Addon functions
///////////////////////////////////

bool NeoPicoLEDAddon::available() {
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
    return isValidPin(ledOptions.dataPin);
}

void NeoPicoLEDAddon::setup() {
    // Set Default LED Options
	AnimationStation & AnimStation = AnimationStation::getInstance();
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
	turnOffWhenSuspended = ledOptions.turnOffWhenSuspended;

	// Setup our aux state player ID sensors
    Gamepad * gamepad = Storage::getInstance().GetProcessedGamepad();
    gamepad->auxState.playerID.enabled = true;
    gamepad->auxState.sensors.statusLight.enabled = true;

    if ( ledOptions.pledType == PLED_TYPE_RGB ) {
        neoPLEDs = new NeoPicoPlayerLEDs();
    }

	AnimStation.InitSettings();
	configureLEDs();

	EventManager::getInstance().registerEventHandler(GP_EVENT_SYSTEM_REBOOT, GPEVENT_CALLBACK(this->handleSystemReboot(event)), this);

	// Host Lighting reads this layout while its interface exists; it is
	// final before core 0 starts USB
	HostLighting::getInstance().registerLights(RGBLights, (uint16_t)(1000 / intervalMS));

	// Next Run
    nextRunTime = make_timeout_time_ms(0); // Reset timeout
}

void NeoPicoLEDAddon::process()
{
	AnimationStation & AnimStation = AnimationStation::getInstance();
	if(AnimStation.getRestartLeds() == true)
	{
		//Save off test mode selected profile so we can restore it after the restart
		int8_t savedMode = AnimStation.GetMode();

		AnimStation.Clear();
		neopico.Clear();
		neopico.Show();
		AnimStation.InitSettings();
		configureLEDs();

		HostLighting::getInstance().registerLights(RGBLights, (uint16_t)(1000 / intervalMS));

		//Restore saved profile if applicable
		if(AnimStation.getTestMode() != AnimationStationTestMode::AnimationStation_TestModeDisableTestMode)
			AnimStation.SetMode(savedMode);

		// Remove restart led flag
		AnimStation.setRestartLeds(false);
	}

	//Check we have LEDs enabled and is it time to update
	const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
	if (!isValidPin(ledOptions.dataPin) || !time_reached(this->nextRunTime))
		return;

	//Handle player leds (player id lights)
    Gamepad * gamepad = Storage::getInstance().GetProcessedGamepad();
	if (ledOptions.pledType == PLED_TYPE_RGB) {
        if (gamepad->auxState.playerID.enabled && gamepad->auxState.playerID.active) {
            switch (gamepad->getOptions().inputMode) {
                case INPUT_MODE_XINPUT:
                    animationState = getXInputAnimationNEOPICO(gamepad->auxState.playerID.ledValue);
                    break;
                case INPUT_MODE_PS3:
                    animationState = getPS3AnimationNEOPICO(gamepad->auxState.playerID.ledValue);
                    break;
                case INPUT_MODE_PS4:
                case INPUT_MODE_PS5:
                    animationState = getPS4AnimationNEOPICO(gamepad->auxState.playerID.ledBlinkOn, gamepad->auxState.playerID.ledBlinkOff);
                    break;
                case INPUT_MODE_XBONE:
                    animationState = getXBoneAnimationNEOPICO(gamepad);
                    break;
                case INPUT_MODE_SWITCH_PRO:
                case INPUT_MODE_SWITCH2_PRO:
                    animationState = getSwitchProAnimationNEOPICO(gamepad->auxState.playerID.ledValue);
                    break;
                default:
                    break;
            }
        }

        if (neoPLEDs != nullptr && animationState.animation != PLED_ANIM_NONE) {
            neoPLEDs->animate(animationState);
        }
    }

	//Check for button combos that change animation settings
	GamepadHotkey action = ProcessAnimationHotkeys(gamepad);
	AnimStation.HandleEvent(action);

	//Check each light's own input (GPIO pin or HE sensor) so inputs sharing a gamepad button light separately
	const Mask_t gpioValues = Storage::getInstance().GetGamepad()->debouncedGpio;
	const uint32_t heValues = gamepad->state.heTriggers;
	pressedInputs.clear();
	for(const Light& thisLight : RGBLights.AllLights)
	{
		if(thisLight.InputKey < 0)
			continue;

		bool isPressed = false;
		switch(thisLight.InputSource)
		{
			case LightInputSource::LightInputSource_GPIO:       isPressed = isValidPin(thisLight.InputIndex) && ((gpioValues >> thisLight.InputIndex) & 1ULL); break;
			case LightInputSource::LightInputSource_HallEffect: isPressed = thisLight.InputIndex < 32 && ((heValues >> thisLight.InputIndex) & 1u); break;
			default: break;
		}
		if(isPressed)
			pressedInputs.push_back(thisLight.InputKey);
	}
	AnimStation.HandlePressedPins(pressedInputs);

	//Still need to check logical buttons so that we can trigger special moves (coming later)
	uint32_t buttonState = gamepad->state.dpad << 16 | gamepad->state.buttons;
	AnimStation.HandlePressedButtons(buttonState);

	//Update idle and button animations
	AnimStation.Animate();

	//check if need to turn off due to usb suspension
	if (turnOffWhenSuspended && get_usb_suspended()) {
		AnimStation.DimBrightnessTo0();
	} else {
		AnimStation.ApplyBrightnessStepValue();
	}

	//Grab led values this frame
	AnimStation.ApplyBrightness(frame);

	UpdatePlayerLEDs();
	UpdateTurboLED();

	// Host Lighting applies host animation, speed and brightness requests,
	// then a live host frame over the animations
	HostLighting::getInstance().render(AnimStation, frame, neopico.GetFormat());

	//Set led values out to the actual leds
	neopico.SetFrame(frame);
	neopico.Show();

	//queue up next frame time
	this->lastRunTime = get_absolute_time();
	this->nextRunTime = make_timeout_time_ms(NeoPicoLEDAddon::intervalMS);
}

///////////////////////////////////
// Player leds if in RGB mode
///////////////////////////////////

void NeoPicoLEDAddon::UpdatePlayerLEDs()
{
	AnimationStation & AnimStation = AnimationStation::getInstance();
	const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
    Gamepad * gamepad = Storage::getInstance().GetProcessedGamepad();

	// Apply the player LEDs to our first 4 leds if we're in NEOPIXEL mode
    if (ledOptions.pledType == PLED_TYPE_RGB)
	{
  		for(unsigned int lightIndex = 0; lightIndex < RGBLights.AllLights.size(); ++lightIndex)
		{
			if(RGBLights.AllLights[lightIndex].Type >= LightType::LightType_Player1Light && RGBLights.AllLights[lightIndex].Type <= LightType::LightType_Player4Light)
			{
				//Get player Id
				int playerId = RGBLights.AllLights[lightIndex].PlayerLightIndex;
				if(playerId >= 0 && playerId < 4)
				{
					float level = (static_cast<float>(PLED_MAX_LEVEL - neoPLEDs->getLedLevels()[playerId]) / static_cast<float>(PLED_MAX_LEVEL));
					float brightness = AnimStation.GetNormalisedBrightness() * level;
					uint32_t valueToApply;

					if (gamepad->auxState.sensors.statusLight.enabled && gamepad->auxState.sensors.statusLight.active) 
					{
						valueToApply = (RGB(gamepad->auxState.sensors.statusLight.color.red, gamepad->auxState.sensors.statusLight.color.green, gamepad->auxState.sensors.statusLight.color.blue)).value(neopico.GetFormat(), brightness);
					} 
					else 
					{
						RGB pledCol = AnimStation.StaticGetNonPressedColorForLight(&RGBLights, lightIndex);
						valueToApply = pledCol.value(neopico.GetFormat(), brightness);
					}
					
					for(uint8_t index = RGBLights.AllLights[lightIndex].FirstLedIndex; index < (RGBLights.AllLights[lightIndex].FirstLedIndex + RGBLights.AllLights[lightIndex].LedsPerLight); ++index)
					{
            		    frame[index] = valueToApply;
					}
				}
			}
		}
    }
}

///////////////////////////////////
// Turbo led if in RGB mode
///////////////////////////////////

void NeoPicoLEDAddon::UpdateTurboLED()
{
	AnimationStation & AnimStation = AnimationStation::getInstance();
    Gamepad * gamepad = Storage::getInstance().GetProcessedGamepad();
	// Get turbo options (turbo RGB led)
    const TurboOptions& turboOptions = Storage::getInstance().getAddonOptions().turboOptions;

    // Turbo LED is a separate RGB that is on if turbo is on, and off if its off
    if ( turboOptions.turboLedType == PLED_TYPE_RGB )  // RGB or PWM?
	{
        if ( gamepad->auxState.turbo.activity == 1)  // Turbo is on (active sensor)
		{
            float brightness = AnimStation.GetNormalisedBrightness();

  			for(unsigned int lightIndex = 0; lightIndex < RGBLights.AllLights.size(); ++lightIndex)
			{
				if(RGBLights.AllLights[lightIndex].Type == LightType::LightType_Turbo)
				{
					for(uint8_t index = RGBLights.AllLights[lightIndex].FirstLedIndex; index < (RGBLights.AllLights[lightIndex].FirstLedIndex + RGBLights.AllLights[lightIndex].LedsPerLight); ++index)
					{
						RGB turboCol = AnimStation.StaticGetNonPressedColorForLight(&RGBLights, lightIndex);
            		    frame[index] = turboCol.value(neopico.GetFormat(), brightness);
					}
				}
			}
        }
    }
}

#define CHECK_LIGHT_DATA(NAME, COUNT) \
    constexpr unsigned char lightData##NAME[] = { LIGHT_DATA_##NAME }; \
    static_assert(sizeof(lightData##NAME) == ((COUNT) == 0 ? LIGHT_DATA_ENTRY_SIZE : (COUNT) * LIGHT_DATA_ENTRY_SIZE), \
        "LIGHT_DATA entries need 7 values (..., type, input source) and must match LIGHT_DATA_SIZE")
namespace {
CHECK_LIGHT_DATA(DEFAULT, LIGHT_DATA_SIZE_DEFAULT);
CHECK_LIGHT_DATA(1, LIGHT_DATA_SIZE_1);
CHECK_LIGHT_DATA(2, LIGHT_DATA_SIZE_2);
CHECK_LIGHT_DATA(3, LIGHT_DATA_SIZE_3);
CHECK_LIGHT_DATA(4, LIGHT_DATA_SIZE_4);
CHECK_LIGHT_DATA(5, LIGHT_DATA_SIZE_5);
CHECK_LIGHT_DATA(6, LIGHT_DATA_SIZE_6);
CHECK_LIGHT_DATA(7, LIGHT_DATA_SIZE_7);
}

const unsigned char* boardDefaultLightData(uint16_t& count)
{
#ifdef GP2040_UNIFIED
	uint16_t bytes = 0;
	const unsigned char* data = BoardDefaults::blob(BD_ID("LIGHT_DATA_DEFAULT"), bytes);
	count = data ? bytes / LIGHT_DATA_ENTRY_SIZE : 0;
	return data;
#else
	static const unsigned char data[] = { LIGHT_DATA_DEFAULT };
	count = (strcmp("", LIGHT_DATA_NAME_DEFAULT) != 0) ? LIGHT_DATA_SIZE_DEFAULT : 0;
	return count ? data : nullptr;
#endif
}

void NeoPicoLEDAddon::configureLEDs()
{
	AnimationStation & AnimStation = AnimationStation::getInstance();
	LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
	AnimationOptions& animOptions = Storage::getInstance().getAnimationOptions();

	//New grid based setup
	if(ledOptions.lightClusterDataInitialised == false)
	{
		ledOptions.lightClusterDataInitialised = true;

		// the board's light positions (boards without LEDs have none)
		uint16_t lightCount = 0;
		const unsigned char* lightData = boardDefaultLightData(lightCount);
		if (lightData)
			AnimStation.AssignLedPreset(lightData, lightCount * LIGHT_DATA_ENTRY_SIZE);

		EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
	}

	GenerateLights();
	ledCount = RGBLights.GetLedCount();

	if (ledOptions.pledType == PLED_TYPE_RGB && PLED_COUNT > 0)
	{
	    int32_t pledIndexes[] = { ledOptions.pledIndex1, ledOptions.pledIndex2, ledOptions.pledIndex3, ledOptions.pledIndex4 };
        for (int i = 0; i < PLED_COUNT; i++)
		{
			if(pledIndexes[i] >= 0 && pledIndexes[i] < FRAME_MAX && pledIndexes[i] > ledCount)
				ledCount = pledIndexes[i];
		}
	}

	// Setup neo pico (once only)
	if(!bHasSetupNeoPico)
	{
		bHasSetupNeoPico = true;
		neopico.Setup(ledOptions.dataPin, ledCount, static_cast<LEDFormat>(ledOptions.ledFormat), pio1, 0);
		neopico.Off();
	}
	else
	{
		neopico.ChangeNumPixels(ledCount);
	}

	AnimStation.SetFormat(static_cast<LEDFormat>(ledOptions.ledFormat));
	AnimStation.SetMaxBrightness(ledOptions.brightnessMaximum);
	AnimStation.SetBrightnessStepValue(animOptions.brightness);
	AnimStation.SetLights(RGBLights);
	// Settings saved during an LED preview may hold the test profile; fall back to the first profile
	if (animOptions.baseProfileIndex < -1 || animOptions.baseProfileIndex >= MAX_ANIMATION_PROFILES)
		animOptions.baseProfileIndex = 0;
	AnimStation.SetMode(animOptions.baseProfileIndex);
}

////////////////////////////////////////////
//New RGBLight setups
////////////////////////////////////////////

void NeoPicoLEDAddon::GenerateLights()
{
	int minX = -1;
	int minY = -1;

	LEDOptions& ledOptions = Storage::getInstance().getLedOptions();

	std::vector<Light> generatedLights;
	for(int index = 0; index < (int)ledOptions.lightClusterData_count; ++index)
	{
		int ledIndex = (ledOptions.lightClusterData[index].lightLocationData) & 0xFF;
		int ledCount = (ledOptions.lightClusterData[index].lightLocationData >> 8) & 0xFF;
		// Lights index frame[FRAME_MAX] unchecked: drop a light that starts past the
		// frame and trim one that runs off its end
		if(ledIndex >= FRAME_MAX)
			continue;
		if(ledIndex + ledCount > FRAME_MAX)
			ledCount = FRAME_MAX - ledIndex;
		int posX = (ledOptions.lightClusterData[index].lightLocationData >> 16) & 0xFF;
		int posY = (ledOptions.lightClusterData[index].lightLocationData >> 24) & 0xFF;
		int gpioPin = (ledOptions.lightClusterData[index].lightTypeData) & 0xFF;
		int ledType = (ledOptions.lightClusterData[index].lightTypeData >> 8) & 0xFF;
		LightInputSource inputSource = LightInputSource::LightInputSource_GPIO;
		if(ledType == LightType::LightType_ActionButton)
			inputSource = (LightInputSource)((ledOptions.lightClusterData[index].lightTypeData >> 16) & 0xFF);
		//Data format = {first led index, leds on this light, xcoord, ycoord, GPIO pin/input index, Type}
		LightPosition newLightPos (posX, posY);
		Light newLight (ledIndex,
						ledCount,
						newLightPos,
						gpioPin,
						(LightType)ledType,
						inputSource);

		//Update mins
		if(minX == -1 || newLight.Position.XPosition < minX)
			minX = newLight.Position.XPosition;
		if(minY == -1 || newLight.Position.YPosition < minY)
			minY = newLight.Position.YPosition;

		generatedLights.push_back(newLight);
	}

	//Strip Empty rows and coloums on left and top side
	for(int index = 0; index < (int)generatedLights.size(); ++index)
	{
		generatedLights[index].Position.XPosition -= minX;
		generatedLights[index].Position.YPosition -= minY;
	}

	RGBLights.Setup(generatedLights);
	pressedInputs.reserve(RGBLights.AllLights.size());
}

////////////////////////////////////////////
//Helper functions
////////////////////////////////////////////

GamepadHotkey NeoPicoLEDAddon::ProcessAnimationHotkeys(Gamepad *gamepad)
{
	GamepadHotkey action = HOTKEY_LEDS_NONE;

	if (gamepad->pressedS1() && gamepad->pressedS2())
	{
		if (gamepad->pressedB3())
		{
			action = HOTKEY_LEDS_PROFILE_UP;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_B3 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedB1())
		{
			action = HOTKEY_LEDS_PROFILE_DOWN;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_B1 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedB4())
		{
			action = HOTKEY_LEDS_BRIGHTNESS_UP;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_B4 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedB2())
		{
			action = HOTKEY_LEDS_BRIGHTNESS_DOWN;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_B2 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedR1())
		{
			action = HOTKEY_LEDS_PARAMETER_CYCLE;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_R1 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedR2())
		{
			action = HOTKEY_LEDS_CASE_PARAMETER_CYCLE;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_R2 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedL1())
		{
			action = HOTKEY_LEDS_PRESS_PARAMETER_CYCLE;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_L1 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
		else if (gamepad->pressedL2())
		{
			action = HOTKEY_LEDS_PARAMETER_UNUSED;
			gamepad->state.buttons &= ~(GAMEPAD_MASK_L2 | GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2);
		}
	}

	return action;
}

void NeoPicoLEDAddon::handleSystemReboot(GPEvent* e) {
	neopico.Clear();
	neopico.Show();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//END RBG LEDs ///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////
