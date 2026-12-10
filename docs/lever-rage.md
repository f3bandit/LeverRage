# Lever < Rage instructions

Lever < Rage is based on GP2040-CE, so everything in the [GP2040-CE documentation](https://gp2040-ce.info) still applies. This page covers what Lever < Rage adds.

## Opening web-config

Plug the controller in while holding **Start** (S2). Then open <http://192.168.7.1> in a browser.

## Installing or updating

### With the updater (Windows)

1. Open web-config on the controller (see above) and run **Lever Rage Updater.exe**.
2. Click **Connect**. The updater reads which controller it is.
3. Leave **Back up settings first** ticked and click **Latest release**, then **Flash**. The updater saves your settings to `Documents\GP2040-CE backups`, puts the controller into update mode, copies the firmware and the controller restarts on it.

**File...** flashes a `.uf2` you downloaded yourself. **Back up now** saves your settings without flashing, and **Restore a backup...** puts a backup back (reboot the controller from web-config afterwards).

### By hand

Hold the BOOTSEL button (or use the paper-clip reset) while plugging in, then copy the `.uf2` file onto the drive that appears.

### Which file

| Your controller | File |
|---|---|
| Any RP2040 controller (most of them) | `LeverRage_<version>_UnifiedRP2040.uf2` |
| RP2350 controllers | `LeverRage_<version>_UnifiedRP2350.uf2` |
| Waveshare RP2350B (48 GPIO) | `LeverRage_<version>_WaveshareRP2350BPlusW.uf2` |

The first time Lever < Rage starts on a controller with no device set, it opens web-config by itself so you can pick the device.

## Your device

Settings, **Your device**, at the top of the page.

1. Pick your controller from the list.
2. Click **Apply this device...**. The page lists what will be replaced, backs up your current settings, then asks you to press four buttons so it can confirm the device matches your controller's wiring.

Applying a device sets your base profile's buttons, the screen's button layouts, the LED positions and LED data pin, and the screen's I2C pins. Your other profiles and your macros are not touched.

On the one-firmware-per-chip builds there is also **Start fresh**: the controller gets all of the device's own settings (input modes, hotkeys, display, LEDs, add-ons), exactly as its own firmware would set them on a new controller, and restarts in web-config.

### Custom (hand-wired) device

Pick **Custom (hand-wired)...** at the top of the list.

1. Give it a name, for example "My Hitbox".
2. Pick a starting button layout:
   - **Blank**: you draw it yourself.
   - **Built-in layout**: pick a left and a right half.
   - **A device's layout**: start from any supported device's layout.
3. Click **Save custom device**.

Then fine-tune the layout in Display Configuration (the custom layout editor appears there for custom devices) and set your pins in Pin Mapping. Reboot to see the layout on the screen.

## Profiles

Profiles are kept in their own flash area, separate from the settings, as many as fit. The **Profiles** gauge in the footer shows how many storage blocks are in use.

Every profile has its own:

- pin mapping
- macros (15 per profile)
- keyboard keys and Send Key switches (when the Keyboard Interface is on)
- tournament setting

Only the active profile is loaded into memory. Switching profiles swaps in that profile's pins and macros.

### Managing profiles

Configuration, **Pin Mapping**.

- **+ Add Profile** adds a profile. **Copy base profile** starts it from your first profile.
- Profile names can be up to 32 characters.
- **Load <device> pins** puts a profile's pins back to your device's own mapping.
- Pin mapping reads the button you press: click a pin's capture button and press the button you want there.
- A save that would not fit in profile storage is blocked, and the footer shows why.

### Switching profiles on the controller

Settings, Hotkey Settings: set a hotkey to **Open Profile Picker**. Pressing it shows your profiles on the controller's screen. Scroll to one and select it.

## Tournament profiles

In a profile on the Pin Mapping page, switch on **Tournament profile**. Saving names it after your device, for example "COSMOX C16 Tournament".

While a tournament profile is active:

- macros, turbo, D-pad mode switching and the extra function keys are off (and not loaded)
- a button mapped to more than one pin keeps only its first pin
- SOCD is forced to the rule you pick: **Neutral** (Capcom Pro Tour) or **Up priority** (allowed at 2XKO events)
- the status bar shows **TOURNAMENT**

**Leave this profile from** decides how you get out of it: the profile picker with a confirm on screen, or web-config only.

## Macros

Configuration, **Macros Configuration**. Pick the profile at the top; each profile has its own 15 macros.

- Each macro has up to 28 steps.
- Macros 1-6 can each have their own button (set the pin to that macro in Pin Mapping).
- Macros 7-15 fire with the **Macro** button plus a trigger button.
- **Export** saves a macro to a file; **Import** loads one into a slot (it asks before overwriting).

## Web-config footer

The footer at the bottom of every page shows:

- **RAM**: memory in use
- **Flash**: firmware size
- **Profiles**: profile storage blocks in use

The gauges are amber and turn red above 90%.

## What changed from GP2040-CE

- **Removed: the Southpaw/Switched screen orientation option.** Mirrored controllers are separate devices in the device picker with their own layouts (for example Flatbox Rev5 Southpaw and Flatbox LED Mirrored).
- **Removed: the old LED fallback** that guessed LED positions. Every device now has its own LED layout.
- **Removed: the Display Configuration layout dropdowns.** The screen draws your device's own layout; custom devices use the custom layout editor.
- **Firmware files** are named `LeverRage_<version>_<board>.uf2`.
