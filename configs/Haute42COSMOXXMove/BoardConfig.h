/*
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: Copyright (c) 2024 OpenStickCommunity (gp2040-ce.info)
 */

 #ifndef PICO_BOARD_CONFIG_H_
 #define PICO_BOARD_CONFIG_H_
 
 #include "enums.pb.h"
 
 #define BOARD_CONFIG_LABEL "Haute42|COSMOX X-Move"
 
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
 #define GPIO_PIN_00 GpioAction::ASSIGNED_TO_ADDON
 #define GPIO_PIN_01 GpioAction::ASSIGNED_TO_ADDON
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
 #define LED_BRIGHTNESS_MAXIMUM 200
 #define LEDS_BRIGHTNESS 5
 #define LED_FORMAT LED_FORMAT_GRB

 #define HAS_I2C_DISPLAY 1
 #define I2C0_ENABLED 1
 #define I2C0_PIN_SDA 0
 #define I2C0_PIN_SCL 1
 #define SPLASH_MODE SPLASH_MODE_STATIC
 #define SPLASH_DURATION 3000
 #define SPLASH_TEXT_ENABLED 1
 #define SPLASH_TEXT_LINE_COUNT 2
 #define SPLASH_TEXT_LINE1 "Haute42|COSMOX"
 #define SPLASH_TEXT_LINE2 "X-Move"
 
 #define BUTTON_LAYOUT BUTTON_LAYOUT_BOARD_DEFINED_A
 #define BUTTON_LAYOUT_RIGHT BUTTON_LAYOUT_BOARD_DEFINED_B
 
