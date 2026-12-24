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



struct Scene;

struct Host;

/**
 * Camera that hosts a sky rotor.
 * @behavior A boost MUST apply only while bob is not suppressed; height scaling uses the camera position.
 */
struct Host {
    /** The camera record. @behavior Its bobSuppressed and position.y MUST be read. */
    GameplayCamera camera;
};


struct CROMSkyLayer;

/**
 * Sky layer definition loaded from the level.
 * @behavior Flag 1 MUST scale depth by host height and flag 2 MUST place the layer at the floor limit.
 */
struct CROMSkyLayer {
    /** Texture id. @behavior MUST be passed to Textload_LocateTextureResource. */
    s16 texture;
    /** Primitive red. @behavior The layer MUST be tinted with it. */
    u8 red;
    /** Primitive green. @behavior The layer MUST be tinted with it. */
    u8 green;
    /** Primitive blue. @behavior The layer MUST be tinted with it. */
    u8 blue;
    /** Environment red. @behavior It MUST set the environment color. */
    u8 envRed;
    /** Environment green. @behavior It MUST set the environment color. */
    u8 envGreen;
    /** Environment blue. @behavior It MUST set the environment color. */
    u8 envBlue;
    /** Scroll and rotation speed. @behavior Updates MUST scroll by it. */
    f32 spinRate;
    /** Texture repeat scale. @behavior Drawing MUST scale the texture by it. */
    f32 textureScale;
    /** Wave phase speed. @behavior Updates MUST advance the phase by it. */
    f32 phaseRate;
    /** Base depth of the layer. @behavior The layer depth MUST start from it. */
    f32 baseSpeed;
    /** Depth over which the layer fades. @behavior Nearer views MUST fade the layer. */
    f32 fadeDepth;
    /** Host height multiplier. @behavior MUST apply with flag 1. */
    f32 hostScale;
    /** Fade in and out rate per second. @behavior The throttle MUST move at it. */
    f32 throttleRate;
    char pad24[0x4];
    /** Layer opacity. @behavior Drawing MUST start from it. */
    u8 alpha;
    /** Bit 1 follows the host height, bit 2 the floor limit. @behavior Updates MUST test both. */
    u8 flags;
};

struct Effect;

/**
 * Sky layer runtime record being initialized.
 * @behavior Initialization MUST clear the scroll, throttle and phase before the layer updates.
 */
struct Effect {
    /** The runtime record. @behavior Initialization MUST clear its scroll, throttle and phase. */
    SkyLayerRuntime layer;
};

struct Host;
typedef struct Host Host;




extern float g_skyRotorSpinScale;



struct SkyLayerRuntime;

struct Scene;

extern float g_skyRotorMaximumThrottle;

struct Effect;
typedef struct Effect Effect;

struct Rotor;

extern float g_skyRotorAngleAScale;

struct CROMSkyLayer;
struct Rotor;

struct SkyLayerRuntime;
struct Scene;

struct Scene;




extern void Sky_SwapEntryCallback();
extern void Sky_CompareRotorSpeedsDescendingCallback();
extern void Sky_CompareRotorSpeedsAscendingCallback();


extern void Gsky_ClearScreenMessage(void *owner);
#endif
