#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* These links use the earlier runtime layout. EU preserves the thread
 * names. Both European images retain the Pak messages and legal text. */
extern const char g_earlyTextIdle[];
extern const char g_earlyTextMain[];
extern const char g_earlyTextFault[];
extern const char g_earlyTextDecompressor[];
extern const char g_earlyTextLoader[];
extern const char g_earlyTextCache[];
extern const char g_earlyTextDefragger[];
extern const char g_earlyTextScheduler[];
extern const char g_earlyTextAudio[];
extern const char g_earlyTextAccessing[];
extern const char g_earlyTextEmpty[];
extern const char g_earlyTextControllerPak[];
extern const char g_earlyTextExpansionPak[];
extern const char g_earlyTextPressAnyButton[];
extern const char g_earlyTextFrenchAccess[];
extern const char g_earlyTextGameTitle[];
extern const char g_earlyTextAcclaimCopyright[];
extern const char g_earlyTextAllRights[];
extern const char g_earlyTextTurokCopyright[];
extern const char g_earlyTextOtherCharacters[];
extern const char g_earlyTextRelatedCharacters[];
extern const char g_earlyTextTrademarks[];
extern const char g_earlyTextAcclaimComics[];
extern const char g_earlyTextDevelopedBy[];
extern const char g_earlyTextIguana[];
extern const char g_earlyTextStudio[];
extern const char g_earlyTextDivision[];
extern const char g_earlyTextAcclaimName[];
extern const char g_earlyTextAcclaimYear[];
extern const char g_earlyTextEntertainment[];
extern const char g_earlyTextAcclaimTrademark[];
extern const char g_earlyTextAcclaimRights[];
extern const char g_earlyTextSpace[];
extern const char g_frenchCreditsLicenceText[32];

const struct {
    const char *names[10];
    s32 sentinel;
    u32 enabled;
    f32 scale;
} g_earlyThreadDirectory = {
    {
        g_earlyTextIdle, g_earlyTextMain, g_earlyTextFault,
        g_earlyTextDecompressor, g_earlyTextLoader, g_earlyTextCache,
        g_earlyTextDefragger, g_earlyTextScheduler, g_earlyTextAudio, 0,
    },
    -1, 1, 1.0f,
};

const struct {
    u32 record;
    char none[8];
    const char *access[3];
    const char *unused[3];
    const char *expansion;
    const char *separator;
    const char *prompt;
} g_earlyPakPrompts = {
    0x9666, "none",
    { g_earlyTextAccessing, g_earlyTextEmpty, g_earlyTextControllerPak },
    { 0, 0, 0 },
    g_earlyTextExpansionPak, 0, g_earlyTextPressAnyButton,
};

const char g_earlyNoTypeMessage[24] = "type         :  none";

const struct {
    const char *access[4];
    const char *notices[22];
} g_earlyFrenchNotices = {
    { g_earlyTextFrenchAccess, g_earlyTextEmpty, g_earlyTextControllerPak, 0 },
    {
        g_earlyTextGameTitle, g_earlyTextAcclaimCopyright, g_earlyTextAllRights,
        g_earlyTextTurokCopyright, g_earlyTextAllRights, g_earlyTextOtherCharacters,
        g_earlyTextRelatedCharacters, g_earlyTextTrademarks, g_earlyTextAcclaimComics,
        g_earlyTextAllRights, g_earlyTextDevelopedBy, g_earlyTextIguana,
        g_earlyTextStudio, g_earlyTextDivision, g_earlyTextAcclaimName,
        g_earlyTextAcclaimYear, g_earlyTextEntertainment, g_earlyTextAcclaimTrademark,
        g_earlyTextAcclaimRights, g_earlyTextSpace, g_frenchCreditsLicenceText, 0,
    },
};
#endif
