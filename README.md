# Radio Volume Control

Separate volume control for the in-car radio, with an on-screen display that
matches the game's own HUD.

Hold the radio-wheel button and nudge up or down: the radio gets louder or
quieter on its own, without touching the Media slider in the settings menu and
without opening a menu at all.

* **Keyboard** — hold `Q`, then `↑` / `↓`
* **Controller** — hold `D-Pad Left`, then `Y` / `B`

The keys are the game's own radio-wheel button, so the mod is only ever live
while that wheel is on screen — which means only while you're in a vehicle.
It does nothing on foot.

## What it draws

Two independent elements, rendered into the game's own swap chain so they work
in fullscreen as well as borderless:

* a **keybind card**, top left, for as long as the radio wheel is open
* a **volume popup**, bottom centre, whenever the level changes

Both use Oswald and PromptFont, so the type and the button glyphs sit
comfortably next to the game's HUD rather than looking bolted on.

## Install

1. Build, or grab `winmm.dll` from a release.
2. Copy into the loader's `bin\` folder, beside `larp.exe`:
   * `winmm.dll`
   * `Oswald-SemiBold.ttf`
   * `promptfont.ttf`
   * `radio_style.ini`
3. Start the game as usual.

No injector and no administrator rights. To uninstall, delete `winmm.dll`.

## Styling

Every size, gap, colour and timing lives in `radio_style.ini`, and **both the
game and the test app reload it within half a second of it changing** — so the
overlay can be retuned while the game is running, with no rebuild and no
restart.

`testapp/` holds a desktop harness with sliders for every value and a Save
button that writes the file back out. See [`docs/testapp.md`](docs/testapp.md).

## Build

Needs Visual Studio Build Tools (MSVC x64) and a [Dear ImGui](https://github.com/ocornut/imgui)
checkout. From an **x64 Native Tools Command Prompt**:

```
set IMGUI_DIR=C:\path\to\imgui
build.bat
```

Output is `build\winmm.dll`.

## How it works

`larp.exe` imports `winmm.dll`, and Windows searches the executable's own
directory before `System32` — so a `winmm.dll` in `bin\` is loaded first. It
re-exports all 181 functions straight through to the real one, and starts the
mod on the way past. That gets the mod running before the game initialises,
which is both simpler and better-timed than injecting afterwards.

The overlay hooks `IDXGISwapChain::Present` and `ResizeBuffers`, plus
`ID3D12CommandQueue::ExecuteCommandLists` — the last of those only to capture
the game's command queue, which ImGui's D3D12 backend needs and which a swap
chain won't hand over.

Volume is a plain write to the game's master media-volume value. The settings
screen keeps its own cached copy, so the Media slider still reads whatever you
last set it to; the mod's changes are independent and don't persist into your
saved settings.

Offsets and how to re-derive them after a game update: [`docs/offsets.md`](docs/offsets.md).

## Compatibility

Built against the loader in `BUILD.txt` as `amd-4.7.3` (commit `3b762b7`).

The three memory offsets are specific to that build. If the game or the loader
updates, the mod degrades rather than breaks: it logs a warning to
`radio_mod_log.txt` and, if the gate offset looks wrong, turns the gate off
instead of locking you out.

## Licence

MIT — see [`LICENSE`](LICENSE). Bundled components keep their own licences, listed in
[`THIRD_PARTY.md`](THIRD_PARTY.md). No game files are included or needed to build.
