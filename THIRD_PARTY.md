# Third-party components

Everything bundled here is redistributable under its own licence.

| Component | Licence | Location |
|---|---|---|
| [MinHook](https://github.com/TsudaKageyu/minhook) | BSD 2-Clause | `third_party/minhook/` |
| [Oswald](https://github.com/googlefonts/OswaldFont) | SIL Open Font License 1.1 | `assets/fonts/Oswald-SemiBold.ttf` |
| [PromptFont](https://github.com/Shinmera/promptfont) | SIL Open Font License 1.1 | `assets/fonts/promptfont.ttf` |

[Dear ImGui](https://github.com/ocornut/imgui) (MIT) is **not** bundled — point
`IMGUI_DIR` at your own checkout. `testapp/main.cpp` is derived from ImGui's
`example_win32_directx12` sample and remains under ImGui's MIT licence.

The Oswald file is a static instance of the upstream variable font, generated
at weight 600 (SemiBold), because stb_truetype — which ImGui uses — reads only
static faces and would otherwise render the 400 default.

No game files, assets or code are included or required to build this.
