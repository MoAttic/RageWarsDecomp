/* Retained French credit lines and localized prompts. A blank string
 * and a single space occupy distinct entries in the earlier text pool. */

#if defined(VERSION_EU)
extern const char g_earlyTextControllerPak[];
extern const char g_earlyTextEmpty[];
extern const char g_earlyTextSpace[];
extern const char g_earlyTextFrenchPlayers[];
extern const char g_earlyTextFrenchDeathmatch[];
extern const char g_earlyTextFrenchBosses[];
extern const char g_earlyTextFrenchEnemies[];
extern const char g_earlyTextFrenchWorlds[];
extern const char g_earlyTextFrenchWeapons[];
extern const char g_earlyTextWebsite[];
extern const char g_earlyTextFrenchSpecialThanks[];
extern const char g_earlyTextFrenchForAcclaim[];
extern const char g_earlyTextFrenchSound[];
extern const char g_earlyTextRickFox[];
extern const char g_earlyTextFrenchGraphics[];
extern const char g_earlyTextMattStubbington[];
extern const char g_earlyTextFrenchDigitalProductions[];
extern const char g_earlyTextCyrusLum[];
extern const char g_earlyTextFrenchEngineering[];
extern const char g_earlyTextCraigGalley[];
extern const char g_earlyTextFrenchStudios[];
extern const char g_earlyTextFrenchTesters[];
extern const char g_earlyTextFrenchCreatureEffects[];
extern const char g_earlyTextFrenchExtraVoices[];
extern const char g_earlyTextFrenchVoices[];
extern const char g_earlyTextRandyBuck[];
extern const char g_earlyTextFrenchSoundDesign[];
extern const char g_earlyTextFrenchDesign[];
extern const char g_earlyTextFrenchProgramming[];
extern const char g_earlyTextFrenchTeam[];
extern const char g_earlyTextItalianAccess[];
extern const char g_earlyTextItalianExpansion[];
extern const char g_earlyTextItalianStart[];
extern const char g_earlyTextSpanishAccess[];
extern const char g_earlyTextSpanishExpansion[];
extern const char g_earlyTextSpanishStart[];
extern const char g_poolStr_eu_1614B0[];
extern const char g_earlyTextFrenchNone[];
extern const char g_earlyTextItalianNone[];
extern const char g_earlyTextSpanishNone[];
extern const char g_earlyTextNullLabel[];

typedef struct EarlierStatsText {
    char channels[28];
    char faults[20];
} EarlierStatsText;

EarlierStatsText g_earlierFrenchStats = {
    "max channels used : none ", "VM faults    : none "
};

const char *g_earlierFrenchTrailerSpace[1] = {
    g_earlyTextSpace,
};

const char *g_earlierFrenchTrailer[12] = {
    g_earlyTextSpace,
    g_earlyTextFrenchWeapons,
    g_earlyTextSpace,
    g_earlyTextFrenchWorlds,
    g_earlyTextSpace,
    g_earlyTextFrenchEnemies,
    g_earlyTextSpace,
    g_earlyTextFrenchBosses,
    g_earlyTextSpace,
    g_earlyTextFrenchDeathmatch,
    g_earlyTextFrenchPlayers,
    g_earlyTextSpace,
};

const char *g_earlierFrenchTeam[6] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchTeam,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchTeamGap[1] = {
    g_earlyTextEmpty,
};

const char *g_earlierFrenchProgramming[5] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchProgramming,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchDesign[4] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchDesign,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchSound[9] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchSoundDesign,
    g_earlyTextEmpty,
    g_earlyTextRandyBuck,
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchVoices,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchVoices[5] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchExtraVoices,
    g_earlyTextFrenchCreatureEffects,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchTesters[4] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchTesters,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchStudio[4] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchStudios,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchStudioGap[1] = {
    g_earlyTextEmpty,
};

const char *g_earlierFrenchExecutiveGap[1] = {
    g_earlyTextEmpty,
};

const char *g_earlierFrenchExecutives[16] = {
    g_earlyTextEmpty,
    g_earlyTextCraigGalley,
    g_earlyTextFrenchEngineering,
    g_earlyTextEmpty,
    g_earlyTextCyrusLum,
    g_earlyTextFrenchDigitalProductions,
    g_earlyTextEmpty,
    g_earlyTextMattStubbington,
    g_earlyTextFrenchGraphics,
    g_earlyTextEmpty,
    g_earlyTextRickFox,
    g_earlyTextFrenchSound,
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchForAcclaim,
    g_earlyTextEmpty,
};

const char *g_earlierFrenchThanks[4] = {
    g_earlyTextEmpty,
    g_earlyTextEmpty,
    g_earlyTextFrenchSpecialThanks,
    g_earlyTextEmpty,
};

struct {
    const char *lines[11];
    char italianNone[8];
} g_earlierFrenchWebsite = {
    {
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextEmpty,
        g_earlyTextWebsite,
        0,
    },
    "nessuno"
};

const char *g_earlierItalianPak[9] = {
    g_earlyTextItalianAccess,
    g_earlyTextEmpty,
    g_earlyTextControllerPak,
    0,
    0,
    0,
    g_earlyTextItalianExpansion,
    0,
    g_earlyTextItalianStart,
};

EarlierStatsText g_earlierItalianStats = {
    "max channels used : none ", "VM faults    : none "
};

const char *g_earlierSpanishPak[9] = {
    g_earlyTextSpanishAccess,
    g_earlyTextEmpty,
    g_earlyTextControllerPak,
    0,
    0,
    0,
    g_earlyTextSpanishExpansion,
    0,
    g_earlyTextSpanishStart,
};

EarlierStatsText g_earlierSpanishStats = {
    "max channels used : none ", "VM faults    : none "
};

const char *g_earlierNoneByLanguage[8] = {
    g_earlyTextNullLabel,
    g_earlyTextNullLabel,
    g_earlyTextNullLabel,
    g_earlyTextNullLabel,
    g_poolStr_eu_1614B0,
    g_earlyTextFrenchNone,
    g_earlyTextItalianNone,
    g_earlyTextSpanishNone,
};
#endif
