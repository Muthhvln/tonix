# Acer KBD RGB 0.2.1

Linux/NixOS RGB keyboard controller for Acer Aspire Lite AL15G-52 systems exposing the CLV0001/DCHU ACPI interface.

## What is new

- GTK4 desktop application: `acer-kbd-rgb-gui`
- Color picker with arbitrary `#RRGGBB` values
- Brightness 0–4
- Keyboard sleep timer using the user systemd manager
- CLI accepts named colors or `#RRGGBB`
- Keeps the same known ACPI `_DSM` RGB function `0x67`

### Boot behavior

The current release deliberately does **not** write experimental ACPI effect functions. A safe persistent startup/restore option will be added after the basic GUI and arbitrary-color path are validated on the AL15G-52.

## Safety

The kernel module only calls the known RGB `_DSM` function `0x67`. It does not expose the undocumented `0x68–0x6A` functions.

Arbitrary RGB uses the same known packet path as the validated color presets; test it gradually. This project is not affiliated with Acer.
