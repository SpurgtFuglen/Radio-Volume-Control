// ---------------------------------------------------------------------------
// radio_overlay.h   (v3 — bottom of screen, game-matched styling)
//
// Layout, top to bottom:
//
//              70%                 <- value, large caps
//         RADIO VOLUME             <- label, smaller caps, muted
//    (o  ———————▪———————  o)))     <- speaker, track + handle, speaker
//
// Styled after the game's own radio wheel: uppercase letter-spaced text with
// a drop shadow, a thin uniform track with a small block handle, all over a
// scrim that fades upward from the bottom edge.
//
// Pure ImGui draw-list rendering — no dependency on D3D12, the game, or the
// mod. The same file is used by the test app and the injected DLL.
//
// Usage, once per frame, after ImGui::NewFrame():
//
//     RadioOverlay_Draw(g_overlayState, g_overlayStyle, deltaSeconds);
//
// When the volume changes:
//
//     g_overlayState.volume = newVolume;
//     RadioOverlay_Show(g_overlayState);
// ---------------------------------------------------------------------------

#pragma once

#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cfloat>

// --- configuration ---------------------------------------------------------

struct RadioOverlayStyle {
    // Placement — anchorY is where the track sits, as a fraction of height
    float anchorY     = 0.9490f;
    float trackWidth  = 350.0f;
    float trackHeight = 10.0f;

    // Handle: the small block that slides along the track
    float handleWidth  = 12.0f;
    float handleHeight = 11.0f;
    float handleRound  = 2.0f;
    bool  fillTrack    = false;   // the game's station slider is unfilled

    // Speaker icons either side
    bool  showIcons   = true;
    float iconGap     = 30.0f;    // from track end to icon centre
    float iconSize    = 25.0f;
    int   iconWaves   = 3;        // waves on the right-hand speaker

    // Text
    float valueSize     = 45.0f;
    float labelSize     = 35.0f;
    float valueSpacing  = 3.50f;   // letter spacing, px
    float labelSpacing  = 1.50f;
    float gapValueLabel = 10.0f;  // value -> label
    float gapLabelTrack = 25.0f;  // label -> track

    // Optional prompt line under the track. Off by default now that the
    // keybind card below covers the same job in its own place.
    bool  showPrompt     = false;
    float promptSize     = 24.0f;
    float promptSpacing  = 2.0f;
    float gapTrackPrompt = 18.0f; // track -> prompt

    // Keybind card: a standing illustration of the controls, shown for as long
    // as the game's radio screen is open. Positioned independently of the
    // volume popup; anchors are fractions of the screen. The title reuses the
    // popup's label styling and the glyph line reuses the prompt styling, so
    // the two elements stay visually of a piece.
    bool  keysShow        = true;
    float keysAnchorX     = 0.055f;
    float keysAnchorY     = 0.780f;
    float keysRowGap      = 10.0f;  // title -> glyph line
    float keysSlidePixels = 12.0f;
    float keysTitleSize   = 44.0f;  // the card's own title, independent of
    float keysTitleSpacing= 3.0f;   // the popup's RADIO VOLUME line
    float keysTitleOutline= 2.0f;   // real outline, drawn all the way around
    ImU32 keysTitleColor  = IM_COL32(255, 255, 255, 240);

    // Scrim, fading upward from the bottom edge
    bool  showScrim    = true;
    float scrimHeight  = 600.0f;
    ImU32 scrimBottom  = IM_COL32(85, 85, 85, 130);

    // Colours
    ImU32 textPrimary  = IM_COL32(255, 255, 255, 255);
    ImU32 textMuted    = IM_COL32(255, 255, 255, 190);
    ImU32 textShadow   = IM_COL32(0, 0, 0, 195);
    ImU32 trackOn      = IM_COL32(255, 255, 255, 255);
    ImU32 trackOff     = IM_COL32(255, 255, 255, 72);
    ImU32 iconColor    = IM_COL32(255, 255, 255, 205);

    float shadowOffset = 2.70f;

    // Timing
    float holdSeconds = 2.00f;
    float fadeSeconds = 0.25f;
    float slidePixels = 10.0f;
};

struct RadioOverlayState {
    int   volume    = 5;
    int   maxVolume = 10;
    const char* label = "RADIO VOLUME";

    // UTF-8 PromptFont glyphs for the current input device. `prompt` is the
    // optional single line under the track; promptUp / promptDown feed the
    // keybind card. Null hides the element.
    const char* prompt      = nullptr;
    const char* promptUp    = nullptr;
    const char* promptDown  = nullptr;
    const char* keysTitle   = "VOLUME";

