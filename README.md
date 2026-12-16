<div align="center">

# Radio Volume Control

**Turn the car radio up and down without opening a menu.**

A volume control for the in-car radio, independent of the Media slider, with
an on-screen display drawn into the game's own renderer.

[![Release](https://img.shields.io/github/v/release/SpurgtFuglen/Radio-Volume-Control?style=flat-square&color=e8a33d)](../../releases/latest)
[![License](https://img.shields.io/badge/license-MIT-blue?style=flat-square)](LICENSE)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-444?style=flat-square)
![Loader](https://img.shields.io/badge/larp-amd--4.7.3-666?style=flat-square)

<img src="docs/images/volume-popup.png" width="520" alt="Volume popup: ninety percent, with a slider between two speaker icons">

<img src="docs/images/keybind-card.png" width="300" alt="Keybind card: VOLUME, with Q plus up and down arrow glyphs">

</div>

---

## Controls

| | Hold | Adjust |
|---|---|---|
| **Keyboard** | `Q` | `↑` / `↓` |
| **Controller** | `D-Pad Left` | `Y` / `B` |

Those are the game's own radio-wheel button. The mod is live only while that
wheel is on screen — which means only while you're in a vehicle. **It does
nothing on foot.**

## What it draws

Two independent elements, rendered into the game's D3D12 swap chain, so they
work in exclusive fullscreen as well as borderless:

- a **keybind card**, top left, for as long as the radio wheel is open
- a **volume popup**, bottom centre, whenever the level changes

Both are set in Oswald with PromptFont button glyphs, so the type and the
icons sit next to the game's HUD rather than looking bolted on.

## Install

> **[Download the latest release](../../releases/latest)**

Copy four files into the loader's `bin` folder, next to `larp.exe` — usually
`%LOCALAPPDATA%\CNF-Larp-AMD\bin\`:

```
winmm.dll
Oswald-SemiBold.ttf
promptfont.ttf
radio_style.ini
```

Start the game as usual. **No injector, no administrator rights, nothing to
run first.**

To uninstall, delete `winmm.dll`. Nothing else was modified.

## Styling

Every size, gap, colour and timing lives in `radio_style.ini`, and **both the
game and the test app reload it within half a second of it changing** — so you
can retune the overlay with the game running, no rebuild and no restart.

```ini
keysAnchorX        = 0.0180
keysTitleSize      = 60.0000
keysTitleOutline   = 3.2000
keysTitleColor     = 255,255,255,240
```

`testapp/` is a desktop harness that draws the same overlay with a slider for
every value and a Save button that writes the file back out —
see [`docs/testapp.md`](docs/testapp.md).

## How it works

**Loading.** `larp.exe` imports `winmm.dll`, and Windows searches the
executable's own directory before `System32`. A `winmm.dll` in `bin\` is
therefore loaded first; it re-exports all 181 functions straight through to the
real one and starts the mod on the way past. That gets the mod running before
the game initialises — simpler and better-timed than injecting afterwards.

**Rendering.** The overlay hooks `IDXGISwapChain::Present` and `ResizeBuffers`,
plus `ID3D12CommandQueue::ExecuteCommandLists` — the last of those only to
capture the game's command queue, which ImGui's D3D12 backend needs and which a
swap chain won't hand over. Display size is taken from the back buffer rather
than the window, since the game renders at a different resolution than its
client rect.

**Volume.** A plain write to the game's master media-volume value. The settings
screen keeps its own cached copy, so the Media slider still reads whatever you
last set it to — the mod's changes are independent and don't persist into your
saved settings.

**The gate.** A byte that the game sets while its radio wheel is open. Because
both modifiers *are* the radio-wheel button, gating on it means the mod is
active exactly when the wheel is, and never on foot.

Offsets and the procedure for re-deriving them after a game update are in
[`docs/offsets.md`](docs/offsets.md) — including a section on the approaches
that **didn't** work, to save anyone repeating them.

## Build

Needs Visual Studio Build Tools (MSVC x64) and a
[Dear ImGui](https://github.com/ocornut/imgui) checkout. From an **x64 Native
Tools Command Prompt**:

```bat
set IMGUI_DIR=C:\path\to\imgui
build.bat
```

Output is `build\winmm.dll`.

## Repository layout

```
src/              the mod - overlay, hooks, proxy exports
assets/           fonts and the default radio_style.ini
testapp/          desktop harness for designing the overlay
tools/            forwarder generator, legacy injector
third_party/      MinHook
docs/             offsets, test app notes
```

## Compatibility

Built against loader build `amd-4.7.3` (commit `3b762b7`). The memory offsets
are specific to it.

If the game or loader updates, the mod degrades rather than breaks: it writes a
warning to `radio_mod_log.txt` and, if the gate offset no longer looks like a
flag, turns the gate off instead of locking you out.

## Licence

MIT — see [`LICENSE`](LICENSE). Bundled components keep their own licences,
listed in [`THIRD_PARTY.md`](THIRD_PARTY.md).

**No game files, assets or code are included, redistributed, or required to
build this.**
