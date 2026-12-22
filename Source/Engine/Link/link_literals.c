#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const struct {
    f32 scales[2];
    char sourcePath[44];
    char effectIndex[68];
    char camera[8];
    char regionSent[20];
    char instanceSent[20];
    char effectFormat[16];
} g_linkDiagnostics = {
    { 255.0f, 255.0f },
    "C:/Projects/DM/n64/Source/Engine/link.cpp",
    "pLink->m_nEffectInstance < CScene__GetAnimInstanceCount(GetScene())",
    "pCamera", "region link sent", "instance link sent", "effect on %s"
};

const struct {
    char instance[8];
    f32 constant;
} g_linkInstanceCheck = { "pInst", 4.0f };

const char g_linkEndText[4] = "eos";
#endif

#if defined(VERSION_EU)
const char g_linkFormatParts[2][4] = { "%s", " " };
const u8 g_linkRetainedBytes[4] = { 'q', 'u', 4, '.' };
#endif
