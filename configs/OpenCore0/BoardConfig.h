/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

#ifndef PICO_BOARD_CONFIG_H_
#define PICO_BOARD_CONFIG_H_

#include "enums.pb.h"

#define BOARD_CONFIG_LABEL "Open_Core0"

// Main pin mapping Configuration
//                          // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
#define GPIO_PIN_12 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
#define GPIO_PIN_10 GpioAction::BUTTON_PRESS_DOWN   // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
#define GPIO_PIN_11 GpioAction::BUTTON_PRESS_RIGHT  // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
#define GPIO_PIN_09 GpioAction::BUTTON_PRESS_LEFT   // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
#define GPIO_PIN_13 GpioAction::BUTTON_PRESS_B1     // B1     | A      | B       | Cross    | 2      | K1     |
#define GPIO_PIN_14 GpioAction::BUTTON_PRESS_B2     // B2     | B      | A       | Circle   | 3      | K2     |
#define GPIO_PIN_15 GpioAction::BUTTON_PRESS_R2     // R2     | RT     | ZR      | R2       | 8      | K3     |
#define GPIO_PIN_16 GpioAction::BUTTON_PRESS_L2     // L2     | LT     | ZL      | L2       | 7      | K4     |
#define GPIO_PIN_17 GpioAction::BUTTON_PRESS_B3     // B3     | X      | Y       | Square   | 1      | P1     |
#define GPIO_PIN_18 GpioAction::BUTTON_PRESS_B4     // B4     | Y      | X       | Triangle | 4      | P2     |
#define GPIO_PIN_19 GpioAction::BUTTON_PRESS_R1     // R1     | RB     | R       | R1       | 6      | P3     |
#define GPIO_PIN_20 GpioAction::BUTTON_PRESS_L1     // L1     | LB     | L       | L1       | 5      | P4     |
#define GPIO_PIN_06 GpioAction::BUTTON_PRESS_S1     // S1     | Back   | Minus   | Select   | 9      | Coin   |
#define GPIO_PIN_07 GpioAction::BUTTON_PRESS_S2     // S2     | Start  | Plus    | Start    | 10     | Start  |
#define GPIO_PIN_03 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
#define GPIO_PIN_02 GpioAction::BUTTON_PRESS_R3     // R3     | RS     | RS      | R3       | 12     | RS     |
#define GPIO_PIN_05 GpioAction::BUTTON_PRESS_A1     // A1     | Guide  | Home    | PS       | 13     | ~      |
#define GPIO_PIN_04 GpioAction::BUTTON_PRESS_A2     // A2     | ~      | Capture | ~        | 14     | ~      |
#define GPIO_PIN_26 GpioAction::BUTTON_PRESS_FN     // FN
#define GPIO_PIN_21 GpioAction::SUSTAIN_FOCUS_MODE

// Setting GPIO pins to assigned by add-on
//
#define GPIO_PIN_00 GpioAction::ASSIGNED_TO_ADDON
#define GPIO_PIN_01 GpioAction::ASSIGNED_TO_ADDON
#define GPIO_PIN_08 GpioAction::ASSIGNED_TO_ADDON
#define GPIO_PIN_28 GpioAction::ASSIGNED_TO_ADDON
#define GPIO_PIN_29 GpioAction::ASSIGNED_TO_ADDON

#define TURBO_ENABLED 1
#define GPIO_PIN_27 GpioAction::BUTTON_PRESS_TURBO

#define GPIO_PIN_25 GpioAction::SUSTAIN_DP_MODE_LS
#define GPIO_PIN_24 GpioAction::SUSTAIN_DP_MODE_RS

#define GPIO_PIN_23 GpioAction::SUSTAIN_SOCD_MODE_UP_PRIO
#define GPIO_PIN_22 GpioAction::SUSTAIN_SOCD_MODE_SECOND_WIN

#define USB_PERIPHERAL_ENABLED 1
#define USB_PERIPHERAL_PIN_DPLUS 28

#define DEFAULT_INPUT_MODE_R1 INPUT_MODE_XBONE
#define DEFAULT_INPUT_MODE_B4 INPUT_MODE_PS5
#define DEFAULT_PS5AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_USB

#define BOARD_LEDS_PIN 8

#define LED_BRIGHTNESS_MAXIMUM 50

#define PLED_TYPE PLED_TYPE_RGB
#define TURBO_LED_TYPE PLED_TYPE_RGB

