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
    GameplayCamera camera; /* bobSuppressed and position.y are read */
};


struct CROMSkyLayer;

/**
 * Sky layer definition loaded from the level.
 * @behavior Flag 1 MUST scale depth by host height and flag 2 MUST place the layer at the floor limit.
 */
struct CROMSkyLayer {
    s16 texture; /* +0: passed to Textload_LocateTextureResource */
    u8 red, green, blue; /* primitive tint */
    u8 envRed, envGreen, envBlue; /* environment tint */
    f32 spinRate; /* scroll and rotation speed */
    f32 textureScale; /* texture repeat scale */
    f32 phaseRate; /* wave phase speed */
    f32 baseSpeed; /* base depth of the layer */
    f32 fadeDepth; /* depth over which the layer fades */
    f32 hostScale; /* host height multiplier */
    f32 throttleRate; /* fade in and out rate per second */
    s32 reservedWord; /* not read by the sky code */
    u8 alpha; /* layer opacity */
    u8 flags; /* 1 follow host height, 2 follow floor limit */
};

struct Effect;

/**
 * Sky layer runtime record being initialized.
 * @behavior Initialization MUST clear the scroll, throttle and phase before the layer updates.
 */
struct Effect {
    SkyLayerRuntime layer; /* the runtime record */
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
