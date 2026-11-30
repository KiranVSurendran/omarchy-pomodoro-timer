# Pomo

A compact, translucent Pomodoro overlay for Omarchy. Launch Pomo from the app launcher to float the timer above your desktop. Its tray icon stays available while Pomo is running; click it to show or hide the overlay. Drag the strip below the title to move it, choose a focus or break session, and keep an eye on completed rounds. The interface follows Omarchy's accent color and Hyprland corner rounding.

## Build and run

From this directory, install the Omarchy desktop development tools if needed, then run:

```sh
./bin/build
./build/pomo
```

The project uses qmake6, make, a C++17 compiler, Qt 6 Quick and Qt Quick Controls. `./bin/install` builds an Arch package and installs it with `makepkg -fsi`.

## Shortcuts

| Key | Action |
| --- | --- |
| Space | Start or pause the timer |
| R | Reset the current session |
| Escape | Hide the overlay |
| Q | Quit |

Click the Pomo tray icon to show or hide the overlay. The icon remains available while the app is running. Focus rounds automatically queue a short break, with a long break after every four rounds; breaks never start until you press Space or click the button. Pomo saves today's round count. At the end of each focus round, it sends a desktop reminder to have water and take a short screen break; if desktop notifications are unavailable, it reports that in the overlay.

## Project layout

- `src/` contains the timer backend, theme watcher, QML interface, and Qt resource file.
- `pkgbuild/` contains the Arch package recipe, desktop launcher entry, and icon.
- `bin/` contains build and install commands.