#define LIGHT_DATA_NAME_DEFAULT "Open_Core0"
#define LIGHT_DATA_SIZE_DEFAULT 37
#define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   2,   6,   6,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Left  */ \
       2,   2,   9,   6,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Down  */ \
       4,   2,  12,   7,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Right */ \
       6,   2,  16,   6,   17, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1    */ \
       8,   2,  19,   4,   18, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2    */ \
      10,   2,  23,   4,   19, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3    */ \
      12,   2,  26,   5,   20, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4    */ \
      14,   2,  26,   9,   16, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K4    */ \
      16,   2,  23,   8,   15, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3    */ \
      18,   2,  19,   8,   14, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2    */ \
      20,   2,  16,  10,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1    */ \
      22,   2,  15,  14,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
      24,   1,  20,   0,   31, LightType::LightType_Player1Light, LightInputSource::LightInputSource_GPIO, /* PLED1 */ \
      25,   1,  22,   0,   31, LightType::LightType_Player2Light, LightInputSource::LightInputSource_GPIO, /* PLED2 */ \
      26,   1,  24,   0,   31, LightType::LightType_Player3Light, LightInputSource::LightInputSource_GPIO, /* PLED3 */ \
      27,   1,  26,   0,   31, LightType::LightType_Player4Light, LightInputSource::LightInputSource_GPIO, /* PLED4 */ \
      28,   1,  28,   0,   27, LightType::LightType_Turbo,        LightInputSource::LightInputSource_GPIO, /* Turbo */ \
      29,   1,  32,   0,    0, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      30,   1,  32,   2,    1, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      31,   1,  32,   4,    2, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      32,   1,  32,   6,    3, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      33,   1,  32,   8,    4, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      34,   1,  32,  10,    5, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      35,   1,  32,  12,    6, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      36,   1,  32,  14,    7, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      37,   1,  32,  16,    8, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      38,   1,  32,  18,    9, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      39,   1,   0,  18,   10, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      40,   1,   0,  16,   11, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      41,   1,   0,  14,   12, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      42,   1,   0,  12,   13, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      43,   1,   0,  10,   14, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      44,   1,   0,   8,   15, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      45,   1,   0,   6,   16, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      46,   1,   0,   4,   17, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      47,   1,   0,   2,   18, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      48,   1,   0,   0,   19, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO  /* Case  */

// LED Profile 0
#define LEDS_PROFILE0_ENABLED 1
#define LEDS_PROFILE0_BASE_ANIMATION_INDEX AnimationNonPressedEffects::AnimationNonPressedEffects_EFFECT_RAINBOW_SYNCED
#define LEDS_PROFILE0_PRESSED_ANIMATION_INDEX AnimationPressedEffects::AnimationPressedEffects_PRESSEDEFFECT_STATIC_COLOR
#define LEDS_PROFILE0_CASE_ANIMATION_INDEX AnimationNonPressedEffects::AnimationNonPressedEffects_EFFECT_RAINBOW_SYNCED
#define LEDS_PROFILE0_STATIC_COLOR_UNPRESSED ColorIndexRed
#define LEDS_PROFILE0_STATIC_COLOR_PRESSED ColorIndexWhite
#define LEDS_PROFILE0_USE_CASE_IN_PRESSED true

#define HAS_I2C_DISPLAY 1
#define I2C0_ENABLED 1
#define I2C0_PIN_SDA 0
#define I2C0_PIN_SCL 1
#define DISPLAY_I2C_BLOCK i2c0
#define DISPLAY_FLIP 1

#define BUTTON_LAYOUT BUTTON_LAYOUT_BOARD_DEFINED_A
#define BUTTON_LAYOUT_RIGHT BUTTON_LAYOUT_BOARD_DEFINED_B
#define SPLASH_MODE SPLASH_MODE_STATIC
#define SPLASH_DURATION 3000

#define DEFAULT_BOARD_LAYOUT_A_NAME "Open_Core0"
#define DEFAULT_BOARD_LAYOUT_A {\
     {GP_ELEMENT_PIN_BUTTON, {15, 24, 3, 3, 1, 1, 9, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {30, 24, 3, 3, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {43, 29, 3, 3, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {52, 56, 3, 3, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {3, 10, 2, 2, 1, 1, 7, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {7, 10, 2, 2, 1, 1, 6, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {13, 10, 2, 2, 1, 1, 5, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {18, 10, 2, 2, 1, 1, 4, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {23, 10, 2, 2, 1, 1, 3, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {28, 10, 2, 2, 1, 1, 2, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {61, 10, 2, 2, 1, 1, 27, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {66, 10, 2, 2, 1, 1, 26, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_NAME "Open_Core0"
#define DEFAULT_BOARD_LAYOUT_B {\
     {GP_ELEMENT_PIN_BUTTON, {58, 24, 3, 3, 1, 1, 17, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70, 16, 3, 3, 1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {85, 16, 3, 3, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 19, 3, 3, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {58, 40, 3, 3, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70, 31, 3, 3, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {85, 31, 3, 3, 1, 1, 15, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 35, 3, 3, 1, 1, 16, GP_SHAPE_ELLIPSE}}\
}

#define FOCUS_MODE_ENABLED 1
#define FOCUS_MODE_BUTTON_MASK GAMEPAD_MASK_S1 | GAMEPAD_MASK_S2 | GAMEPAD_MASK_A1 | GAMEPAD_MASK_A2 | GAMEPAD_MASK_L3 | GAMEPAD_MASK_R3
#define FOCUS_MODE_BUTTON_LOCK_ENABLED 1

#endif