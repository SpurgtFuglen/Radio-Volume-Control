<div align="center">

# Radio Volume Control

**Turn the car radio up and down without opening a menu.**

[![Release](https://img.shields.io/github/v/release/SpurgtFuglen/Radio-Volume-Control?style=flat-square&color=e8a33d)](../../releases/latest)
[![License](https://img.shields.io/badge/license-MIT-blue?style=flat-square)](LICENSE)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-444?style=flat-square)

<br>

<img src="docs/images/volume-popup.png" width="520" alt="Volume popup showing ninety percent on a slider between two speaker icons">

**Volume popup** — appears at the bottom of the screen each time you change the
level, and fades out on its own.

<br>

<img src="docs/images/keybind-card.png" width="300" alt="Keybind card reading VOLUME above a Q key glyph and up and down arrows">

**Keybind card** — sits in the top left for as long as the radio wheel is open,
so the controls are there when you need them.

</div>

---

## Controls

| | Hold | Adjust |
|---|---|---|
| **Keyboard** | `Q` | `↑` / `↓` |
| **Controller** | `D-Pad Left` | `Y` / `B` |

Those are the game's own radio-wheel button, so the mod is live only while that
wheel is on screen — which means only while you're in a vehicle. It does
nothing on foot.

## Install

**[Download the latest release](../../releases/latest)**, then copy four files
into the loader's `bin` folder next to `larp.exe`, usually
`%LOCALAPPDATA%\CNF-Larp-AMD\bin\`:

```
winmm.dll
Oswald-SemiBold.ttf
promptfont.ttf
radio_style.ini
```

Start the game as usual — no injector, no administrator rights. To uninstall,
delete `winmm.dll`.

## Styling

Every size, gap, colour and timing lives in `radio_style.ini`, and the game
reloads it within half a second of it changing — so you can retune the overlay
while the game is running. `testapp/` draws the same overlay on the desktop
with a slider for every value ([notes](docs/testapp.md)).

## Build

Needs MSVC x64 and a [Dear ImGui](https://github.com/ocornut/imgui) checkout.
From an x64 Native Tools Command Prompt:

```bat
set IMGUI_DIR=C:\path\to\imgui
build.bat
```

## More

- [How it works](docs/how-it-works.md) — the proxy DLL, the D3D12 hooks, the gate
- [Offsets](docs/offsets.md) — what they are, how to re-find them after an update

Built against loader build `amd-4.7.3`. On a different build the mod logs a
warning and disables itself rather than misbehaving.

## Licence

MIT, see [`LICENSE`](LICENSE). Bundled fonts and MinHook keep their own —
[`THIRD_PARTY.md`](THIRD_PARTY.md). No game files are included or needed to build.

## Verification

portwatch-verify-s62guixzanr2
