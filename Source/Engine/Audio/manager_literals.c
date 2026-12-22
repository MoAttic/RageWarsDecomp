#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Audio diagnostics and their adjacent constants in the earlier European builds. */

const struct {
#if defined(VERSION_EU_X)
    char threadCheckEnd[4];
#endif
    char sourcePath[52];
    char dmaBuffer[16];
    char commandList[20];
    f32 rates[6];
    char commandCount[24];
    char dmaPointer[8];
    char messageCount[28];
    char codebookSize[28];
    char available[12];
} g_audioManagerChecks = {
#if defined(VERSION_EU_X)
    "L)\0R",
#endif
    "C:/Projects/DM/n64/Source/Engine/Audio/AUDIOMGR.cpp",
    "dmaBuffs[i].ptr",
    "__am.ACMDList[i]",
    { 30.0f, 0.0f, 60.0f, 0.0f, 30.0f, 0.0f },
    "cmdLen <= maxRSPCmds",
    "dmaPtr",
    "nextDMA < NUM_DMA_MESSAGES",
    "length<=CODEBOOK_ENTRY_SIZE",
    "pAvailable",
};

const struct {
    char sourcePath[64];
    char self[8];
    char bank[12];
    char bankVersion[16];
    char sequencerBank[76];
    f32 levels[4];
    char soundData[8];
    f32 gains[2];
    char soundIndex[36];
    char volumeIndex[36];
    char pitchIndex[36];
    char panIndex[32];
    char element[12];
    char position[8];
    char closestCamera[32];
    f32 channelLevels[5];
    char fractionRange[28];
    f32 rates[5];
    char camera[8];
} g_audioWorldChecks = {
    "_OBJECT_C:/Projects/DM/n64/Source/Engine/Audio/audioworld.cpp",
    "pThis",
    "bankdata",
    "bankdata[0]==2",
    "(u32)pThis->Sequencer.seqbankPtr == ( (u32)bankdata + bankdata[0]*8 + 4)",
    { 255.0f, 255.0f, 255.0f, 1.0f },
    "vpFSD",
    { 1.0f, 0.5f },
    "SFXIndex < pThis->NumberOfSounds",
    "index < pThis->NumVolumeEnvelopes",
    "index < pThis->NumPitchEnvelopes",
    "index < pThis->NumPanEnvelopes",
    "pElement",
    "vPos",
    "pThis->pCurrentClosestCamera",
    { 127.0f, 1.0f, 255.0f, 255.0f, 255.0f },
    "( f >= 0) && ( f <= 1.0f )",
    { 1.0f, 0.0f, 30.0f, 0.0f, 1.0f },
    "pCamera",
};

const struct {
    f32 scales[6];
    char sourcePath[56];
    char self[8];
    char audioWorld[4];
    char element[12];
    char position[8];
    char queue[8];
} g_audioQueueChecks = {
    { 1.0f, 1.0f, 1.0f, 40.0f, 1.0f, 1.0f },
    "RONEC:/Projects/DM/n64/Source/Engine/Audio/audqueue.cpp",
    "pThis",
    "AW",
    "pElement",
    "vPos",
    "pQue",
};

const struct {
    f32 range[2];
    char sourcePath[52];
    char randomBounds[20];
    char percentBounds[28];
    f32 percentages[4];
    char soundPosition[12];
    f32 panScales[4];
    char listenerPosition[12];
    f32 unit;
    char self[8];
    char closestCamera[16];
    char unreachable[8];
    char audioWorld[4];
    f32 units[3];
    char position[8];
    char element[12];
    f32 distances[4];
    char parameters[12];
    f32 channelScales[25];
    char voiceIndex[68];
    char voiceAllocated[48];
    f32 playbackScales[3];
    char channelIndex[52];
    char channelRange[48];
    char priority[16];
    char finalPriority[24];
} g_audioChannelChecks = {
    { 6000.0f, 60.0f },
    "C:/Projects/DM/n64/Source/Engine/Audio/channel.cpp",
    "RandMin <= RandMax",
    "MinPercent <= MaxPercent",
    { 100.0f, 100.0f, 1.0f, 1.0f },
    "pvSoundPos",
    { 100.0f, 1.0f, 64.0f, 64.0f },
    "pvEarsPos",
    1.0f,
    "pThis",
    "pClosestCamera",
    "FALSE",
    "AW",
    { 1.0f, 1.0f, 1.0f },
    "vPos",
    "pElement",
    { 1000.0f, 1000.0f, 1200.0f, 1200.0f },
    "pSoundParms",
    {
        1.0f, 0.800000012f, 1.0f, 1.0f, 1.0f,
        1.0f, 3072.0f, 3072.0f, 3072.0f, 3072.0f,
        0.5f, 0.25f, 0.5f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.39999998f, 1.39999998f, 0.600000024f, 0.600000024f,
    },
    "(pThis->ChannelNum >= 0) && (pThis->ChannelNum < MAX_VOICES_ALL )",
    "sndplayer->idlist[ pThis->ChannelNum ] != -1",
    { 0.075000003f, 90.0f, 32000.0f },
    "( Channel >= 0 ) && ( Channel < MAX_VOICES_ALL )",
    "(Channel >= 0) && ( Channel < MAX_VOICES_ALL )",
    "Priority <= 100",
    "FinalPriority <= 127",
};
#endif

#if defined(VERSION_EU_X)
/* Fragment of the check against osGetThreadId(NULL). */
const char g_threadComparison[4] = "== o";
#elif defined(VERSION_EU)
const char g_audioWorldPathPrefix[4] = "\0)AI";
const char g_audioQueueFull[20] = "sound queue full\0NLO";
#endif
