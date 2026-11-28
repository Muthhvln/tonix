# Protocol notes

The controller uses the proprietary ACPI device exposed as CLV0001 / DCHU.

Known RGB interface:

- UUID: `93f224e4-fbdc-4bbf-add6-db71bdc0afad`
- `_DSM` function: `0x67`
- payload: 4-byte buffer
- byte 0: green
- byte 1: red
- byte 2: blue
- byte 3: `0xF0`

Brightness uses the known firmware scaling values:

| Level | Scale |
|---:|---:|
| 0 | 0x00 |
| 1 | 0x2F |
| 2 | 0x5F |
| 3 | 0x8F |
| 4 | 0xBF |

Only function `0x67` is used. Do not experiment with undocumented firmware
functions from this project.