#define DEFAULT_BOARD_LAYOUT_A_NAME "Haute42|COSMOX X-Move Series Standard"
#define DEFAULT_BOARD_LAYOUT_A {\
     {GP_ELEMENT_PIN_BUTTON, {47, 53, 5, 5, 1, 1, 2, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {23, 30, 4, 4, 1, 1, 5, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 28, 4, 4, 1, 1, 3, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {42, 30, 4, 4, 1, 1, 4, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {70, 11, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {77, 11, 2, 2, 1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 11, 2, 2, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {91, 11, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {98, 11, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {32, 18, 4, 4, 1, 1, 27, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {105, 11, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_NAME "Haute42|COSMOX X-Move Series Standard"
#define DEFAULT_BOARD_LAYOUT_B {\
     {GP_ELEMENT_PIN_BUTTON, {64, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 23, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 23, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 25, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {63, 37, 4, 4, 1, 1, 6, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {73, 33, 4, 4, 1, 1, 7, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {83, 33, 4, 4, 1, 1, 8, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {93, 35, 4, 4, 1, 1, 9, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {59, 53, 5, 5, 1, 1, 26, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT0_NAME "Haute42|COSMOX X-Move Series + WASD"
#define DEFAULT_BOARD_LAYOUT_A_ALT0 {\
     {GP_ELEMENT_PIN_BUTTON, {20,  21, 27, 28, 1, 1, 5,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {28,  25, 35, 32, 1, 1, 3,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {32,  17, 39, 24, 1, 1, 2,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {36,  29, 43, 36, 1, 1, 4,  GP_SHAPE_SQUARE, 22}},\
     {GP_ELEMENT_PIN_BUTTON, {68,  15, 2,  2,  1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {75,  15, 2,  2,  1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82,  15, 2,  2,  1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89,  15, 2,  2,  1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96,  15, 2,  2,  1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {44,  49, 5,  5,  1, 1, 27, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {103, 15, 2,  2,  1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT0_NAME "Haute42|COSMOX X-Move Series + WASD"
#define DEFAULT_BOARD_LAYOUT_B_ALT0 {\
     {GP_ELEMENT_PIN_BUTTON, {64, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {57, 49, 5, 5, 1, 1, 26, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_A_ALT1_NAME "Haute42|COSMOX X-Move Series + Joystick"
#define DEFAULT_BOARD_LAYOUT_A_ALT1 {\
     {GP_ELEMENT_LEVER,      {28,  28, 7, 7, 1, 0, 0}},\
     {GP_ELEMENT_PIN_BUTTON, {68,  15, 2, 2, 1, 1, 14, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {75,  15, 2, 2, 1, 1, 18, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {82,  15, 2, 2, 1, 1, 19, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {89,  15, 2, 2, 1, 1, 20, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {96,  15, 2, 2, 1, 1, 16, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {44,  49, 5, 5, 1, 1, 27, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {103, 15, 2, 2, 1, 1, 17, GP_SHAPE_ELLIPSE}}\
}

#define DEFAULT_BOARD_LAYOUT_B_ALT1_NAME "Haute42|COSMOX X-Move Series + Joystick"
#define DEFAULT_BOARD_LAYOUT_B_ALT1 {\
     {GP_ELEMENT_PIN_BUTTON, {64, 27, 4, 4, 1, 1, 10, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 25, 4, 4, 1, 1, 11, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 25, 4, 4, 1, 1, 12, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 26, 4, 4, 1, 1, 13, GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {64, 37, 4, 4, 1, 1, 6,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {74, 35, 4, 4, 1, 1, 7,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {84, 35, 4, 4, 1, 1, 8,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {94, 36, 4, 4, 1, 1, 9,  GP_SHAPE_ELLIPSE}},\
     {GP_ELEMENT_PIN_BUTTON, {57, 49, 5, 5, 1, 1, 26, GP_SHAPE_ELLIPSE}}\
}

 #define LIGHT_DATA_NAME_DEFAULT "Haute42|COSMOX X-Move"
 #define LIGHT_DATA_SIZE_DEFAULT 44
 #define LIGHT_DATA_DEFAULT \
 /*  LED  Num    X    Y  GPIO  */ \
       0,   1,   6,  10,    5, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Left  */ \
       1,   1,   9,   9,    3, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Down  */ \
       2,   1,  12,  10,    4, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Right */ \
       3,   1,  14,  18,    2, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
       4,   1,  20,   9,   10, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P1    */ \
       5,   1,  23,   8,   11, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P2    */ \
       6,   1,  27,   8,   12, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P3    */ \
       7,   1,  30,   8,   13, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* P4    */ \
       8,   1,  20,  13,    6, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K1    */ \
       9,   1,  23,  11,    7, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K2    */ \
      10,   1,  26,  11,    8, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K3    */ \
      11,   1,  30,  12,    9, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* K4    */ \
      12,   1,   9,   6,   27, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* Up    */ \
      15,   1,  18,  18,   26, LightType::LightType_ActionButton, LightInputSource::LightInputSource_GPIO, /* LS    */ \
      16,   1,  16,   0,    0, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      17,   1,  12,   0,    1, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      18,   1,   8,   0,    2, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      19,   1,   4,   0,    3, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      20,   1,   0,   0,    4, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      21,   1,   0,   4,    5, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      22,   1,   0,   8,    6, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      23,   1,   0,  12,    7, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      24,   1,   0,  16,    8, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      25,   1,   0,  20,    9, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      26,   1,   0,  24,   10, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      27,   1,   4,  24,   11, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      28,   1,   8,  24,   12, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      29,   1,  12,  24,   13, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      30,   1,  16,  24,   14, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      31,   1,  20,  24,   15, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      32,   1,  24,  24,   16, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      33,   1,  28,  24,   17, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      34,   1,  32,  24,   18, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      35,   1,  36,  24,   19, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      36,   1,  36,  20,   20, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      37,   1,  36,  16,   21, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      38,   1,  36,  12,   22, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      39,   1,  36,   8,   23, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      40,   1,  36,   4,   24, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      41,   1,  36,   0,   25, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      42,   1,  32,   0,   26, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      43,   1,  28,   0,   27, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      44,   1,  24,   0,   28, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO, /* Case  */ \
      45,   1,  20,   0,   29, LightType::LightType_Case,         LightInputSource::LightInputSource_GPIO  /* Case  */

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