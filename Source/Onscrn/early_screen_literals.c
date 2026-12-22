#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier screen layout, glyph checks and per frame statistics. */

const struct {
    f32 scales[33];
    u32 backgroundColor;
} g_earlyScreenLayout = {
    {
        255.0f, 640.0f, 480.0f, 0.5f, 5.0f,
        0.5f, 5.0f, 4.0f, 0.75f, 0.75f,
        2.0f, 2.0f, 2.0f, 2.0f, 2.14748365e+09f,
        2.0f, 2.0f, 0.25f, 0.25f, 320.0f,
        240.0f, 4.0f, -0.75f, -0.5f, 2.0f,
        2.0f, 2.0f, 2.0f, 256.0f, 0.5f,
        2.14748365e+09f, 2.0f, 2.0f,
    },
    0x1841,
};

const struct {
    char path[40];
    char assertion[8];
} g_earlyScreenDiagnostics = {
    "C:/Projects/DM/n64/Source/onscrn.cpp",
    "FALSE",
};

const struct {
    f32 fontWidths[8];
    char asciiRange[44];
    char positionRange[40];
    char minimumPercent[16];
    char maximumPercent[16];
    char camera[8];
    f32 layout[19];
    char geometry[20];
    char collision[28];
    char lighting[32];
    char visibility[36];
    char total[32];
    char outside[32];
    char outsideCulled[32];
    char inside[32];
    char insideCulled[32];
    char drawn[32];
    char ai[4];
    char staticCount[16];
    char enemyCount[16];
    char platformCount[16];
    char generatorCount[16];
    char turretCount[16];
    char throwableCount[16];
    char doorCount[16];
    char destructibleCount[16];
    char pickupCount[16];
    char interactiveCount[16];
    char actionCount[16];
    char playerCount[16];
    char sound[4];
    char channels[20];
    char heap[16];
    f32 shadowTint[3];
} g_earlyFontDiagnostics = {
    {
        24.0f, 12.0f, 8.0f, 6.0f, 16.0f,
        16.0f, 8.0f, 1.0f,
    },
    "(Ascii >= 0) && (Ascii < MAX_CHARACTERS)",
    "(Pos >= 0) && (Pos < MAX_CHARACTERS)",
    "Percent >= 0",
    "Percent <= 100",
    "pCamera",
    {
        4.65661287e-10f, 0.75f, 1.0f, 9.0f, 15.0f,
        27.0f, 1.0f, 1.5f, 27.0f, 1.0f,
        1.5f, 0.400000006f, 0.400000006f, 1.0f, 1.0f,
        0.400000006f, 0.400000006f, 1.0f, 1.0f,
    },
    "Polys %d Verts %d",
    "collision ram usage %dk ",
    "grid sec: active %d  lights %d",
    "vis info             static anim",
    "total                %d     %d",
    "outside view         %d     %d",
    "outside view vis cul %d     %d",
    "inside view          %d     %d",
    "inside view vis cul  %d     %d",
    "total drawn          %d     %d",
    "ais",
    "static       %d",
    "enemy        %d",
    "platform     %d",
    "generator    %d",
    "turret       %d",
    "throwable    %d",
    "door         %d",
    "destructible %d",
    "pickup       %d",
    "interactive  %d",
    "action       %d",
    "player       %d",
    "snd",
    "channels       %d",
    "Aud heap : %d",
    { 1.0f, 0.699999988f, 0.699999988f },
};

const struct {
    f32 unit;
    f32 fixedPointScale[2];
    f32 quarterScale[4];
    f32 rotation[2];
    f32 decimalScales[3];
    f32 legend[6];
} g_earlyCompassLayout = {
    1.0f,
    { 65536.0f, 65536.0f },
    { 0.25f, 0.25f, 0.25f, 0.25f },
    { -90.0f, -90.0f },
    { 0.001f, 0.01f, 0.1f },
    { 13.0f, 0.7f, 1.0f, 13.0f, 1.0f, 1.0f },
};

const struct {
    f32 viewport[3];
    char textureAlignment[28];
    char opacityAlignment[28];
    f32 spacing[20];
    char dataAlignment[28];
    char graphicSet[12];
    char frameInfo[12];
    char rampAlignment[40];
} g_earlyGlyphChecks = {
    { 284.0f, 222.0f, 0.5f },
    "!((DWORD)pTexture & 0x07)",
    "!((DWORD)pOpacity & 0x07)",
    {
        4.0f, 4.0f, 4.0f, 4.0f, 4.0f,
        4.0f, 4.0f, 4.0f, 1.0f, 1.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 1.0f,
        1.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    },
    "(((DWORD)pData) & 0x7) == 0",
    "pGraphicSet",
    "pFrameInfo",
    "(((u32)font_ramp_texture) & 0x7) == 0",
};
#endif
