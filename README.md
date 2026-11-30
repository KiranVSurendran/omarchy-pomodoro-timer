# Pomo

A calm Pomodoro timer for Omarchy. Pick a focus or break session, start a round, and keep an eye on your completed rounds. The interface follows Omarchy's accent color and Hyprland corner rounding.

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
| Q | Quit |

## Project layout

- `src/` contains the timer backend, theme watcher, QML interface, and Qt resource file.
- `pkgbuild/` contains the Arch package recipe, desktop launcher entry, and icon.
- `bin/` contains build and install commands.
