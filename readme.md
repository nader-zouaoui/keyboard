# Git Gud

QMK firmware for Git Gud, a 64-key split ergonomic keyboard: 32 keys per half, a 128x32 SSD1306 OLED on each half, and a Pro Micro (ATmega32U4, Caterina bootloader) in each half. The halves talk over I2C through the TRRS cable (Pro Micro pins 2/3, D1/D0), the same bus the OLEDs use.

## Repository layout

| Path | Purpose |
| --- | --- |
| `keyboard.json` | Hardware definition: pins, USB IDs, split transport, enabled features, physical layout |
| `config.h` | Settings that have no `keyboard.json` equivalent (OLED size) |
| `rules.mk` | Build options that have no `keyboard.json` equivalent |
| `keymaps/via/keymap.c` | Keymap (4 layers) and OLED rendering |
| `keymaps/via/rules.mk` | Enables VIA |
| `keymaps/via/via.json` | VIA definition to load in usevia.app |
| `latest-firmware/git_gud_via.hex` | The firmware currently flashed on both halves |
| `hardware/ergogen.yml` | Ergogen source for the PCBs and case plates |

## Layers

| Layer | Reached with | Contents |
| --- | --- | --- |
| `_BASE` | default | QWERTY, arrows and Home/End in the inner columns |
| `_LOWER` | hold `MO(_LOWER)` (right thumb) | F1–F11, brackets and parentheses, `=` `-`, undo/cut/copy/paste, Page Up/Down |
| `_RAISE` | `TT(_RAISE)` (left thumb) | Arrow cluster on the left, numpad on the right |
| `_ADJUST` | not reachable | Placeholder |

The keymap in `keymap.c` is only the default. VIA stores its own copy in EEPROM, and that copy is what the keyboard uses. Flashing a new build resets the EEPROM copy to the default in `keymap.c`.

## Building

The firmware is built in the official QMK Docker image against qmk_firmware commit `863b30851949cf1f045328820d27bdc83d942190`.

One-time setup of a Docker volume with that QMK checkout (PowerShell):

```powershell
docker run --rm -v qmk_src:/qmk -w /qmk qmkfm/qmk_cli bash -c 'git init -q . && git remote add origin https://github.com/qmk/qmk_firmware.git && git fetch -q --depth 1 origin 863b30851949cf1f045328820d27bdc83d942190 && git checkout -q FETCH_HEAD && make git-submodule'
```

Build into `latest-firmware/`:

```powershell
docker run --rm -v qmk_src:/qmk -v "${PWD}:/kb:ro" -v "${PWD}/latest-firmware:/out" qmkfm/qmk_cli bash -c 'rm -rf /qmk/keyboards/git_gud && mkdir /qmk/keyboards/git_gud && cp -r /kb/config.h /kb/rules.mk /kb/keyboard.json /kb/keymaps /qmk/keyboards/git_gud/ && cd /qmk && qmk compile -kb git_gud -km via && cp .build/git_gud_via.hex /out/'
```

## Flashing

Flash each half on its own, with only that half plugged into USB. Install AVRDUDE with `winget install AVRDudes.AVRDUDE`, then:

1. Double-press the reset button on the half. Its bootloader shows up as a COM port (usually `COM3`) for about 8 seconds.
2. Within that window, run:

```powershell
$avrdude = "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\AVRDudes.AVRDUDE_Microsoft.Winget.Source_8wekyb3d8bbwe"
& "$avrdude\avrdude.exe" -C "$avrdude\avrdude.conf" -p m32u4 -c avr109 -P COM3 -b 57600 -U flash:w:latest-firmware/git_gud_via.hex:i
```

Call `avrdude.exe` through its install folder and pass `-C`. Through the `avrdude` command alias it cannot find its config file.

Plug USB into the left half. There is no handedness setting, so whichever half is on USB is treated as the left half. The USB half's OLED shows layer and modifier status; the other half's OLED shows artwork.

## VIA

1. Open https://www.usevia.app/ in Chrome or Edge.
2. In Settings, enable "Show Design tab".
3. In the Design tab, turn **off** "Use V2 definitions (deprecated)" and load `keymaps/via/via.json`.
4. Edit the keymap in the Configure tab. Changes are saved to the keyboard immediately.
