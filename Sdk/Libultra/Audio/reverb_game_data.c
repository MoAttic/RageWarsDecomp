#include "Common/alfxparam.h"

/* G_COLLIDERETAINEDRECORDWORDS.CPP */
#if defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
/* 800C8DA4.CPP */
struct {
    u8 alignmentFill[12];
} g_reverbAngleRadiansAndFlagWord __attribute__((aligned(4))) = {
    { 0x3F, 0x5F, 0x66, 0xF4, 0x3F, 0x06, 0x0A, 0x93, 0x00, 0x00, 0x01, 0x00 }
};
#endif
#endif

/* SAVE.CPP */
#if defined(VERSION_US)
struct {
    char prefix[16];
    char fileName[16];
} s_audioSaveText = { "\0\0\0\017VID_MODEEX", "audio/save.c" };
#endif

/* SAVE.CPP */
#if !(defined(VERSION_US_REV1))
const float k_saveFloatConstantWords[9] = {
    3.0e+01f, 0.0f, 5.7762263e-06f, 32768.0f, 3.0517578e-05f, 1.0f,
    2.0f, 4.0f, 1.0f,
};
#endif

#if defined(VERSION_DE)
char s_SaveAudioSaveCText[12] =
    "audio/save.c";
#endif

#if defined(VERSION_US_REV1)
const float k_reverbRateAndTinyScale[3] = {
    3.0e+01f, 0.0f, 5.7762263e-06f,
};

/* ROM-grounded data: src/k_reverbHalfWordRangeAndInverse_Save.c */
const float k_reverbHalfWordRangeAndInverse[3] = {
    32768.0f, 3.0517578e-05f, 1.0f,
};

/* ROM-grounded data: src/k_reverbSmallScales_Save.c */
const float k_reverbSmallScales[3] = {
    2.0f, 4.0f, 1.0f,
};
#endif
