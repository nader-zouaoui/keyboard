# git_gud

![git_gud](imgur.com image replace me!)

_A short description of the keyboard/project_

-   Keyboard Maintainer: [Nader Zouaoui](https://github.com/nader.zouauoi)
-   Hardware Supported: _The PCBs, controllers supported_
-   Hardware Availability: _Links to where you can find this hardware_

Make example for this keyboard (after setting up your build environment):

    make git_gud:default

Make example for VIA (use usevia.app):

    make git_gud:via

Flashing example for this keyboard:

    make git_gud:default:flash

Flashing example for VIA:

    make git_gud:via:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## VIA / usevia.app

If usevia.app reports an invalid protocol version or fails to fetch a v3 definition, the device is likely running a non-VIA firmware or an older VIA protocol. Rebuild and flash the `via` keymap from a recent QMK checkout, then reconnect in usevia.app. If you still see the error, try the VIA desktop app with the `keymaps/via/via.json` definition.

## Bootloader

Enter the bootloader in 3 ways:

-   **Bootmagic reset**: Hold down the key at (0,0) in the matrix (usually the top left key or Escape) and plug in the keyboard
-   **Physical reset button**: Briefly press the button on the back of the PCB - some may have pads you must short instead
-   **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
