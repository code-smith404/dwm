# dwm + Polybar Configs

Personal **dwm** and **Polybar** configuration files, including a coordinated dusk color scheme, modules, scripts, and Rofi themes.

## Features

- Polybar `hack` bar designed for dwm's `anybar` setup
- Workspaces, window title, brightness, volume, network, battery, clock, and tray
- Matching colors and alternate minimal bar
- Rofi launcher, confirmation dialog, and power menu
- dwm keybindings, layouts, gaps, and appearance settings

## Repository structure

```text
.
├── dwm/
│   ├── config.h
│   └── patches/
│       ├── shiftview.c
│       └── vanitygaps.c
└── polybar/
    ├── config.ini
    ├── colors.ini
    ├── modules.ini
    ├── user_modules.ini
    ├── minimal/
    └── scripts/
```

## Requirements

- [Polybar](https://polybar.github.io/) and [Rofi](https://davatorium.github.io/rofi/)
- Nerd Fonts: Terminess, Symbols, and Hack
- A compatible dwm source tree with `anybar` support

> **Important:** This repository contains configuration snapshots, not the complete dwm source code. The dwm config expects `dwm.c` to already include the required `anybar` support.

## Quick install

Clone the repository:

```bash
git clone git@github.com:code-smith404/dwm.git ~/dwm-configs
```

The following commands create timestamped backups before replacing existing files.

### Install the Polybar theme

```bash
cd ~/dwm-configs && mkdir -p "$HOME/.config/polybar" && cp -a "$HOME/.config/polybar" "$HOME/.config/polybar.bak.$(date +%Y%m%d-%H%M%S)" && cp -a polybar/. "$HOME/.config/polybar/"
```

Start Polybar:

```bash
polybar -c "$HOME/.config/polybar/config.ini" hack &
```

### Install the dwm config

```bash
cd ~/dwm-configs && mkdir -p "$HOME/dwm/patches" && cp -a "$HOME/dwm/config.h" "$HOME/dwm/config.h.bak.$(date +%Y%m%d-%H%M%S)" && cp -a "$HOME/dwm/patches" "$HOME/dwm/patches.bak.$(date +%Y%m%d-%H%M%S)" && cp -a dwm/config.h "$HOME/dwm/config.h" && cp -a dwm/patches/. "$HOME/dwm/patches/"
```

Rebuild from your compatible dwm source tree:

```bash
cd ~/dwm && make clean && make
```

## Customization

- **Colors:** `polybar/colors.ini`
- **Modules:** `polybar/modules.ini` and `polybar/user_modules.ini`
- **Alternate bar:** `polybar/minimal/config.ini`
- **dwm appearance and keybindings:** `dwm/config.h`

## Notes

Some paths and hardware names are machine-specific. In particular, a few modules expect `BAT0`, `intel_backlight`, or `wpctl`, and some dwm keybindings reference Mango screenshot scripts. Adjust those settings for your system before installing.
