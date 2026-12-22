#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Loop, player and sequencer literals from the earlier European builds. */

const struct {
    f32 scales[3];
    char sourcePath[72];
    char self[8];
    char initialPosition[16];
} g_loopPoolChecks = {
    { 1.26999998f, 2.14748365e+09f, 1.0f },
    "ICKUP_MPLAYEC:/Projects/DM/n64/Source/Engine/Audio/LoopSoundPool.cpp",
    "pThis",
    "vpSndInitialPos",
};

const struct {
    char sourcePath[56];
    char self[8];
    char audioWorld[4];
    char player[12];
    char soundId[24];
    char worldPointer[20];
    char sampleIndex[52];
    f32 scales[3];
    char activeSound[24];
} g_raxPlayerChecks = {
    "C:/Projects/DM/n64/Source/Engine/Audio/RAXPlayer.cpp",
    "pThis",
    "AW",
    "PlayerPtr",
    "pThis->RAXSoundID >= 0",
    "pThis->AudioWorld",
    "SampleIndex < pThis->AudioWorld->NumberOfBinaries",
    { 30.0f, 0.0f, 100.0f },
    "pThis->RAXSoundID != -1",
};

const struct {
    f32 sampleLimits[3];
    char sourcePath[56];
    char self[8];
    char audioWorld[4];
    char player[12];
    char sequence[12];
} g_sequencerChecks = {
    { 22050.0f, 2.14748365e+09f, 32767.0f },
    "C:/Projects/DM/n64/Source/Engine/Audio/sequencer.cpp",
    "pThis",
    "AW",
    "pThis->seqp",
    "pThis->seq",
};

const struct {
    f32 scales[23];
    u32 trailingWords[2];
    char sourcePath[60];
} g_soundElementChecks = {
    {
        1.0f, 125.0f, 1.0f, 1.0f, 0.0166666675f,
        0.0166666675f, 0.0166666675f, 0.0166666675f, 0.100000001f, 32767.0f,
        100.0f, 100.0f, 0.699999988f, 100.0f, 32767.0f,
        0.100000001f, 0.100000001f, 60.0f, 32767.0f, 0.100000001f,
        0.100000001f, 60.0f, 1.0f,
    },
    { 0x7175B713, 0x9410 },
    "C:/Projects/DM/n64/Source/Engine/Audio/T2SoundElement.cpp",
};

const char g_raxSymbolFragment[4] = "Kequ";
#endif

#if defined(VERSION_EU)
const char g_raxSymbolEnd[8] = "\004.eos";
const char g_soundElementSelf[8] = "pThis\0JE";
#endif
