#if defined(VERSION_US) || defined(VERSION_US_REV1)
#include "Common/effectcontribution.h"

struct ParticleQuadRenderSetup {
    Gfx commands[12];
} g_particleQuadRenderSetup = {
    {
        gsSPSetOtherMode(G_SETOTHERMODE_H, 14, 2, 0x00000000),
        gsSPTexture(0x8000, 0x8000, 0, 0, 1),
        gsSPGeometryMode(0x060400, 0x00000000),
        gsSPGeometryMode(0x000000, 0x00210004),
        gsDPSetCombineLERP(0, 0, 0, 0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
        gsSPSetOtherMode(G_SETOTHERMODE_L, 3, 29, 0xC8104B50),
        gsMoveWd(4, 0x0004, 0x00000001),
        gsMoveWd(4, 0x000C, 0x00000001),
        gsMoveWd(4, 0x0014, 0x0000FFFF),
        gsMoveWd(4, 0x001C, 0x0000FFFF),
        gsSPVertex(g_particleQuadVertices, 4, 0),
        gsSPEndDisplayList(),
    },
};
#endif

#if defined(VERSION_EU_X)































































































#include "Fx/fx_address_symbols.h"




























typedef struct FillFade {
    f32 alpha;
    f32 target;
} FillFade;

struct ParticleQuadRenderSetup {
    unsigned int words0[70];
    char text1[8];
} g_particleQuadRenderSetup = {
    {
        0xE3001001, 0x00000000, 0xD7000002, 0x80008000, 0xD9F9FBFF, 0x00000000, 0xD9FFFFFF, 0x00210004,
        0xFCFF97FF, 0xFFFFFE38, 0xE200001C, 0xC8104B50, 0xDB040004, 0x00000001, 0xDB04000C, 0x00000001,
        0xDB040014, 0x0000FFFF, 0xDB04001C, 0x0000FFFF, 0x01004008, (unsigned int)g_particleQuadVertices, 0xDF000000, 0x00000000,
        0xE3001001, 0x00000000, 0xD7FF0002, 0x80008000, 0xD9F9FBFF, 0x00000000, 0xD9FFFFFF, 0x00210004,
        0xFCFF97FF, 0xFFFFFE38, 0xE200001C, 0xC8104E50, 0xDB040004, 0x00000001, 0xDB04000C, 0x00000001,
        0xDB040014, 0x0000FFFF, 0xDB04001C, 0x0000FFFF, 0xDF000000, 0x00000000, 0xE3001001, 0x00000000,
        0xD7000002, 0x80008000, 0xD9F9FBFF, 0x00000000, 0xD9FFFFFF, 0x00210004, 0xFCFF97FF, 0xFFFDFE38,
        0xE200001C, 0xC8104B50, 0xDB040004, 0x00000001, 0xDB04000C, 0x00000001, 0xDB040014, 0x0000FFFF,
        0xDB04001C, 0x0000FFFF, 0x01004008, (unsigned int)g_particleQuadVertices, 0xDF000000, 0x00000000, 0x454E5420, 0x4F4E2054,
    },
    "ENT ON T",
};
#endif
