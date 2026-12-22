#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier onscrn.cpp switch destinations. The resource switch shares
 * entries for modes 2 and 3 and for modes 4 and 5, as in the live code. */

extern const u32 g_earlyFontWidthMode0[];
extern const u32 g_earlyFontWidthMode1[];
extern const u32 g_earlyFontWidthMode2[];
extern const u32 g_earlyFontWidthMode3[];
extern const u32 g_earlyFontWidthMode4[];
extern const u32 g_earlyFontWidthMode5[];
extern const u32 g_earlyFontWidthMode6[];

const u32 *const g_earlyFontWidthTable[7] = {
    g_earlyFontWidthMode0, g_earlyFontWidthMode1,
    g_earlyFontWidthMode2, g_earlyFontWidthMode3,
    g_earlyFontWidthMode4, g_earlyFontWidthMode5,
    g_earlyFontWidthMode6,
};

extern const u32 g_earlyShadowMode0And1[];
extern const u32 g_earlyShadowMode2[];
extern const u32 g_earlyShadowMode3[];
extern const u32 g_earlyShadowMode4[];
extern const u32 g_earlyShadowMode5[];
extern const u32 g_earlyShadowMode6[];

const u32 *const g_earlyShadowTable[7] = {
    g_earlyShadowMode0And1, g_earlyShadowMode0And1,
    g_earlyShadowMode2, g_earlyShadowMode3,
    g_earlyShadowMode4, g_earlyShadowMode5,
    g_earlyShadowMode6,
};

const u32 g_earlyShadowPaddingTable = 0;

extern const u32 g_earlyCompassMode0[];
extern const u32 g_earlyCompassMode1[];
extern const u32 g_earlyCompassMode2[];
extern const u32 g_earlyCompassMode3[];
extern const u32 g_earlyCompassMode4[];
extern const u32 g_earlyCompassMode5[];

const u32 *const g_earlyCompassTable[6] = {
    g_earlyCompassMode0, g_earlyCompassMode1,
    g_earlyCompassMode2, g_earlyCompassMode3,
    g_earlyCompassMode4, g_earlyCompassMode5,
};

extern const u32 g_earlyFontResourceTwo[];
extern const u32 g_earlyFontResourceOne[];
extern const u32 g_earlyFontResourceSix[];
extern const u32 g_earlyFontResourceFive[];
extern const u32 g_earlyFontResourceSeven[];

const u32 *const g_earlyFontResourceTable[7] = {
    g_earlyFontResourceTwo, g_earlyFontResourceOne,
    g_earlyFontResourceSix, g_earlyFontResourceSix,
    g_earlyFontResourceFive, g_earlyFontResourceFive,
    g_earlyFontResourceSeven,
};

const u32 g_earlyResourcePaddingTable = 0;

extern const u32 g_earlyGlyphMode0[];
extern const u32 g_earlyGlyphMode1[];
extern const u32 g_earlyGlyphMode2[];
extern const u32 g_earlyGlyphMode3[];
extern const u32 g_earlyGlyphMode4[];
extern const u32 g_earlyGlyphMode5[];
extern const u32 g_earlyGlyphMode6[];

const u32 *const g_earlyGlyphTable[7] = {
    g_earlyGlyphMode0, g_earlyGlyphMode1,
    g_earlyGlyphMode2, g_earlyGlyphMode3,
    g_earlyGlyphMode4, g_earlyGlyphMode5,
    g_earlyGlyphMode6,
};
#endif
