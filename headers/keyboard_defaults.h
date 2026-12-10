/*
 * SPDX-License-Identifier: MIT
 *
 * The keyboard mapping every board starts with. A board config can still override any key
 * by defining it before this header is included.
 */

#ifndef KEYBOARD_DEFAULTS_H_
#define KEYBOARD_DEFAULTS_H_

#include "class/hid/hid.h"

//                                                    // GP2040 | Xinput | Switch  | PS3/4/5  | Dinput | Arcade |
#ifndef KEY_DPAD_UP
#define KEY_DPAD_UP     HID_KEY_ARROW_UP              // UP     | UP     | UP      | UP       | UP     | UP     |
#endif
#ifndef KEY_DPAD_DOWN
#define KEY_DPAD_DOWN   HID_KEY_ARROW_DOWN            // DOWN   | DOWN   | DOWN    | DOWN     | DOWN   | DOWN   |
#endif
#ifndef KEY_DPAD_RIGHT
#define KEY_DPAD_RIGHT  HID_KEY_ARROW_RIGHT           // RIGHT  | RIGHT  | RIGHT   | RIGHT    | RIGHT  | RIGHT  |
#endif
#ifndef KEY_DPAD_LEFT
#define KEY_DPAD_LEFT   HID_KEY_ARROW_LEFT            // LEFT   | LEFT   | LEFT    | LEFT     | LEFT   | LEFT   |
#endif
#ifndef KEY_BUTTON_B1
#define KEY_BUTTON_B1   HID_KEY_SHIFT_LEFT            // B1     | A      | B       | Cross    | 2      | K1     |
#endif
#ifndef KEY_BUTTON_B2
#define KEY_BUTTON_B2   HID_KEY_Z                     // B2     | B      | A       | Circle   | 3      | K2     |
#endif
#ifndef KEY_BUTTON_R2
#define KEY_BUTTON_R2   HID_KEY_X                     // R2     | RT     | ZR      | R2       | 8      | K3     |
#endif
#ifndef KEY_BUTTON_L2
#define KEY_BUTTON_L2   HID_KEY_V                     // L2     | LT     | ZL      | L2       | 7      | K4     |
#endif
#ifndef KEY_BUTTON_B3
#define KEY_BUTTON_B3   HID_KEY_CONTROL_LEFT          // B3     | X      | Y       | Square   | 1      | P1     |
#endif
#ifndef KEY_BUTTON_B4
#define KEY_BUTTON_B4   HID_KEY_ALT_LEFT              // B4     | Y      | X       | Triangle | 4      | P2     |
#endif
#ifndef KEY_BUTTON_R1
#define KEY_BUTTON_R1   HID_KEY_SPACE                 // R1     | RB     | R       | R1       | 6      | P3     |
#endif
#ifndef KEY_BUTTON_L1
#define KEY_BUTTON_L1   HID_KEY_C                     // L1     | LB     | L       | L1       | 5      | P4     |
#endif
#ifndef KEY_BUTTON_S1
#define KEY_BUTTON_S1   HID_KEY_5                     // S1     | Back   | Minus   | Select   | 9      | Coin   |
#endif
#ifndef KEY_BUTTON_S2
#define KEY_BUTTON_S2   HID_KEY_1                     // S2     | Start  | Plus    | Start    | 10     | Start  |
#endif
#ifndef KEY_BUTTON_L3
#define KEY_BUTTON_L3   HID_KEY_EQUAL                 // L3     | LS     | LS      | L3       | 11     | LS     |
#endif
#ifndef KEY_BUTTON_R3
#define KEY_BUTTON_R3   HID_KEY_MINUS                 // R3     | RS     | RS      | R3       | 12     | RS     |
#endif
#ifndef KEY_BUTTON_A1
#define KEY_BUTTON_A1   HID_KEY_9                     // A1     | Guide  | Home    | PS       | 13     | ~      |
#endif
#ifndef KEY_BUTTON_A2
#define KEY_BUTTON_A2   HID_KEY_F2                    // A2     | ~      | Capture | ~        | 14     | ~      |
#endif

#endif
