# Git Gud

QMK firmware for Git Gud, a 64-key split ergonomic keyboard: 32 keys per half, a 128x32 SSD1306 OLED on each half, and a Pro Micro (ATmega32U4, Caterina bootloader) in each half. The halves talk over I2C through the TRRS cable (Pro Micro pins 2/3, D1/D0), the same bus the OLEDs use.

## Repository layout

| Path | Purpose |
| --- | --- |
| `keyboard.json` | Hardware definition: pins, USB IDs, split transport, enabled features, physical layout |
| `config.h` | Settings that have no `keyboard.json` equivalent: handedness from EEPROM, I2C speed and timeouts, OLED size, no MCU sleep during USB suspend |
| `rules.mk` | Build options that have no `keyboard.json` equivalent |
| `git_gud.c` | Frees a stuck I2C bus when the link to the other half drops |
| `keymaps/via/layers.h` | Layer names |
| `keymaps/via/keymap.c` | Keymap (4 layers) and the LOWER + RAISE = ADJUST rule |
| `keymaps/via/display.c` | OLED screen |
| `keymaps/via/rules.mk` | Enables VIA and adds `display.c` to the build |
| `keymaps/via/via.json` | VIA definition to load in usevia.app |
| `latest-firmware/git_gud_via.hex` | The firmware currently flashed on both halves |
| `latest-firmware/handedness-*.eep` | One-byte EEPROM images that tell each half which side it is |
| `tools/oled-preview/` | Renders `display.c` to a PNG without flashing |
| `hardware/ergogen.yml` | Ergogen source for the PCBs and case plates |

## Layers

| Layer | Reached with | Contents |
| --- | --- | --- |
| `_BASE` | default | QWERTY, arrows and Home/End in the inner columns |
| `_LOWER` | hold `MO(_LOWER)` (right thumb) | F1–F11, brackets and parentheses, `=` `-`, undo/cut/copy/paste, Page Up/Down |
| `_RAISE` | `TT(_RAISE)` (left thumb) | Arrow cluster on the left, numpad on the right |
| `_ADJUST` | LOWER and RAISE together | `QK_BOOT` on both Esc keys; mute/volume down/volume up on U/I/O, previous/play/next on J/K/L |

The keymap in `keymap.c` is only the default. VIA stores its own copy in EEPROM, and that copy is what the keyboard uses. Flashing a new build resets the EEPROM copy to the default in `keymap.c`.

## OLED screen

![OLED preview](tools/oled-preview/preview.png)

From top to bottom: bonfire logo, title (replaced by a CAPS badge while Caps Lock is on), current layer with a dot per layer, Control/Shift/Option/Command tiles that fill in while held, and words per minute with a graph of the last 28 seconds.

Both OLEDs sit on the same I2C bus at the same address, so they always show the same picture. Only the USB half draws.

To preview changes to `display.c` without flashing, render it to `tools/oled-preview/preview.png`:

```powershell
docker run --rm -v "${PWD}:/kb" -w /kb qmkfm/qmk_cli bash -c 'gcc -std=gnu11 -Wall -o /tmp/sim -Itools/oled-preview "-DQMK_KEYBOARD_H=\"sim.h\"" tools/oled-preview/main.c keymaps/via/display.c && /tmp/sim > /tmp/frames.txt && python3 tools/oled-preview/render.py /tmp/frames.txt tools/oled-preview/preview.png'
```

## Reliability

The keyboard used to freeze in two ways. Both needed a USB replug to recover:

- **After the PC slept or locked, with the screens blank.** While USB was suspended, the USB half put its MCU into power-down sleep and sometimes missed the resume. `NO_SUSPEND_POWER_DOWN` keeps the MCU awake while suspended (it still turns the OLEDs off and can wake the PC), and `usb.suspend_wakeup_delay` gives the halves 200 ms to settle after waking.
- **Rarely, while typing, with the screens frozen on the last image.** A glitch on the I2C lines in the TRRS cable could leave the bus stuck. Every OLED and split transfer then waited out its timeout, so the keyboard barely scanned. The bus now runs at 100 kHz instead of 400 kHz, transfers time out after 20 ms instead of 100 ms, and `git_gud.c` frees a stuck bus once a second while the other half is unreachable: it clocks SCL up to 9 times, sends a STOP and resets the I2C peripheral.

## Building

The firmware is built in the official QMK Docker image against qmk_firmware commit `863b30851949cf1f045328820d27bdc83d942190`.

One-time setup of a Docker volume with that QMK checkout (PowerShell):

```powershell
docker run --rm -v qmk_src:/qmk -w /qmk qmkfm/qmk_cli bash -c 'git init -q . && git remote add origin https://github.com/qmk/qmk_firmware.git && git fetch -q --depth 1 origin 863b30851949cf1f045328820d27bdc83d942190 && git checkout -q FETCH_HEAD && make git-submodule'
```

Build into `latest-firmware/`:

```powershell
docker run --rm -v qmk_src:/qmk -v "${PWD}:/kb:ro" -v "${PWD}/latest-firmware:/out" qmkfm/qmk_cli bash -c 'rm -rf /qmk/keyboards/git_gud && mkdir /qmk/keyboards/git_gud && cp -r /kb/config.h /kb/rules.mk /kb/keyboard.json /kb/git_gud.c /kb/keymaps /qmk/keyboards/git_gud/ && cd /qmk && qmk compile -kb git_gud -km via && cp .build/git_gud_via.hex /out/'
```

## Flashing

Install AVRDUDE with `winget install AVRDudes.AVRDUDE`. Flash one half at a time, with only that half plugged into USB:

1. Enter the bootloader: hold LOWER and RAISE and press Esc (`QK_BOOT`), or double-press the reset button. The bootloader shows up as a COM port (usually `COM3`) for about 8 seconds.
2. Within that window, run:

```powershell
$avrdude = "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\AVRDudes.AVRDUDE_Microsoft.Winget.Source_8wekyb3d8bbwe"
& "$avrdude\avrdude.exe" -C "$avrdude\avrdude.conf" -p m32u4 -c avr109 -P COM3 -b 57600 -U flash:w:latest-firmware/git_gud_via.hex:i
```

Call `avrdude.exe` through its install folder and pass `-C`. Through the `avrdude` command alias it cannot find its config file.

**Which half to flash.** The keymap and the OLED screen run only on the half plugged into USB; the other half just scans its keys. Changes to `keymap.c` or `display.c` therefore only need the USB half flashed. Changes to `keyboard.json`, `config.h` or `rules.mk` can change how the halves talk to each other, so flash both.

**Handedness.** Each half reads its side from EEPROM (`EE_HANDS`), so either half can be the one plugged into USB. A new half, or one whose EEPROM was cleared, needs its side written once. Add the matching file to the command above:

```powershell
-U eeprom:w:latest-firmware/handedness-left.eep:i
-U eeprom:w:latest-firmware/handedness-right.eep:i
```

These files write only the handedness byte (EEPROM address 14) and leave the rest of the EEPROM alone.

## VIA

1. Open https://www.usevia.app/ in Chrome or Edge.
2. In Settings, enable "Show Design tab".
3. In the Design tab, turn **off** "Use V2 definitions (deprecated)" and load `keymaps/via/via.json`.
4. Edit the keymap in the Configure tab. Changes are saved to the keyboard immediately.
