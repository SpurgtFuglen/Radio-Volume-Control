// ---------------------------------------------------------------------------
// radio_style_io.h
//
// Reads and writes RadioOverlayStyle as a plain key=value file, so the look
// can be changed without recompiling. The test app watches the file and
// reloads it the moment it changes; the mod reads it once at startup.
//
// One field list drives both saving and loading, so a new style field only
// has to be added in one place below.
// ---------------------------------------------------------------------------

#pragma once

#include "radio_overlay.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

#define RADIO_STYLE_FLOATS(X)                                                  \
    X(anchorY) X(trackWidth) X(trackHeight)                                    \
    X(handleWidth) X(handleHeight) X(handleRound)                              \
    X(iconGap) X(iconSize)                                                     \
    X(valueSize) X(labelSize) X(valueSpacing) X(labelSpacing)                  \
    X(gapValueLabel) X(gapLabelTrack)                                          \
    X(promptSize) X(promptSpacing) X(gapTrackPrompt)                           \
    X(scrimHeight) X(shadowOffset)                                             \
    X(holdSeconds) X(fadeSeconds) X(slidePixels)                               \
    X(keysAnchorX) X(keysAnchorY) X(keysRowGap) X(keysSlidePixels)              \
    X(keysTitleSize) X(keysTitleSpacing) X(keysTitleOutline)

#define RADIO_STYLE_BOOLS(X)                                                   \
    X(fillTrack) X(showIcons) X(showPrompt) X(showScrim) X(keysShow)

#define RADIO_STYLE_INTS(X)                                                    \
    X(iconWaves)

#define RADIO_STYLE_COLORS(X)                                                  \
    X(scrimBottom) X(textPrimary) X(textMuted) X(textShadow)                   \
    X(trackOn) X(trackOff) X(iconColor) X(keysTitleColor)

// --- save ------------------------------------------------------------------

static inline bool RadioStyle_Save(const char* path, const RadioOverlayStyle& st) {
    FILE* f = fopen(path, "w");
    if (!f) return false;

    fprintf(f, "# RadioVolumeMod overlay style.\n");
    fprintf(f, "# Edited live: the test app reloads this whenever it changes.\n");
    fprintf(f, "# Colours are r,g,b,a with each channel 0-255.\n\n");

#define SAVE_F(name) fprintf(f, "%-16s = %.4f\n", #name, st.name);
    RADIO_STYLE_FLOATS(SAVE_F)
#undef SAVE_F

    fprintf(f, "\n");
#define SAVE_B(name) fprintf(f, "%-16s = %d\n", #name, st.name ? 1 : 0);
    RADIO_STYLE_BOOLS(SAVE_B)
#undef SAVE_B

#define SAVE_I(name) fprintf(f, "%-16s = %d\n", #name, st.name);
    RADIO_STYLE_INTS(SAVE_I)
#undef SAVE_I

    fprintf(f, "\n");
#define SAVE_C(name)                                                           \
    fprintf(f, "%-16s = %u,%u,%u,%u\n", #name,                                 \
            (unsigned)((st.name >> IM_COL32_R_SHIFT) & 0xFF),                  \
            (unsigned)((st.name >> IM_COL32_G_SHIFT) & 0xFF),                  \
            (unsigned)((st.name >> IM_COL32_B_SHIFT) & 0xFF),                  \
            (unsigned)((st.name >> IM_COL32_A_SHIFT) & 0xFF));
    RADIO_STYLE_COLORS(SAVE_C)
#undef SAVE_C

    fclose(f);
    return true;
}

// --- load ------------------------------------------------------------------

static inline bool RadioStyle_Load(const char* path, RadioOverlayStyle& st) {
    FILE* f = fopen(path, "r");
    if (!f) return false;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* hash = strchr(line, '#');
        if (hash) *hash = 0;

        char* eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0;

        char key[64] = {};
        if (sscanf(line, "%63s", key) != 1) continue;
        const char* val = eq + 1;
        while (*val == ' ' || *val == '\t') val++;

#define LOAD_F(name) if (strcmp(key, #name) == 0) { st.name = (float)atof(val); continue; }
        RADIO_STYLE_FLOATS(LOAD_F)
#undef LOAD_F

#define LOAD_B(name) if (strcmp(key, #name) == 0) { st.name = (atoi(val) != 0); continue; }
        RADIO_STYLE_BOOLS(LOAD_B)
#undef LOAD_B

#define LOAD_I(name) if (strcmp(key, #name) == 0) { st.name = atoi(val); continue; }
        RADIO_STYLE_INTS(LOAD_I)
#undef LOAD_I

#define LOAD_C(name)                                                           \
        if (strcmp(key, #name) == 0) {                                         \
            int r = 0, g = 0, b = 0, a = 255;                                  \
            if (sscanf(val, "%d,%d,%d,%d", &r, &g, &b, &a) >= 3)               \
                st.name = IM_COL32(r, g, b, a);                                \
            continue;                                                          \
        }
        RADIO_STYLE_COLORS(LOAD_C)
#undef LOAD_C
    }

    fclose(f);
    return true;
}
