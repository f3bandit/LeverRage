/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

 #ifndef PICO_BOARD_CONFIG_H_
 #define PICO_BOARD_CONFIG_H_
 
 #include "enums.pb.h"
 
 #define BOARD_CONFIG_LABEL "Haute42|COSMOX C-AS Lite"
 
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
 #define GPIO_PIN_15 GpioAction::BUTTON_PRESS_L3     // L3     | LS     | LS      | L3       | 11     | LS     |
 
 // Setting GPIO pins to assigned by add-on
 //
 #define GPIO_PIN_00 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_01 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_23 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_24 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_22 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_26 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_27 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_28 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_29 GpioAction::ASSIGNED_TO_ADDON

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
 
 #define BOARD_LEDS_PIN 22
 #define LED_BRIGHTNESS_MAXIMUM 200
 #define LEDS_BRIGHTNESS 5
 #define LED_FORMAT LED_FORMAT_GRB
 
 #define ANALOG_INPUT_ENABLED        0 // no analog modules included; turn on in web-config if you fit them
 #define ANALOG_ADC_1_VRX            26
 #define ANALOG_ADC_1_VRY            27
 #define ANALOG_ADC_1_MODE           DPAD_MODE_LEFT_ANALOG
 #define ANALOG_ADC_1_INVERT         INVERT_XY
 #define DEFAULT_INNER_DEADZONE      10
 #define DEFAULT_OUTER_DEADZONE      75
 #define AUTO_CALIBRATE_ENABLED      1
 #define ANALOG_ADC_2_VRX            28
 #define ANALOG_ADC_2_VRY            29
 #define ANALOG_ADC_2_MODE           DPAD_MODE_RIGHT_ANALOG
 #define ANALOG_ADC_2_INVERT         INVERT_XY
 #define DEFAULT_INNER_DEADZONE2     10
 #define DEFAULT_OUTER_DEADZONE2     75
 #define AUTO_CALIBRATE2_ENABLED     1
 
 #define LIGHT_DATA_NAME_DEFAULT "Haute42|COSMOX C-AS Lite"
 #define LIGHT_DATA_SIZE_DEFAULT 47
 #define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       4,   1,  25,  12,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1   */ \
       5,   1,  28,  10,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2   */ \
       6,   1,  32,  10,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3   */ \
       7,   1,  35,  11,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4   */ \
       8,   1,  25,  15,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1   */ \
       9,   1,  28,  14,    7, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2   */ \
      10,   1,  31,  14,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3   */ \
      11,   1,  35,  15,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K4   */ \
      12,   1,  36,   6,   20, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* A1   */ \
      13,   1,  20,  20,   18, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* LS   */ \
      14,   1,  24,  20,   19, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* RS   */ \
      16,   1,  20,   0,    0, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      17,   1,  16,   0,    1, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      18,   1,  12,   0,    2, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      19,   1,   8,   0,    3, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      20,   1,   4,   0,    4, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      21,   1,   0,   0,    5, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      22,   1,   0,   4,    6, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      23,   1,   0,   8,    7, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      24,   1,   0,  12,    8, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      25,   1,   0,  16,    9, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      26,   1,   0,  20,   10, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      27,   1,   0,  24,   11, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      28,   1,   0,  28,   12, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      29,   1,   4,  28,   13, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      30,   1,   8,  28,   14, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      31,   1,  12,  28,   15, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      32,   1,  16,  28,   16, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      33,   1,  20,  28,   17, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      34,   1,  24,  28,   18, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      35,   1,  28,  28,   19, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      36,   1,  32,  28,   20, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      37,   1,  36,  28,   21, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      38,   1,  40,  28,   22, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      39,   1,  44,  28,   23, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      40,   1,  44,  24,   24, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      41,   1,  44,  20,   25, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      42,   1,  44,  16,   26, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      43,   1,  44,  12,   27, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      44,   1,  44,   8,   28, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      45,   1,  44,   4,   29, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      46,   1,  44,   0,   30, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      47,   1,  40,   0,   31, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      48,   1,  36,   0,   32, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      49,   1,  32,   0,   33, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      50,   1,  28,   0,   34, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case */ \
      51,   1,  24,   0,   35, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO  /* Case */
 
 #define HAS_I2C_DISPLAY 1
 #define I2C0_ENABLED 1
 #define I2C0_PIN_SDA 0
 #define I2C0_PIN_SCL 1
 #define BUTTON_LAYOUT BUTTON_LAYOUT_BOARD_DEFINED_A
 #define BUTTON_LAYOUT_RIGHT BUTTON_LAYOUT_BOARD_DEFINED_B
 #define SPLASH_MODE SPLASH_MODE_STATIC
 #define SPLASH_DURATION 3000
 #define SPLASH_TEXT_ENABLED 1
 #define SPLASH_TEXT_LINE_COUNT 2
 #define SPLASH_TEXT_LINE1 "Haute42|COSMOX"
 #define SPLASH_TEXT_LINE2 "C-AS Lite"
 