    bool  pinned  = false;   // true = never fade out (design mode)

    // True while the game's radio wheel is open. The overlay shows for exactly
    // as long as the wheel is up and closes with it, so the button prompt sits
    // alongside the game's own radio UI.
    bool  held    = false;

    // internal
    float visible     = 0.0f;   // volume popup
    float keysVisible = 0.0f;   // keybind card
    float timer   = 1e9f;
    float shownVolume = 5.0f;
    bool  wasHeld = false;
};

// --- helpers ---------------------------------------------------------------

static inline ImU32 RadioOverlay_Alpha(ImU32 col, float a) {
    ImVec4 v = ImGui::ColorConvertU32ToFloat4(col);
    v.w *= a;
    return ImGui::ColorConvertFloat4ToU32(v);
}

static inline float RadioOverlay_EaseOut(float t) {
    t = (t < 0.0f) ? 0.0f : (t > 1.0f ? 1.0f : t);
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

static inline void RadioOverlay_Show(RadioOverlayState& s) {
    s.timer = 0.0f;
}

// ImGui has no letter-spacing, so glyphs are placed one at a time. Stepping
// per code point rather than per byte matters: the PromptFont button glyphs
// are three-byte UTF-8 sequences, and walking bytes would draw each as three
// broken characters.
static inline int RadioOverlay_NextChar(const char* p) {
    const unsigned char c = (unsigned char)*p;
    if (c < 0x80)           return 1;
    if ((c & 0xE0) == 0xC0) return 2;
    if ((c & 0xF0) == 0xE0) return 3;
    if ((c & 0xF8) == 0xF0) return 4;
    return 1;   // stray continuation byte; step over it
}

static inline float RadioOverlay_MeasureSpaced(ImFont* font, float size,
                                               const char* text, float spacing) {
    float w = 0.0f;
    bool any = false;
    for (const char* p = text; *p; ) {
        const int n = RadioOverlay_NextChar(p);
        w += font->CalcTextSizeA(size, FLT_MAX, 0.0f, p, p + n).x + spacing;
        p += n;
        any = true;
    }
    if (any && w > 0.0f) w -= spacing;
    return w;
}

static inline void RadioOverlay_TextSpaced(ImDrawList* dl, ImFont* font, float size,
                                           ImVec2 pos, ImU32 col,
                                           const char* text, float spacing) {
    for (const char* p = text; *p; ) {
        const int n = RadioOverlay_NextChar(p);
        dl->AddText(font, size, pos, col, p, p + n);
        pos.x += font->CalcTextSizeA(size, FLT_MAX, 0.0f, p, p + n).x + spacing;
        p += n;
    }
}

// Draws the text offset in eight directions to build a real outline, rather
// than the single offset copy that reads as a drop shadow.
static inline void RadioOverlay_TextOutlined(ImDrawList* dl, ImFont* font, float size,
                                             ImVec2 pos, ImU32 fill, ImU32 outline,
                                             const char* text, float spacing,
                                             float thickness) {
    if (thickness > 0.0f) {
        const float t = thickness;
        const ImVec2 offs[8] = {
            ImVec2(-t, 0.0f), ImVec2(t, 0.0f), ImVec2(0.0f, -t), ImVec2(0.0f, t),
            ImVec2(-t, -t),   ImVec2(t, -t),   ImVec2(-t, t),    ImVec2(t, t)
        };
        for (int i = 0; i < 8; i++)
            RadioOverlay_TextSpaced(dl, font, size,
                                    ImVec2(pos.x + offs[i].x, pos.y + offs[i].y),
                                    outline, text, spacing);
    }
    RadioOverlay_TextSpaced(dl, font, size, pos, fill, text, spacing);
}

static inline void RadioOverlay_TextCentered(ImDrawList* dl, ImFont* font, float size,
                                             float cx, float y, ImU32 col, ImU32 shadow,
                                             const char* text, float spacing,
                                             float shadowOffset) {
    const float w = RadioOverlay_MeasureSpaced(font, size, text, spacing);
    const ImVec2 p(cx - w * 0.5f, y);
    if (shadowOffset > 0.0f)
        RadioOverlay_TextSpaced(dl, font, size,
                                ImVec2(p.x, p.y + shadowOffset), shadow, text, spacing);
    RadioOverlay_TextSpaced(dl, font, size, p, col, text, spacing);
}

// Speaker glyph, drawn rather than loaded so there are no assets to ship.
// waves == 0 draws a bare speaker, which is what marks the quiet end.
static inline void RadioOverlay_DrawSpeaker(ImDrawList* dl, ImVec2 c, float size,
                                            ImU32 col, int waves) {
    const float u = size / 16.0f;

    // Shift left so the glyph reads as centred once the waves are added
    const float ox = (waves > 0) ? -3.0f * u : 0.0f;
    c.x += ox;

    // Body
    dl->AddRectFilled(ImVec2(c.x - 6.0f * u, c.y - 3.0f * u),
                      ImVec2(c.x - 2.0f * u, c.y + 3.0f * u),
                      col, 1.0f * u);

    // Cone
    dl->PathClear();
    dl->PathLineTo(ImVec2(c.x - 2.0f * u, c.y - 3.0f * u));
    dl->PathLineTo(ImVec2(c.x + 2.5f * u, c.y - 7.0f * u));
    dl->PathLineTo(ImVec2(c.x + 2.5f * u, c.y + 7.0f * u));
    dl->PathLineTo(ImVec2(c.x - 2.0f * u, c.y + 3.0f * u));
    dl->PathFillConvex(col);

    // Waves
    for (int i = 0; i < waves && i < 4; i++) {
        const float r = (3.5f + (float)i * 2.8f) * u;
        dl->PathClear();
        dl->PathArcTo(ImVec2(c.x + 2.5f * u, c.y), r, -0.85f, 0.85f, 18);
        dl->PathStroke(col, 0, 1.5f * u);
    }
}

// --- main draw -------------------------------------------------------------

static inline void RadioOverlay_Draw(RadioOverlayState& s,
                                     const RadioOverlayStyle& st,
                                     float dt) {
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.1f) dt = 0.1f;

    // Closes on whichever comes first: the modifier being released, or
    // holdSeconds elapsing since the last change. Holding the modifier does
    // not keep it alive, and does not summon it on its own.
    if (s.held) {
        s.wasHeld = true;
    } else if (s.wasHeld) {
        s.wasHeld = false;
        s.timer = 1e9f;          // released: close now, don't wait out the hold
    }

    s.timer += dt;

    // Two independent elements. The volume popup rides the change timer and
    // also closes the moment the radio screen does; the keybind card simply
    // mirrors whether that screen is open.
    const float step      = (st.fadeSeconds > 0.0f) ? (dt / st.fadeSeconds) : 1.0f;
    const float volTarget = (s.pinned || s.timer < st.holdSeconds) ? 1.0f : 0.0f;
    const float keyTarget = (s.pinned || s.held) ? 1.0f : 0.0f;

    if (s.visible < volTarget)      s.visible = (std::min)(volTarget, s.visible + step);
    else if (s.visible > volTarget) s.visible = (std::max)(volTarget, s.visible - step);

    if (s.keysVisible < keyTarget)      s.keysVisible = (std::min)(keyTarget, s.keysVisible + step);
    else if (s.keysVisible > keyTarget) s.keysVisible = (std::max)(keyTarget, s.keysVisible - step);

    if (s.visible <= 0.001f && s.keysVisible <= 0.001f) return;

    const float barSpeed = 16.0f;
    s.shownVolume += ((float)s.volume - s.shownVolume) * (std::min)(1.0f, dt * barSpeed);

    const float a    = RadioOverlay_EaseOut(s.visible);
    const float ka   = RadioOverlay_EaseOut(s.keysVisible);
    const float sink = (1.0f - a) * st.slidePixels;   // slides down while fading

    ImGuiViewport* vp = ImGui::GetMainViewport();
    const ImVec2 origin = vp->Pos;
    const ImVec2 size   = vp->Size;

    const float cx = origin.x + size.x * 0.5f;
    const float tY = origin.y + size.y * st.anchorY + sink;

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImFont* font = ImGui::GetFont();

    // --- keybind card ------------------------------------------------------
    if (st.keysShow && ka > 0.001f && s.prompt && *s.prompt) {
        const float kx = origin.x + size.x * st.keysAnchorX
                       - (1.0f - ka) * st.keysSlidePixels;
        float ky = origin.y + size.y * st.keysAnchorY;

        const ImU32 shadow = RadioOverlay_Alpha(st.textShadow, ka);

        // Title, with its own size, spacing, colour and outline.
        if (s.keysTitle && *s.keysTitle) {
            RadioOverlay_TextOutlined(dl, font, st.keysTitleSize, ImVec2(kx, ky),
                                      RadioOverlay_Alpha(st.keysTitleColor, ka),
                                      shadow, s.keysTitle, st.keysTitleSpacing,
                                      st.keysTitleOutline);
            ky += st.keysTitleSize + st.keysRowGap;
        }

        // Glyph line: modifier plus the two directions.
        if (st.shadowOffset > 0.0f)
            RadioOverlay_TextSpaced(dl, font, st.promptSize,
                                    ImVec2(kx, ky + st.shadowOffset), shadow,
                                    s.prompt, st.promptSpacing);
        RadioOverlay_TextSpaced(dl, font, st.promptSize, ImVec2(kx, ky),
                                RadioOverlay_Alpha(st.textPrimary, ka),
                                s.prompt, st.promptSpacing);
    }

    if (a <= 0.001f) return;   // nothing further for the volume popup

    // --- scrim, dark at the bottom edge, fading upward ---------------------
    if (st.showScrim) {
        const float bottom = origin.y + size.y;
        dl->AddRectFilledMultiColor(
            ImVec2(origin.x, bottom - st.scrimHeight),
            ImVec2(origin.x + size.x, bottom),
            IM_COL32(0, 0, 0, 0),
            IM_COL32(0, 0, 0, 0),
            RadioOverlay_Alpha(st.scrimBottom, a),
            RadioOverlay_Alpha(st.scrimBottom, a));
    }

    // --- text, stacked above the track -------------------------------------
    const bool muted = (s.volume <= 0);

    char value[32];
    if (muted) snprintf(value, sizeof(value), "MUTED");
    else       snprintf(value, sizeof(value), "%d%%",
                        (int)std::lround(100.0f * (float)s.volume / (float)s.maxVolume));

    const float labelY = tY - st.gapLabelTrack - st.labelSize;
    const float valueY = labelY - st.gapValueLabel - st.valueSize;

    RadioOverlay_TextCentered(dl, font, st.valueSize, cx, valueY,
                              RadioOverlay_Alpha(st.textPrimary, a),
                              RadioOverlay_Alpha(st.textShadow, a),
                              value, st.valueSpacing, st.shadowOffset);

    RadioOverlay_TextCentered(dl, font, st.labelSize, cx, labelY,
                              RadioOverlay_Alpha(st.textMuted, a),
                              RadioOverlay_Alpha(st.textShadow, a),
                              s.label, st.labelSpacing, st.shadowOffset);

    // --- track -------------------------------------------------------------
    const float tL = cx - st.trackWidth * 0.5f;
    const float tR = cx + st.trackWidth * 0.5f;
    const float hh = st.trackHeight * 0.5f;

    dl->AddRectFilled(ImVec2(tL, tY - hh), ImVec2(tR, tY + hh),
                      RadioOverlay_Alpha(st.trackOff, a), hh);

    const float frac = (s.maxVolume > 0)
                     ? (std::max)(0.0f, (std::min)(1.0f, s.shownVolume / (float)s.maxVolume))
                     : 0.0f;
    const float hx = tL + st.trackWidth * frac;

    if (st.fillTrack && frac > 0.001f) {
        dl->AddRectFilled(ImVec2(tL, tY - hh), ImVec2(hx, tY + hh),
                          RadioOverlay_Alpha(st.trackOn, a), hh);
    }

    dl->AddRectFilled(ImVec2(hx - st.handleWidth * 0.5f, tY - st.handleHeight * 0.5f),
                      ImVec2(hx + st.handleWidth * 0.5f, tY + st.handleHeight * 0.5f),
                      RadioOverlay_Alpha(st.trackOn, a), st.handleRound);

    // --- button prompt -----------------------------------------------------
    if (st.showPrompt && s.prompt && *s.prompt) {
        RadioOverlay_TextCentered(dl, font, st.promptSize, cx,
                                  tY + st.gapTrackPrompt,
                                  RadioOverlay_Alpha(st.textMuted, a),
                                  RadioOverlay_Alpha(st.textShadow, a),
                                  s.prompt, st.promptSpacing, st.shadowOffset);
    }

    // --- speaker icons -----------------------------------------------------
    if (st.showIcons) {
        const ImU32 ic = RadioOverlay_Alpha(st.iconColor, a);
        RadioOverlay_DrawSpeaker(dl, ImVec2(tL - st.iconGap, tY), st.iconSize, ic, 0);
        RadioOverlay_DrawSpeaker(dl, ImVec2(tR + st.iconGap, tY), st.iconSize, ic,
                                 st.iconWaves);
    }
}
