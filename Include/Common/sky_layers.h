#ifndef COMMON_SKY_LAYERS_H
#define COMMON_SKY_LAYERS_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/resident_event_handler.h"
#include "Textload/textload_readtextureanimationinfo.h"
#include "Textload/textload_readtextureanimationinfo.h"

struct CROMSkyLayer;
typedef struct CROMSkyLayer CROMSkyLayer;

extern float g_skyRotorAngleWrap;

struct ClipView;
typedef struct ClipView ClipView;


struct Scene;

struct Host;
/**
 * @behavior Partial view of a sky host actor exposing its stalled flag at offset 0x24 and its speed.
 */
struct Host {
    char pad0[0x24];
    s32 stalled;
    char pad28[0x104];
    f32 speed;
};


struct CROMSkyLayer;
/**
 * @behavior Sky layer definition with texture id, tint and environment colors, spin, scale, phase and throttle rates, alpha and flags.
 */
struct CROMSkyLayer {
    s16 texture; /* +0: Sky_UpdateSceneEffects passes it to Textload_LocateTextureResource */
    u8 red, green, blue;
    u8 envRed, envGreen, envBlue;
    f32 spinRate;
    f32 textureScale;
    f32 phaseRate;
    f32 baseSpeed;
    f32 fadeDepth;
    f32 hostScale;
    f32 throttleRate;
    char pad24[4];
    u8 alpha;
    u8 flags;
};

struct SkyEffectSortValueView;
typedef struct SkyEffectSortValueView SkyEffectSortValueView;

struct Effect;
/**
 * @behavior Sky effect instance with its definition pointer, mask, resource, two angles, timer, velocity, scale and offsets.
 */
struct Effect {
    char pad00[0xC];
    s16 *definition;
    s16 mask;
    char pad12[2];
    s32 resource; /* 0x14: initialized from the effect definition */
    char pad18[4];
    s32 angle0;
    s32 angle1;
    char pad24[0x1E4];
    s32 timer;
    s32 velocity;
    char pad210[4];
    f32 scale;
    f32 offset0;
    f32 offset1;
    f32 offset2;
};

struct Host;
typedef struct Host Host;




extern float g_skyRotorSpinScale;


struct ClipView;
/**
 * @behavior Camera clip view with index, hidden flag, depth, view projection matrix, five fan vectors and a clip plane.
 */
struct ClipView {
    char gap0[0x8];
    s32 index;
    char gapC[0x120 - 0xC];
    s32 hidden;
    char gap124[8];
    f32 depth;
    char gap130[0x1E0 - 0x130];
    f32 viewProjection[16];
    char gap220[0x260 - 0x220];
    CVector3 fan[5];
    char gap29C[0x74];
    f32 clipPlane[4];
};

struct SkyLayerRuntimeView;

struct Scene;

extern float g_skyRotorMaximumThrottle;

struct Effect;
typedef struct Effect Effect;

struct Rotor;
typedef struct Rotor Rotor;

extern float g_skyRotorAngleAScale;

struct CROMSkyLayer;
struct Rotor;

struct SkyEffectSortValueView;

struct SkyLayerRuntimeView;
struct Scene;

struct Scene;




extern void Sky_SwapEntryCallback();
extern void Sky_CompareRotorSpeedsDescendingCallback();
extern void Sky_CompareRotorSpeedsAscendingCallback();


extern void Gsky_ClearScreenMessage(void *owner);
#endif
