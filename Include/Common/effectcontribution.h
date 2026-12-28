#ifndef COMMON_EFFECTCONTRIBUTION_H
#define COMMON_EFFECTCONTRIBUTION_H
#include "types.h"
#include "Common/small_records.h"
struct RibbonWorld;
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/aiprofile.h"
#include "Common/hud_effects.h"












struct Shade;
typedef struct Shade Shade;








extern void Fx_RibbonNoop(void);

struct Animator;
extern void Fx_ResetEffectContribution(struct Animator *contribution, s32 effectId);


extern float g_ribbonDistancePhaseScale;


struct RibbonActor;






extern float g_particleRibbonActorScale;

struct Morph;


struct Shade;
/**
 * @behavior Packs one color as alpha, blue, green and red bytes.
 */
struct Shade {
    u8 a; /* alpha */
    u8 b; /* blue */
    u8 g; /* green */
    u8 r; /* red */
};

struct Blend;
/**
 * @behavior Describes one swoosh color blend from a start shade to an end shade, with two extra halfword parameters.
 */
struct Blend {
    Shade from; /* color at blend weight 1 */
    Shade to; /* color at blend weight 0 */
    u16 first; /* vertex position index into the first key */
    u16 second; /* vertex position index into the second key */
};





struct CROMSwoosh_t;
/**
 * @behavior Defines a swoosh trail with its lifetimes, attached bone matrix, texture, primitive and environment colors, playback mode and a table of color blends.
 */
struct CROMSwoosh_t {
    f32 initialLifetime; /* 0x00: seconds a new ribbon lives */
    f32 minimumLifetime; /* 0x04: seconds a released ribbon keeps, over which it fades out */
    f32 segmentLifetime; /* 0x08: seconds each segment lives */
    s32 matrixIndex; /* 0x0C: attached actor bone matrix */
    s16 textureId; /* 0x10: texture resource, -1 for none */
    u8 closed; /* 0x12: non-zero joins the last vertex of a strip back to the first */
    u8 pad13[3]; /* 0x13: not read by the ribbon code */
    u8 prim[3]; /* 0x16: primitive color */
    u8 env[3]; /* 0x19: environment color */
    u8 kind; /* 0x1C: ribbon kind, tested against 0 when a segment is appended */
    u8 textureScale; /* 0x1D: texture scale */
    u8 mode; /* 0x1E: animation playback */
    u8 firstBlend; /* 0x1F: blend resource of the first key */
    u8 secondBlend; /* 0x20: blend resource of the second key */
    u8 scaleS; /* 0x21: horizontal texture coordinate scale */
    u8 scaleT; /* 0x22: vertical texture coordinate scale */
    u8 count; /* 0x23: number of blends */
    struct Blend blends[1]; /* 0x24: one blend for each vertex of a segment */
};
struct RibbonActor;
struct CROMSwoosh_t;





struct Blend;
typedef struct Blend Blend;



























struct Blend;
struct Key;
struct Morph;

extern float g_particleQuadMatrixAxisScale;

extern float g_particleRibbonSpecialActorScale;

extern float g_particleQuadMatrixScale;



extern void Fx_DetachEffectOwner(struct RibbonWorld *owner, void *object);







/* Shared four-vertex particle quad initialized by Match_InitParticleQuad. */
extern Vtx g_particleQuadVertices[4];




extern float g_effectUpAxisY;
extern float g_effectHalfAngleScale;






extern CQuatern *Fx_BuildUpAxisQuaternion(CQuatern *out, u32 bx, u32 by, u32 bz);


extern f32 g_detachedRibbonActorScale;
extern f32 g_detachedRibbonSpecialActorScale;
extern f32 g_detachedRibbonEntityScale;
extern f32 g_detachedRibbonSpecialEntityScale;
#endif