#define DEFAULT_BOARD_LAYOUT_A_NAME "Haute42|COSMOX C-AS Lite"
#define DEFAULT_BOARD_LAYOUT_A {\
     {GP_ELEMENT_PIN_BUTTON, {56, 52, 5, 5, 1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 8, 90, 14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {92, 8, 98, 14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 8, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {106, 8, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER, {42, 29, 10, 10, 1, 1, 0, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_NAME "Haute42|COSMOX C-AS Lite"
#define DEFAULT_BOARD_LAYOUT_B {\
     {GP_ELEMENT_PIN_BUTTON, {70, 28, 5, 5, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80, 24, 5, 5, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90, 24, 5, 5, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 26, 5, 5, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {69, 38, 5, 5, 1, 1, 6, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {79, 34, 5, 5, 1, 1, 7, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89, 34, 5, 5, 1, 1, 8, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {99, 36, 5, 5, 1, 1, 9, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {67, 52, 5, 5, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {71, 18, 5, 5, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT0_NAME "Haute42|COSMOX C-AS with both analog modules"
#define DEFAULT_BOARD_LAYOUT_A_ALT0 {\
     {GP_ELEMENT_LEVER,      {52,  50, 5,   5,  1, 0, GP_LEVER_MODE_LEFT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT0_NAME "Haute42|COSMOX C-AS with both analog modules"
#define DEFAULT_BOARD_LAYOUT_B_ALT0 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {65,  50, 5, 5, 1, 0, GP_LEVER_MODE_RIGHT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT1_NAME "Haute42|COSMOX C-AS with only left analog module as LS"
#define DEFAULT_BOARD_LAYOUT_A_ALT1 {\
     {GP_ELEMENT_LEVER,      {52,  50, 5,   5,  1, 0, GP_LEVER_MODE_LEFT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT1_NAME "Haute42|COSMOX C-AS with only left analog module as LS"
#define DEFAULT_BOARD_LAYOUT_B_ALT1 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {65,  50, 5, 5, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT2_NAME "Haute42|COSMOX C-AS with only right analog module as RS"
#define DEFAULT_BOARD_LAYOUT_A_ALT2 {\
     {GP_ELEMENT_PIN_BUTTON, {52,  50, 5,   5,  1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT2_NAME "Haute42|COSMOX C-AS with only right analog module as RS"
#define DEFAULT_BOARD_LAYOUT_B_ALT2 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {65,  50, 5, 5, 1, 0, GP_LEVER_MODE_RIGHT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT3_NAME "Haute42|COSMOX C-AS with only left analog module as RS"
#define DEFAULT_BOARD_LAYOUT_A_ALT3 {\
     {GP_ELEMENT_LEVER,      {52,  50, 5,   5,  1, 0, GP_LEVER_MODE_RIGHT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT3_NAME "Haute42|COSMOX C-AS with only left analog module as RS"
#define DEFAULT_BOARD_LAYOUT_B_ALT3 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {65,  50, 5, 5, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT4_NAME "Haute42|COSMOX C-AS with only right analog module as LS"
#define DEFAULT_BOARD_LAYOUT_A_ALT4 {\
     {GP_ELEMENT_PIN_BUTTON, {52,  50, 5,   5,  1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT4_NAME "Haute42|COSMOX C-AS with only right analog module as LS"
#define DEFAULT_BOARD_LAYOUT_B_ALT4 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {65,  50, 5, 5, 1, 0, GP_LEVER_MODE_LEFT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT5_NAME "Haute42|COSMOX C-AS with both analog modules swapped"
#define DEFAULT_BOARD_LAYOUT_A_ALT5 {\
     {GP_ELEMENT_LEVER,      {52,  50, 5,   5,  1, 0, GP_LEVER_MODE_RIGHT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {87,  10, 91,  14, 1, 1, 17, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {94,  10, 98,  14, 1, 1, 16, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 10, 105, 14, 1, 1, 20, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_PIN_BUTTON, {108, 10, 112, 14, 1, 1, 14, GP_SHAPE_SQUARE}},\
     {GP_ELEMENT_LEVER,      {36,  28, 10,  10, 1, 1, 0,  GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT5_NAME "Haute42|COSMOX C-AS with both analog modules swapped"
#define DEFAULT_BOARD_LAYOUT_B_ALT5 {\
     {GP_ELEMENT_PIN_BUTTON, {71,  27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {81,  25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91,  25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {101, 27, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70,  37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {80,  35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {90,  35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {100, 37, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_LEVER,      {65,  50, 5, 5, 1, 0, GP_LEVER_MODE_LEFT_ANALOG}},\
     {GP_ELEMENT_PIN_BUTTON, {72,  17, 4, 4, 1, 1, 15, GP_SHAPE_ELLIPSE}}\
}
 
#define DEFAULT_SPLASH \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x7e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xff, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xff, 0x83, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7e, 0x7f, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x7f, 0xff, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x7f, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, \
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

#endif