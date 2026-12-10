#!/usr/bin/env python3
"""
Build the device database used by web-config's "Your device" picker.

Reads every configs/<Board>/BoardConfig.h and writes www/src/Data/Devices.json with, per device:
  id, label, arch, pins (GPIO -> action), screen layouts A/B (board-defined button positions),
  LED light map, LED data pin/format and the I2C pins used for the screen.

Run from the repository root:  python scripts/gen_device_db.py
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIGS = os.path.join(ROOT, 'configs')
OUT = os.path.join(ROOT, 'www', 'src', 'Data', 'Devices.json')


def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def proto_enum(text, name):
    m = re.search(r'enum\s+' + name + r'\s*\{(.*?)\n\}', text, re.S)
    values = {}
    if m:
        for k, v in re.findall(r'^\s*([A-Za-z0-9_]+)\s*=\s*(-?\d+)\s*;', m.group(1), re.M):
            values[k] = int(v)
    return values


enums_text = read(os.path.join(ROOT, 'proto', 'enums.proto'))
GPIO_ACTIONS = proto_enum(enums_text, 'GpioAction')
GP_ELEMENTS = proto_enum(enums_text, 'GPElement')
GP_SHAPES = proto_enum(enums_text, 'GPShape_Type')
LIGHT_TYPES = proto_enum(enums_text, 'LightType')
LIGHT_SOURCES = proto_enum(enums_text, 'LightInputSource')

# GAMEPAD_MASK_* constants (used by direction / button elements)
MASKS = {}
for header in ('headers/gamepad/GamepadState.h', 'headers/GamepadEnums.h'):
    path = os.path.join(ROOT, header)
    if os.path.exists(path):
        for k, v in re.findall(r'#define\s+(GAMEPAD_MASK_[A-Z0-9_]+)\s+\(?\s*(?:1U?L?L?\s*<<\s*)?(\d+|0x[0-9A-Fa-f]+)\)?', read(path)):
            MASKS.setdefault(k, int(v, 0))
for k, v in re.findall(r'#define\s+(GAMEPAD_MASK_[A-Z0-9_]+)\s+\(1U?L?\s*<<\s*(\d+)\)', read(os.path.join(ROOT, 'headers/gamepad/GamepadState.h')) if os.path.exists(os.path.join(ROOT, 'headers/gamepad/GamepadState.h')) else ''):
    MASKS[k] = 1 << int(v)


def resolve(token):
    token = token.strip()
    if re.fullmatch(r'-?\d+', token):
        return int(token)
    if re.fullmatch(r'0x[0-9A-Fa-f]+', token):
        return int(token, 16)
    for table in (GP_SHAPES, GP_ELEMENTS, MASKS, GPIO_ACTIONS):
        if token in table:
            return table[token]
    return None


def macro_body(text, name):
    m = re.search(r'#define\s+' + name + r'\s+(.*?)(?<!\\)\n', text.replace('\r\n', '\n'), re.S)
    return m.group(1).replace('\\\n', '\n') if m else None


def parse_layout(text, name):
    body = macro_body(text, name)
    if body is None:
        return None
    elements = []
    for elem, params in re.findall(r'\{\s*(GP_ELEMENT_[A-Z_]+)\s*,\s*\{([^}]*)\}\s*\}', body):
        values = [resolve(p) for p in params.split(',') if p.strip()]
        if None in values or elem not in GP_ELEMENTS:
            continue
        values = (values + [0] * 11)[:11]
        elements.append([GP_ELEMENTS[elem]] + values)
    return elements


def parse_lights(text):
    body = macro_body(text, 'LIGHT_DATA_DEFAULT')
    if body is None:
        return None
    lights = []
    for row in re.findall(r'(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*LightType::(\w+)(?:\s*,\s*LightInputSource::(\w+))?', body):
        first, count, x, y, gpio, ltype, source = row
        lights.append({
            'firstLedIndex': int(first), 'numLedsOnLight': int(count),
            'xCoord': int(x), 'yCoord': int(y), 'GPIOPinOrNonButtonIndex': int(gpio),
            'lightType': LIGHT_TYPES[ltype.replace('LightType_', '', 1)],  # C++ name LightType_Case, proto name Case
            'inputSource': LIGHT_SOURCES[source.replace('LightInputSource_', '', 1)] if source else 0,
        })
    return lights


def board_arch(folder):
    for name in os.listdir(folder):
        if name.endswith('.cmake') or name == 'CMakeLists.txt':
            if re.search(r'rp2350|pico2', read(os.path.join(folder, name)), re.I):
                return 'rp2350'
    return 'rp2040'


devices = []
for board in sorted(os.listdir(CONFIGS)):
    folder = os.path.join(CONFIGS, board)
    path = os.path.join(folder, 'BoardConfig.h')
    if not os.path.isfile(path):
        continue
    text = read(path)
    label_m = re.search(r'#define\s+BOARD_CONFIG_LABEL\s+"([^"]*)"', text)
    pins = {}
    for pin, action in re.findall(r'#define\s+GPIO_PIN_(\d+)\s+GpioAction::([A-Z0-9_]+)', text):
        if action in GPIO_ACTIONS:
            pins['pin%02d' % int(pin)] = GPIO_ACTIONS[action]
    if not pins:
        continue
    device = {
        'id': board,
        'label': label_m.group(1) if label_m else board,
        'arch': board_arch(folder),
        'pins': pins,
    }
    for key, macro in (('layoutA', 'DEFAULT_BOARD_LAYOUT_A'), ('layoutB', 'DEFAULT_BOARD_LAYOUT_B')):
        layout = parse_layout(text, macro)
        if layout:
            device[key] = layout
    lights = parse_lights(text)
    if lights:
        device['lights'] = lights
    led_pin = re.search(r'#define\s+BOARD_LEDS_PIN\s+(-?\d+)', text)
    if led_pin:
        device['ledPin'] = int(led_pin.group(1))
    for block in ('0', '1'):
        sda = re.search(r'#define\s+I2C' + block + r'_PIN_SDA\s+(-?\d+)', text)
        scl = re.search(r'#define\s+I2C' + block + r'_PIN_SCL\s+(-?\d+)', text)
        if sda and scl and int(sda.group(1)) >= 0:
            device['i2c'] = {'block': int(block), 'sda': int(sda.group(1)), 'scl': int(scl.group(1))}
            break
    devices.append(device)

with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
    json.dump(devices, f, separators=(',', ':'))
    f.write('\n')
print('%d devices -> %s (%d bytes)' % (len(devices), os.path.relpath(OUT, ROOT), os.path.getsize(OUT)))
