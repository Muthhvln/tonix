# GUI

Run `acer-kbd-rgb-gui` after the kernel module is loaded. The GUI writes to `/dev/acer_kbd_rgb` through the same interface as the CLI.

The sleep timer schedules `acer-kbd-rgb off` through the current user's systemd manager. Closing the GUI does not cancel the timer.
