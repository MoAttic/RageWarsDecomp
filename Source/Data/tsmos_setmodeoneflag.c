#if defined(VERSION_US_REV1)













#include "Common/effectcontribution.h"















#if defined(VERSION_US_REV1)
struct PickupLifeDefinition {
    unsigned int labelSlot;
    unsigned short id;
    unsigned short sharedFlag;
    unsigned short reserved8[2];
    unsigned short lifePoints;
    unsigned short reserved14;
    unsigned int applyEntry;
};
#endif

Gfx g_FxDrawboundedparticlequadsBlock[12] = {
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
};

Gfx g_FxDrawboundedparticlequads[11] = {
    gsSPSetOtherMode(G_SETOTHERMODE_H, 14, 2, 0x00000000),
    gsSPTextureL(0x8000, 0x8000, 0, 0xFF, 0, 1),
    gsSPGeometryMode(0x060400, 0x00000000),
    gsSPGeometryMode(0x000000, 0x00210004),
    gsDPSetCombineLERP(0, 0, 0, 0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
    gsSPSetOtherMode(G_SETOTHERMODE_L, 3, 29, 0xC8104E50),
    gsMoveWd(4, 0x0004, 0x00000001),
    gsMoveWd(4, 0x000C, 0x00000001),
    gsMoveWd(4, 0x0014, 0x0000FFFF),
    gsMoveWd(4, 0x001C, 0x0000FFFF),
    gsSPEndDisplayList(),
};

Gfx g_fxDrawredparticlequadDataConstant[12] = {
    gsSPSetOtherMode(G_SETOTHERMODE_H, 14, 2, 0x00000000),
    gsSPTexture(0x8000, 0x8000, 0, 0, 1),
    gsSPGeometryMode(0x060400, 0x00000000),
    gsSPGeometryMode(0x000000, 0x00210004),
    gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
    gsSPSetOtherMode(G_SETOTHERMODE_L, 3, 29, 0xC8104B50),
    gsMoveWd(4, 0x0004, 0x00000001),
    gsMoveWd(4, 0x000C, 0x00000001),
    gsMoveWd(4, 0x0014, 0x0000FFFF),
    gsMoveWd(4, 0x001C, 0x0000FFFF),
    gsSPVertex(g_particleQuadVertices, 4, 0),
    gsSPEndDisplayList(),
};

s32 g_TsmosSetmodeoneflag[1] = {
    1,
};

char g_evementSexysteveText[20] = "EVEMENT sexysteve";

#endif


/* The six key selections follow the resource header in every build. */
#include "Data/Ui/ribbon_blend_resource_data.h"
int g_ribbonBlendResourceTable[6] = {
    (int)&g_ribbonBlendKeys[0],
    (int)&g_ribbonBlendKeys[2],
    (int)&g_ribbonBlendKeys[4],
    (int)&g_ribbonBlendKeys[10],
    (int)&g_ribbonBlendKeys[16],
    (int)&g_ribbonBlendKeys[18],
};

/* The scalar g_particleQuadDisplayListState occupies the first word.
 * The particle setup display list follows on an eight byte boundary. */
struct ImpactMarkFrameSlot {
    s32 attempted;
} __attribute__((aligned(8)));

struct ImpactMarkFrameSlot g_impactMarkFrameSlot = { 0 };
