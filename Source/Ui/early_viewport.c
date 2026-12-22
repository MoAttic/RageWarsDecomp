#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* L, T, R and B survive across several segment boundaries. */
const struct {
    f32 bounds[2][4];
    char path[48];
    char left[8];
    char top[8];
    char horizontal[8];
    char vertical[8];
    char leftLabel[4];
} g_earlyViewportChecks = {
    {
        { -100000000.0f, -100000000.0f, 100000000.0f, 100000000.0f },
        { -100000000.0f, -100000000.0f, 100000000.0f, 100000000.0f },
    },
    "C:/Projects/DM/n64/Source/Ui/Quag/N64_Eng.cpp",
    "L >= 0", "T >= 0", "L <= R", "T <= B", "L",
};

#if defined(VERSION_EU)
const char g_earlyTopRightLabels[2][4] = { "T", "R" };
#endif

const struct {
    char bottom[4];
    char width[8];
} g_earlyBottomWidthLabels = { "B", "Width" };

#if defined(VERSION_EU)
const char g_earlyHeightLabel[8] = "Height\0K";
#else
const char g_earlyHeightLabel[4] = "Heig";
#endif

const struct {
    char path[48];
    char beforeInit[32];
    char creditsFile[24];
    char afterInit[32];
} g_earlyTsmosChecks = {
    "C:/Projects/DM/n64/Source/Ui/Tsmos/TSMOS.cpp",
    "TSMOS.m_bInitialized == FALSE",
    "..\\DATA\\TScredData.exp",
    "TSMOS.m_bInitialized == TRUE",
};

/* The surrounding text compares aFov to TSMOS_OLDFOV and TSMOS_NEWFOV. */
const f32 g_earlyFovScales[2] = { 1.69014084f, 1.62162161f };
const char g_earlyFovCheckFragment[8] = "DFOV || ";

#if defined(VERSION_EU)
const char g_earlyNumberFormat[4] = "%d\0E";
#endif
const char g_earlyPickupTextEnd[12] = "CT_PICKUCH";
#endif
