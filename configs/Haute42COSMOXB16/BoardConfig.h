/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

 #ifndef PICO_BOARD_CONFIG_H_
 #define PICO_BOARD_CONFIG_H_
 
 #include "enums.pb.h"
 
 #define BOARD_CONFIG_LABEL "Haute42|COSMOX B16"
 
 // Main pin mapping Configuration
 //                                                  // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
 #define GPIO_PIN_02 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
 #define GPIO_PIN_03 GpioAction::BUTTON_PRESS_DOWN   // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
 #define GPIO_PIN_04 GpioAction::BUTTON_PRESS_RIGHT  // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
 #define GPIO_PIN_05 GpioAction::BUTTON_PRESS_LEFT   // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
 #define GPIO_PIN_06 GpioAction::BUTTON_PRESS_B1     // B1     | A      | B       | Cross    | 2      | K1     |
 #define GPIO_PIN_07 GpioAction::BUTTON_PRESS_B2     // B2     | B      | A       | Circle   | 3      | K2     |
 #define GPIO_PIN_08 GpioAction::BUTTON_PRESS_R2     // R2     | RT     | ZR      | R2       | 8      | K3     |
 #define GPIO_PIN_09 GpioAction::BUTTON_PRESS_L2     // L2     | LT     | ZL      | L2       | 7      | K4     |
 #define GPIO_PIN_10 GpioAction::BUTTON_PRESS_B3     // B3     | X      | Y       | Square   | 1      | P1     |
 #define GPIO_PIN_11 GpioAction::BUTTON_PRESS_B4     // B4     | Y      | X       | Triangle | 4      | P2     |
 #define GPIO_PIN_12 GpioAction::BUTTON_PRESS_R1     // R1     | RB     | R       | R1       | 6      | P3     |
 #define GPIO_PIN_13 GpioAction::BUTTON_PRESS_L1     // L1     | LB     | L       | L1       | 5      | P4     |
 #define GPIO_PIN_16 GpioAction::BUTTON_PRESS_S1     // S1     | Back   | Minus   | Select   | 9      | Coin   |
 #define GPIO_PIN_17 GpioAction::BUTTON_PRESS_S2     // S2     | Start  | Plus    | Start    | 10     | Start  |
 #define GPIO_PIN_18 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
 #define GPIO_PIN_19 GpioAction::BUTTON_PRESS_R3     // R3     | RS     | RS      | R3       | 12     | RS     |
 #define GPIO_PIN_20 GpioAction::BUTTON_PRESS_A1     // A1     | Guide  | Home    | PS       | 13     | ~      |
 #define GPIO_PIN_21 GpioAction::BUTTON_PRESS_A2     // A2     | ~      | Capture | ~        | 14     | ~      |
 #define GPIO_PIN_27 GpioAction::BUTTON_PRESS_UP     // UP     | UP     | UP      | UP       | UP     | UP     |
 #define GPIO_PIN_26 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
 
 // Setting GPIO pins to assigned by add-on
 //
 #define GPIO_PIN_23 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_24 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_28 GpioAction::ASSIGNED_TO_ADDON

#define USB_PERIPHERAL_ENABLED 1
 
 #define USB_PERIPHERAL_PIN_DPLUS 23
 #define USB_PERIPHERAL_PIN_ORDER 0
 
 #define DEFAULT_INPUT_MODE_R1 INPUT_MODE_XBONE
 #define DEFAULT_INPUT_MODE_B4 INPUT_MODE_PS5
 #define DEFAULT_PS5AUTHENTICATION_TYPE INPUT_MODE_AUTH_TYPE_USB
 
 #define TURBO_ENABLED 1
 #define GPIO_PIN_14 GpioAction::BUTTON_PRESS_TURBO

 #define KEYBOARD_HOST_ENABLED 1

 #define BOARD_LED_ENABLED 1
 #define BOARD_LED_TYPE ON_BOARD_LED_MODE_MODE_INDICATOR
 
 #define BOARD_LEDS_PIN 28
 #define LED_BRIGHTNESS_MAXIMUM 100
 #define LED_FORMAT LED_FORMAT_GRB
 #define LIGHT_DATA_NAME_DEFAULT "Haute42|COSMOX B16"
 #define LIGHT_DATA_SIZE_DEFAULT 16
 #define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   1,   0,   2,    5, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Left  */ \
       1,   1,   2,   3,    3, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Down  */ \
       2,   1,   4,   4,    4, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Right */ \
       3,   1,   5,   7,    2, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
       4,   1,   9,   1,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1    */ \
       5,   1,  11,   0,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2    */ \
       6,   1,  13,   0,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3    */ \
       7,   1,  15,   1,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4    */ \
       8,   1,   9,   3,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1    */ \
       9,   1,  11,   2,    7, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2    */ \
      10,   1,  13,   2,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3    */ \
      11,   1,  15,   3,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K4    */ \
      12,   1,   3,   1,   27, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
      13,   1,   7,   2,   18, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* LS    */ \
      14,   1,   9,   5,   19, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* RS    */ \
      15,   1,   8,   7,   26, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO  /* LS    */
 
#endif
