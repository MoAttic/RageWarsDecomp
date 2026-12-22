#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The embedded earlier build retains insthdr.cpp assertions and constants.
 * Address tables separate the literal groups in both European images. */
const char g_insthdrStrMplacProjectsDmN64Source[60] = "MPLAC:/Projects/DM/n64/Source/Engine/Instance/insthdr.cpp";
const char g_insthdrStrPthis[8] = "pThis";
const char g_insthdrStrPthisMPi[12] = "pThis->m_pI";
const char g_insthdrStrPthisMTypeITypes[24] = "pThis->m_Type < I_TYPES";
const char g_insthdrStrPthisMTypeIAnimated[28] = "pThis->m_Type == I_ANIMATED";

const char g_insthdrTextPplayer[8] = "pPlayer";
const u32 g_insthdrPlayerTextAndWords = 0;
const u32 g_insthdrZeroWordFirst = 0;
const u32 g_insthdrZeroWordSecond = 0;

const f32 g_insthdrThreeFloatsFirst[3] = { 256.0f, 81.9199982f, 61.4399986f };
const f32 g_insthdrThreeFloatsSecond[3] = { 122.879997f, 102.399994f, 0.0f };

const f32 g_insthdrAssertTextAndFloats[32] = {
    122.879997f, 1.41999996f, 1.41999996f, 1.41999996f, 1.0f, 1.0f,
    1.0f, 1.0f, 0.75f, 2.0f, 2.0f, 1.0f,
    1.0f, 2.0f, 2.0f, 1.0f, 1.0f, 1.0f,
    0.436332315f, 0.163624614f, 0.75f, 2.0f, 0.436332315f, 0.163624614f,
    0.75f, 2.0f, 25.0f, 18.75f, 0.75f, 2.0f,
    2.0f, 1.0f,
};

const char g_insthdrTextPvoutpos[12] = "pvOutPos";
const char g_insthdrTextPpoutregion[12] = "ppOutRegion";
const char g_insthdrTextCiNearregiontestDwflagsCollisionflag[56] = "!(ci_nearregiontest.dwFlags & COLLISIONFLAG_PHYSICS)";
const char g_insthdrTextPthisMPcurrentregion[24] = "pThis->m_pCurrentRegion";
const char g_insthdrTextCgameregionIscliffPthisMPcurrentregion[48] = "CGameRegion__IsCliff(pThis->m_pCurrentRegion)";
#endif
