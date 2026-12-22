#ifndef DATA_ENGINE_AUDIO_AUDIO_TABLES_H
#define DATA_ENGINE_AUDIO_AUDIO_TABLES_H
#include "types.h"
#if defined(VERSION_DE)
extern float k_Raxplayer[3];
extern unsigned short k_GAudiopitchratiocurveEncodedHalfwords[12];
#endif
#if defined(VERSION_US_REV1)
extern unsigned int g_audiopitchratiocurve[6];
#endif
#if defined(VERSION_EU_X)
extern char g_ControlRestoreactorsnapshotEncodedBytes[12];
#endif
#if defined(VERSION_US_REV1)
extern char s_binariesText[12];
#endif
#endif
