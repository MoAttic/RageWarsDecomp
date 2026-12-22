#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* SDK audio constants interleaved with source paths and fragments of earlier debug symbols. */

const struct {
    char symbol[4];
    f32 scales[12];
    f32 microsPerSecond;
    f32 middle[3];
    f32 microsPerSecondCopy;
    f32 tail[4];
} g_earlyAudioTiming = {
    "AWAR",
    {
        30.0f, 0.0f, 1.0f, 0.0f, 30.0f,
        0.0f, 1.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f,
    },
    1000000.0f,
    { 0.0f, 30.0f, 0.0f },
    1000000.0f,
    { 0.0f, 30.0f, 0.0f, 2.14748365e+09f },
};

const struct {
    char symbol[12];
    char sourcePath[20];
    f32 limits[2];
} g_earlyCompactPlayerLiterals = {
    "_OBJECT_EX",
    "audio/csplayer.c",
    { 2.14748365e+09f, 0.0f },
};

const struct {
    f32 levels[3];
    char symbol[4];
    f32 pitchScales[3];
    char tag[8];
    char sourcePath[20];
    f32 limits[2];
} g_earlySequencePlayerLiterals = {
    { 127.0f, 2.14748365e+09f, 1.0f },
    "CLE_",
    { 1.0f, 1.00057781f, 0.99942255f },
    "_BLOEX",
    "audio/seqplayer.c",
    { 2.14748365e+09f, 0.0f },
};

const struct {
    f32 levels[6];
    char firstSymbol[8];
    f32 scales[4];
    f32 microsPerSecond;
    f32 microsPerSecondCopy;
    f32 limits[3];
    char lastSymbol[4];
} g_earlySequenceTiming = {
    { 127.0f, 2.14748365e+09f, 1.0f, 1.0f, 1.0f, 0.0f },
    "0AI_OBJE",
    { 1.0f, 0.0f, 30.0f, 0.0f },
    1000000.0f,
    1000000.0f,
    { 30.0f, 0.0f, 2.14748365e+09f },
    "DLUS",
};

const struct {
    f32 scales[2];
    char symbol[8];
} g_earlySoundPrefix = {
    { 1.0f, 0.0f },
    "3AI_OBJE",
};

const struct {
    f32 scale;
    char tag[4];
    char sourcePath[20];
} g_earlySoundPlayerLiterals = {
    9.99999975e-05f,
    "EX",
    "audio/sndplayer.c",
};

const struct {
    f64 integerLimit;
    char symbol[12];
    char sourcePath[20];
    f32 scales[4];
} g_earlySynthesizerLiterals = {
    2147483647.0,
    "_3D_PARTEX",
    "audio/synthesizer.c",
    { 9.99999997e-07f, 0.5f, 9.99999997e-07f, 0.5f },
};

const struct {
    f32 scales[16];
    char symbol[12];
    char sourcePath[12];
} g_earlyEnvelopeLiterals = {
    {
        6.5f, 0.0f, 0.00100000005f, 0.0f, 30.0f,
        0.0f, 5.77622632e-06f, 1.0f, 0.5625f, 0.0f,
        1.0f, 0.0f, 0.5625f, 0.0f, 6.5f,
        0.0f,
    },
    "RAGTAGeqEX",
    "audio/env.c",
};

const struct {
    f32 scales[11];
    char symbol[16];
} g_earlyFilterLiterals = {
    {
        0.00100000005f, 0.0f, 30.0f, 0.0f, 5.77622632e-06f,
        32768.0f, 3.05175781e-05f, 1.0f, 2.0f, 4.0f,
        1.0f,
    },
    "JECT_SPECIALEX",
};

const char g_earlyAudioTag[4] = "EX";
#endif
