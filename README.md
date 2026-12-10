# Lever < Rage

Gamepad firmware for leverless controllers, based on [GP2040-CE](https://github.com/OpenStickCommunity/GP2040-CE).

Lever < Rage keeps everything GP2040-CE does (input modes, latency, add-ons, web-config) and adds the device and profile handling a leverless player needs: pick your controller from a list and everything matches it, keep as many profiles as you like with their own macros, and switch them on the controller's screen.

**[Full instructions](docs/lever-rage.md)** | [Downloads](https://github.com/f3bandit/GP2040-CE/releases)

## What Lever < Rage adds

- **Device picker** (Settings, Your device): choose your controller from 95 supported devices. Its pins, screen button layout, LED layout and settings are applied in one go, after a backup and a quick "press these four buttons" check that you picked the right one.
- **Custom (hand-wired) device**: name your build and start from a blank layout, a built-in layout or any device's layout, then fine-tune it in the custom layout editor.
- **One firmware per chip**: one firmware for every RP2040 controller and one for RP2350, instead of one per board. A fresh install opens web-config so you can pick your device; "Start fresh" gives it exactly the settings its own firmware would have.
- **Profile library**: profiles live in their own flash area, as many as fit (the footer shows how many blocks are used). Each profile has its own pins, macros and keyboard keys, and only the active one is loaded.
- **Profile picker**: a hotkey opens a list of your profiles on the controller's screen to pick from.
- **Tournament profiles**: one switch makes a profile tournament legal. Macros, turbo, mode switching and extra function keys are off, duplicate buttons are cut, SOCD is forced to the rule you choose, and the status bar shows TOURNAMENT.
- **Macros per profile**: 15 macros of up to 28 steps in every profile. Macros 1-6 get their own buttons, 7-15 fire with the Macro button plus a trigger button. Each macro can be exported to a file and imported again.
- **Press to map**: pin mapping and the device check read the button you press, no GPIO numbers needed. "Load <device> pins" puts a profile back to the device's own mapping.
- **Memory footer**: RAM, flash and profile storage gauges stay at the bottom of every web-config page and stop a profile save that wouldn't fit.
- **Scrolling status bar** on the OLED, and screen layouts that match each device's real button positions.
- **Updater** for Windows: backs up your settings, downloads the right firmware for your controller and flashes it.
- **Stability fixes**: running out of memory no longer freezes the controller, large web-config replies no longer need twice their size in memory, and the full settings dump (`/api/getConfig`) works on RP2040.

## Credits

Lever < Rage is a fork of **[GP2040-CE](https://github.com/OpenStickCommunity/GP2040-CE)** by the [OpenStickCommunity](https://github.com/OpenStickCommunity) and its contributors, itself based on **GP2040** by Jason Skuby ([mytechtoybox.com](https://mytechtoybox.com)). All of their work, documentation and credits below still apply, and both copyright notices are kept in [LICENSE](LICENSE) (MIT).

- Flatbox LED Mirrored board: [Fightingbox](https://github.com/Fightingbox/Flatbox-LED-Mirrored), based on the Flatbox by [jfedor2](https://github.com/jfedor2/flatbox)
- Device pin mappings, layouts and settings come from each vendor's GP2040-CE board config

Lever < Rage is not an official GP2040-CE release. Please report problems with it here, not to the GP2040-CE project.

---

*The original GP2040-CE README follows, unchanged.*

<p align="center">
  <a href="https://gp2040-ce.info">
    <img alt="GP2040-CE" src="https://raw.githubusercontent.com/OpenStickCommunity/Site/main/docs/assets/images/gp2040-ce-logo.png" />
  </a>
</p>

<p align="center">
  Multi-Platform Gamepad Firmware for RP2040
</p>

<p align="center">
  <img src="https://img.shields.io/github/license/OpenStickCommunity/GP2040-CE" />
  <img src="https://img.shields.io/github/actions/workflow/status/OpenStickCommunity/GP2040-CE/cmake.yml" />
  <br />
  <img src="https://img.shields.io/badge/inputlag.science-0.86%20ms-blue" />
  <img src="https://img.shields.io/badge/MiSTer%20latency-0.765%20ms-blue" />
</p>

<p>
  GP2040-CE (Community Edition) is a gamepad firmware for the Raspberry Pi Pico and other boards based on the RP2040 microcontrollers that combines multi-platform compatibility, low latency and a rich feature set to provide endless customization possibilities without sacrificing performance.
</p>

<p>
  GP2040-CE is compatible with PC, PS3, PS4, PS5, Nintendo Switch, Xbox One, Steam Deck, MiSTer and Android.
</p>

## Links

[Downloads](https://gp2040-ce.info/downloads) | [Installation](https://gp2040-ce.info/installation) | [Wiring](https://gp2040-ce.info/controller-build/wiring) | [Usage](https://gp2040-ce.info/usage) | [FAQ](https://gp2040-ce.info/faq/faq-general) | [GitHub](https://github.com/OpenStickCommunity/GP2040-CE)

Full documentation can be found at [https://gp2040-ce.info](https://gp2040-ce.info)

## Features

- Select from 14 input modes including X-Input, Nintendo Switch, Playstation 4/5, Xbox One, D-Input, and Keyboard
- Input latency average of 0.76ms in Xinput and 0.91ms for Playstation 5.
- Multiple SOCD cleaning modes - Up Priority (a.k.a. Stickless), Neutral, and Second Input Priority.
- Left and Right stick emulation via D-pad inputs as well as dedicated toggle switches.
- Dual direction via D-pad + LS/RS.
- Reversed input via a button.
- [Turbo and Turbo LED](https://gp2040-ce.info/add-ons/turbo) with selectable speed
- Per-button RGB LED support.
- PWM Player indicator LED support (XInput only).
- Multiple LED profiles support.
- Support for 128x64 monochrome I2C displays - SSD1306, SH1106, and SH1107 compatible.
- Custom startup splash screen and easy image upload via web configuration.
- Support for passive buzzer speaker (3v or 5v).
- [Built-in, embedded web configuration](https://gp2040-ce.info/web-configurator) - No download required!

Visit the [GP2040-CE Usage](https://gp2040-ce.info/usage) page for more details.

## Performance

Input latency is tested using the methodology outlined at [WydD's inputlag.science website](https://inputlag.science/controller/methodology), using the default 1000 Hz (1 ms) polling rate in the firmware. You can read more about the setup we use to conduct latency testing [HERE](https://github.com/OpenStickCommunity/Site/blob/main/latency_testing/README.md) if you are interested in testing for yourself or would just like to know more about the devices used to do the testing.

| Version | Mode    | Poll Rate | Min     | Max     | Avg     | Stdev   | % on time | %1f skip | %2f skip |
| ------- | ------- | --------- | ------- | ------- | ------- | ------- | --------- | -------- | -------- |
| v0.7.12 | Xinput  | 1 ms      | 0.45 ms | 1.28 ms | 0.76 ms | 0.24 ms | 98.48%    | 1.52%    | 0%       |
| v0.7.12 | Switch  | 1 ms      | 0.41 ms | 1.22 ms | 0.72 ms | 0.24 ms | 98.53%    | 1.47%    | 0%       |
| v0.7.12 | HID USB | 1 ms      | 0.42 ms | 1.25 ms | 0.73 ms | 0.24 ms | 98.52%    | 1.48%    | 0%       |
| v0.7.12 | PS3     | 1 ms      | 0.52 ms | 1.46 ms | 0.83 ms | 0.24 ms | 98.37%    | 1.63%    | 0%       |
| v0.7.12 | PS4     | 1 ms      | 0.55 ms | 2.33 ms | 0.90 ms | 0.32 ms | 98.19%    | 1.81%    | 0%       |
| v0.7.12 | PS5     | 1 ms      | 0.55 ms | 2.38 ms | 0.91 ms | 0.32 ms | 98.18%    | 1.82%    | 0%       |

Full results can be found in the [GP2040-CE v0.7.12 Firmware Latency Test Results](https://github.com/OpenStickCommunity/Site/raw/main/latency_testing/GP2040-CE_Firmware_Latency_Test_Results_v0.7.12.xlsx) .xlsx Sheet.

Results from v0.7.11 can be found [HERE](https://github.com/OpenStickCommunity/Site/raw/main/latency_testing/GP2040-CE_Firmware_Latency_Test_Results_v0.7.11.xlsx). Previous results can be found in the `latency_testing` folder.

## Support

If you would like to discuss features, issues or anything else related to GP2040-CE please [create an issue](https://github.com/OpenStickCommunity/GP2040-CE/issues/new) or join the [OpenStick GP2040-CE Discord](https://discord.gg/k2pxhke7q8) support channel.

## Contributing

Want to help improve GP2040-CE? There are a bunch of ways to contribute!

### Community Participation

Have an idea for a cool new feature, or just want to discuss some technical details with the developers? Join the [OpenStick GP2040-CE Discord](https://discord.gg/k2pxhke7q8) server to participate in our active and ever-growing community!

### Pull Requests

Pull requests are welcome and encouraged for enhancements, bug fixes and documentation updates.

Please respect the coding style of the file(s) you are working in, and enforce the use of the `.editorconfig` file when present.

## Acknowledgements

- [FeralAI](https://github.com/FeralAI) for building [GP2040](https://github.com/FeralAI/GP2040) and laying the foundation for this community project
- Ha Thach's excellent [TinyUSB library](https://github.com/hathach/tinyusb) examples
- fluffymadness's [tinyusb-xinput](https://github.com/fluffymadness/tinyusb-xinput) sample
- Kevin Boone's [blog post on using RP2040 flash memory as emulated EEPROM](https://kevinboone.me/picoflash.html)
- [bitbank2](https://github.com/bitbank2) for the [OneBitDisplay](https://github.com/bitbank2/OneBitDisplay) and [BitBang_I2C](https://github.com/bitbank2/BitBang_I2C) libraries, which were ported for use with the Pico SDK
- [arntsonl](https://github.com/arntsonl) for the amazing cleanup and feature additions that brought us to v0.5.0
- [alirin222](https://github.com/alirin222) for the awesome turbo code ([@alirin222](https://twitter.com/alirin222) on Twitter)
- [deeebug](https://github.com/deeebug) for improvements to the web-UI and fixing the PS3 home button issue
- [TheTrain](https://github.com/TheTrainGoes/GP2040-Projects) and [Fortinbra](https://github.com/Fortinbra) for helping keep our community chugging along
- [PassingLink](https://github.com/passinglink/passinglink) for the technical details and code for PS4 implementation
- [Youssef Habchi](https://youssef-habchi.com/) for allowing us to purchase a license to use Road Rage font for the project
- [tamanegitaro](https://github.com/tamanegitaro/) and [alirin222](https://github.com/alirin222) for the basis of the mini/classic controller work
- [Ryzee119](https://github.com/Ryzee119) for the wonderful [ogx360_t4](https://github.com/Ryzee119/ogx360_t4/) and xid_driver library for Original Xbox support
- [Santroller](https://github.com/Santroller/Santroller) and [GIMX](https://github.com/matlo/GIMX) for technical examples of Xbox One authentication using pass-through
- [Santroller](https://github.com/Santroller/Santroller) for the code necessary to have Xbox 360 run without a dongle
- [Dycool](https://github.com/Dycool)'s [NS-PC-Control](https://github.com/Dycool/NS-PC-Control) for the technical details on wired Joy-Con, NES and Famicom controller identities
- [PVS-Studio](https://pvs-studio.com/en/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) for static code analysis