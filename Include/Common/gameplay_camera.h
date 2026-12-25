#ifndef COMMON_GAMEPLAY_CAMERA_H
#define COMMON_GAMEPLAY_CAMERA_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/camera_shake.h"
#include "Common/vector4f.h"
#include "Common/session_state.h"
#include "Pool/pool.h"
#include "Pools/pools.h"
struct GameplayCamera;

typedef struct SkyLayerRuntime SkyLayerRuntime;
struct SkyLayerRuntime;
/**
 * @behavior Packed vertex with 16 bit position, flag, texture coordinates and an RGBA color, laid out for the display list vertex command.
 */
typedef struct UnitVtx {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnitVtx;

/**
 * @behavior Runtime state of one sky layer, holding its list links, descriptor, texture scroll offsets, two vertex rows,
 * throttle, phase, depth, scale and opacity.
 * @invariant The record is 0x228 bytes; pad8 is a word no code reads.
 */
struct SkyLayerRuntime {
    /** Previous link of the scene lists. @behavior The list code MUST maintain it. */
    struct SkyLayerRuntime *previous; /* 0x00 */
    /** Next link of the scene lists. @behavior The list code MUST maintain it. */
    struct SkyLayerRuntime *next; /* 0x04 */
    char pad8[4];
    /** Layer definition. @behavior MUST stay resident while the layer is active. */
    struct CROMSkyLayer *descriptor; /* 0x0C */
    /** Effect bit of the layer. @behavior MUST match the scene effect mask. */
    u16 mask; /* 0x10 */
    /** Texture handle. @behavior MUST be located from the descriptor. */
    s32 texture[2]; /* 0x14 */
    /** Horizontal scroll. @behavior MUST wrap. */
    f32 offsetS; /* 0x1C */
    /** Vertical scroll. @behavior MUST wrap. */
    f32 offsetT; /* 0x20 */
    /** Vertex rows, one per frame buffer. @behavior Drawing MUST fill the current row. */
    Vtx vertices[2][15]; /* 0x28 */
    /** Fade level from 0 to 1. @behavior MUST follow the active effect mask. */
    f32 throttle; /* 0x208 */
    /** Animation phase. @behavior MUST advance with time. */
    f32 phase; /* 0x20C */
    /** Height the layer is drawn at. @behavior Sorting and drawing MUST use it. */
    f32 depth; /* 0x210 */
    /** Phase rate scale. @behavior MUST scale the phase advance. */
    f32 phaseScale; /* 0x214 */
    /** Texture scale. @behavior MUST scale the tile. */
    f32 textureScale; /* 0x218 */
    /** Depth trim. @behavior MUST be added to the base depth. */
    f32 trim; /* 0x21C */
    /** Opacity. @behavior MUST scale the fade. */
    f32 opacity; /* 0x220 */
};

typedef struct Scene Scene;
/**
 * @behavior Embedded camera effect pool of four sky layer entries with free and active intrusive lists and an effect mask.
 */
struct Scene {
    /** Layer records. @behavior Each MUST be in the free or the active list. */
    SkyLayerRuntime entries[4];
    /** Free layer records. @behavior Allocation MUST take the head. */
    IntrusiveList freeObjects; /* 0x8A0 */
    /** Live layer records. @behavior Updates and drawing MUST walk them. */
    IntrusiveList activeObjects; /* 0x8B4 */
    /** Effects that own a record. @behavior MUST match the active records. */
    u16 effectMask; /* 0x8C8 */
};

typedef struct GameplayCamera GameplayCamera;

/**
 * @behavior Header of a per player camera group, holding the camera allocation, camera array, active and view lists, last mode and layout timer.
 */
typedef struct RaceHeader {
    /** Camera allocation handle. @behavior Drawing MUST mark it in use. */
    s32 allocation; /* +0x00: camera allocation handle, marked in use while drawing. */
    /** Start of the camera array. @behavior MUST stay valid while allocated. */
    struct GameplayCamera *cameras; /* +0x04: allocation base used by Pools_InitGroupPools. */
    /** Number of cameras. @behavior MUST be at most 4. */
    s32 count; /* 0x08 */
    /** Cameras not yet drawn. @behavior Recycling MUST take the head. */
    IntrusiveList active; /* 0x0C */
    /** Cameras drawn each frame. @behavior Layout MUST size them. */
    IntrusiveList views;
    /** View count of the last layout. @behavior A change MUST restart the layout timer. */
    u32 lastMode;
    /** Frames left of the layout change. @behavior MUST count down. */
    s32 layoutTimer;
} RaceHeader;

typedef struct CameraRuntimeMode CameraRuntimeMode;
/**
 * @behavior Holds the current camera mode word that the camera update and callback dispatch read.
 */
struct CameraRuntimeMode {
    /** Running camera mode. @behavior Drawing MUST test it. */
    s32 mode; /* 0x0 */
};


typedef struct Lights Lights;
/**
 * @behavior Pair of directional lights, each with a color, a copy of that color and a direction vector in signed bytes.
 * @invariant Each light starts on an 8 byte boundary, as in the RSP light record; the record is 0x20 bytes.
 */
struct Lights {
    /** Red of light 0. @behavior The update MUST write it. */
    s8 light0R; /* 0x0 */
    /** Green of light 0. @behavior The update MUST write it. */
    s8 light0G; /* 0x1 */
    /** Blue of light 0. @behavior The update MUST write it. */
    s8 light0B; /* 0x2 */
    /** Zero byte after the color of light 0. @behavior The update MUST write it. */
    s8 light0PadA; /* 0x3 */
    /** Red copy of light 0. @behavior The update MUST write it. */
    s8 light0CopyR; /* 0x4 */
    /** Green copy of light 0. @behavior The update MUST write it. */
    s8 light0CopyG; /* 0x5 */
    /** Blue copy of light 0. @behavior The update MUST write it. */
    s8 light0CopyB; /* 0x6 */
    /** Zero byte after the color copy of light 0. @behavior The update MUST write it. */
    s8 light0PadB; /* 0x7 */
    /** Direction x of light 0. @behavior The update MUST write it. */
    s8 light0DirX; /* 0x8 */
    /** Direction y of light 0. @behavior The update MUST write it. */
    s8 light0DirY; /* 0x9 */
    /** Direction z of light 0. @behavior The update MUST write it. */
    s8 light0DirZ; /* 0xA */
    s8 light1R __attribute__((aligned(8))); /* 0x10 */
    /** Green of light 1. @behavior The update MUST write it. */
    u8 light1G; /* 0x11 */
    /** Blue of light 1. @behavior The update MUST write it. */
    s8 light1B; /* 0x12 */
    /** Zero byte after the color of light 1. @behavior The update MUST write it. */
    s8 light1PadA; /* 0x13 */
    /** Red copy of light 1. @behavior The update MUST write it. */
    s8 light1CopyR; /* 0x14 */
    /** Green copy of light 1. @behavior The update MUST write it. */
    u8 light1CopyG; /* 0x15 */
    /** Blue copy of light 1. @behavior The update MUST write it. */
    s8 light1CopyB; /* 0x16 */
    /** Zero byte after the color copy of light 1. @behavior The update MUST write it. */
    s8 light1PadB; /* 0x17 */
    /** Direction x of light 1. @behavior The update MUST write it. */
    s8 light1DirX; /* 0x18 */
    /** Direction y of light 1. @behavior The update MUST write it. */
    s8 light1DirY; /* 0x19 */
    /** Direction z of light 1. @behavior The update MUST write it. */
    s8 light1DirZ; /* 0x1A */
} __attribute__((aligned(8)));


/**
 * @behavior Complete camera record for one split screen view, holding projection and view matrices, clip planes, bob,
 * shake, environment blend, fade, messages, floor sampling, lights and effect pool state.
 * @invariant The record is 0xED8 bytes. pad11C, pad2D0 and pad508 hold bytes no code reads.
 */
struct GameplayCamera {
    /** Previous camera of the list. @behavior The list code MUST maintain it. */
    struct GameplayCamera *previous; /* 0x00 */
    /** Next camera of the list. @behavior The list code MUST maintain it. */
    struct GameplayCamera *next; /* 0x04 */
    /** Which split screen view this is. @behavior MUST index the camera arrays. */
    s32 index; /* 0x08 */
    /** Horizontal viewport scale. @behavior Viewport setup MUST apply it. */
    f32 pixelXScale; /* 0x0C */
    /** Vertical viewport scale. @behavior Viewport setup MUST apply it. */
    f32 pixelYScale; /* 0x10 */
    /** Camera mode. @behavior MUST index the mode callbacks. */
    s16 mode; /* 0x14 */
    /** Seconds the camera has run. @behavior MUST advance every update. */
    f32 elapsed; /* 0x18 */
    /** Camera state. @behavior Mode callbacks MAY change it. */
    s16 state; /* 0x1C */
    /** Counter of the camera state. @behavior Mode callbacks MAY change it. */
    s32 stateCounter; /* 0x20 */
    /** Nonzero while head bob is off. @behavior Bob code MUST honour it. */
    s32 bobSuppressed; /* 0x24 */
    /** First lens flare input. @behavior Flare setup MUST reset it. */
    f32 lensFlareInputOne; /* 0x28 */
    /** Second lens flare input. @behavior Flare setup MUST reset it. */
    f32 lensFlareInputTwo; /* 0x2C */
    /** Third lens flare input. @behavior Flare setup MUST reset it. */
    f32 lensFlareInputThree; /* 0x30 */
    /** Fourth lens flare input. @behavior Flare setup MUST reset it. */
    f32 lensFlareInputFour; /* 0x34 */
    /** Floor sample x. @behavior MUST follow the camera. */
    f32 floorSampleX; /* 0x38 */
    /** Floor sample y. @behavior MUST follow the camera. */
    f32 floorSampleY; /* 0x3C */
    /** Floor sample z. @behavior MUST follow the camera. */
    f32 floorSampleZ; /* 0x40 */
    /** Height added to the floor sample. @behavior Surface tests MUST add it. */
    f32 floorHeightOffset; /* 0x44 */
    /** Extra floor sample words. @behavior Floor code MAY rewrite them. */
    Shared_Quad floorSampleData; /* 0x48 */
    /** Floor polygon under the camera. @behavior Its first halfword MUST name the environment. */
    struct Node75 *floorPoly; /* 0x58 */
    /** Zoom blend weight. @behavior Zoom MUST blend the field of view by it. */
    f32 zoomBlend; /* 0x5C */
    /** Zoomed field of view. @behavior MUST be used while zooming. */
    f32 zoomFov; /* 0x60 */
    /** Surface type under the camera. @behavior Sound and shake code MAY test it. */
    s32 floorSurface; /* 0x64 */
    /** Perspective normalize value. @behavior Drawing MUST load it with the projection. */
    u16 perspNorm; /* 0x68 */
    /** Vertical field of view in degrees. @behavior MUST build the projection. */
    f32 fovY; /* 0x6C */
    /** Projection width over height. @behavior MUST build the projection. */
    f32 aspect; /* 0x70 */
    /** Half width at the far plane. @behavior Frustum code MUST use it. */
    f32 farHalfWidth; /* 0x74 */
    /** Half height at the far plane. @behavior Frustum code MUST use it. */
    f32 farHalfHeight; /* 0x78 */
    /** Nonzero when the view must be rebuilt. @behavior Updates MUST set it. */
    s32 dirty; /* 0x7C */
    /** Horizontal slope divisor. @behavior Head bob MUST set it. */
    f32 stretchX; /* 0x80 */
    /** Vertical slope divisor. @behavior Head bob and kick MUST set it. */
    f32 stretchY; /* 0x84 */
    /** Horizontal bob size. @behavior MUST ease toward its target. */
    f32 bobAmplitudeX; /* 0x88 */
    /** Vertical bob size. @behavior MUST ease toward its target. */
    f32 bobAmplitudeY; /* 0x8C */
    /** Horizontal bob phase. @behavior MUST advance with time. */
    f32 bobPhaseX; /* 0x90 */
    /** Vertical bob phase. @behavior MUST advance with time. */
    f32 bobPhaseY; /* 0x94 */
    /** Horizontal bob speed. @behavior MUST follow the player speed. */
    f32 bobRateX; /* 0x98 */
    /** Vertical bob speed. @behavior MUST follow the player speed. */
    f32 bobRateY; /* 0x9C */
    /** Position, radius and three shake axes. @behavior The update MUST advance them. */
    CShake shake; /* 0xA0 */
    /** Horizontal shake offset. @behavior The view MUST apply it. */
    f32 shakeHorizontal; /* 0xF4 */
    /** Vertical shake offset. @behavior The view MUST apply it. */
    f32 shakeVertical; /* 0xF8 */
    /** Fade mode word. @behavior Fade code MUST reset it. */
    s32 fadeParameterMode; /* 0xFC */
    /** Fade state word. @behavior Fade code MUST reset it. */
    s32 fadeParameterState; /* 0x100 */
    /** First fade word. @behavior Fade code MUST reset it. */
    s32 fadeParameterOne; /* 0x104 */
    /** Second fade word. @behavior Fade code MUST reset it. */
    s32 fadeParameterTwo; /* 0x108 */
    /** Third fade word. @behavior Fade code MUST reset it. */
    s32 fadeParameterThree; /* 0x10C */
    /** Horizontal pixel scale of the fade. @behavior Viewport setup MUST apply it. */
    f32 fadeScalarOne; /* 0x110 */
    /** Vertical pixel scale of the fade. @behavior Viewport setup MUST apply it. */
    f32 fadeScalarTwo; /* 0x114 */
    /** Fourth fade word. @behavior Fade code MUST reset it. */
    s32 fadeParameterFour; /* 0x118 */
    char pad11C[4];
    /** Nonzero to draw grey. @behavior Ribbons and effects MUST honour it. */
    s32 monochrome; /* 0x120 */
    /** Kick recoil step, 50 at rest. @behavior MUST recover toward 50. */
    u16 kickStep; /* 0x124 */
    /** Argument of the viewport effect. @behavior The effect hook MUST receive it. */
    u16 effectArgument; /* 0x126 */
    /** Camera position. @behavior Drawing and sorting MUST use it. */
    CVector3 position; /* 0x128 */
    /** Shaken view pitch. @behavior The view update MUST set it. */
    f32 cachedPitch; /* 0x134 */
    /** Shaken view yaw. @behavior Billboards MUST use it. */
    f32 cachedYaw; /* 0x138 */
    /** Shaken view roll. @behavior The view update MUST set it. */
    f32 cachedRoll; /* 0x13C */
    /** View orientation. @behavior MUST follow the mode callback. */
    CQuatern orientation; /* 0x140 */
    /** Combined view orientation. @behavior Billboards MUST use it. */
    CQuatern billboardQuaternion; /* 0x150 */
    /** View to world rotation. @behavior The update MUST rebuild it. */
    f32 viewOrient[16]; /* 0x160 */
    /** World to view rotation. @behavior MUST invert viewOrient. */
    f32 inverseViewOrient[16]; /* 0x1A0 */
    /** Float projection. @behavior The fixed projection MUST be packed from it. */
    f32 viewProjection[16]; /* 0x1E0 */
    /** World to view transform. @behavior Its z MUST give point depth. */
    f32 worldToView[16]; /* 0x220 */
    /** Eye and far plane corners. @behavior Sky effects MUST clip to them. */
    CVector3 corners[5]; /* 0x260 */
    /** Viewport width in pixels. @behavior Layout MUST set it. */
    f32 viewWidth; /* 0x29C */
    /** Viewport height in pixels. @behavior Layout MUST set it. */
    f32 viewHeight; /* 0x2A0 */
    /** Viewport left edge. @behavior Layout MUST set it. */
    f32 viewLeft; /* 0x2A4 */
    /** Viewport top edge. @behavior Layout MUST set it. */
    f32 viewTop; /* 0x2A8 */
    /** Viewports per frame buffer. @behavior Drawing MUST use the current one. */
    Vp viewports[2]; /* 0x2B0 */
    char pad2D0[0x20];
    /** View clip planes. @behavior Visibility tests MUST use them. */
    CQuatern clipPlanes[6]; /* 0x2F0 */
    /** Minimum and maximum of the clip box. @behavior The layout update MUST set them. */
    CVector3 clipBounds[2]; /* 0x350 */
    /** Minimum and maximum of the view volume. @behavior The layout update MUST set them. */
    CVector3 volumeBounds[2]; /* 0x368 */
    /** Projection per frame buffer. @behavior Drawing MUST load the current one. */
    Mtx projection[2]; /* 0x380 */
    /** Reflection lights per frame buffer. @behavior The update MUST write the current pair. */
    Lights lights[2]; /* 0x400 */
    /** Perspective normalize of the HUD projection. @behavior MUST pair with hudProjection. */
    u16 hudPerspNorm; /* 0x440 */
    /** HUD projection per frame buffer. @behavior HUD drawing MUST load the current one. */
    Mtx hudProjection[3]; /* 0x448 */
    char pad508[0x10];
    /** Environment the colors blend toward. @behavior -1 MUST force the next blend to finish. */
    s32 lastEnvironmentKey; /* 0x518 */
    /** Progress of the environment blend. @behavior MUST rise to 1. */
    f32 environmentBlend; /* 0x51C */
    /** Clear and fog color with alpha. @behavior Viewport setup MUST clear with it. */
    u8 clearColor[4]; /* 0x520 */
    /** Color the blend started from. @behavior A new environment MUST save clearColor here. */
    u8 previousClearColor[4]; /* 0x524 */
    /** Far clip distance. @behavior The projection MUST use it. */
    f32 farPlane; /* 0x528 */
    /** Far plane the blend started from. @behavior A new environment MUST save farPlane here. */
    f32 previousFarPlane; /* 0x52C */
    /** Blended frustum angle in degrees. @behavior Frustum code MUST use it. */
    f32 verticalFieldOfView; /* 0x530 */
    /** Angle the blend started from. @behavior A new environment MUST save the angle here. */
    f32 previousVerticalFieldOfView; /* 0x534 */
    /** Frames a fade has run. @behavior A new fade MUST clear it. */
    s32 fadeCounter; /* 0x538 */
    /** Fog start position. @behavior Viewport setup MUST pass it to the fog. */
    u32 fogNear; /* 0x53C */
    /** Fog start the blend started from. @behavior A new environment MUST save fogNear here. */
    u32 previousFogNear; /* 0x540 */
    /** Nonzero while a fade runs. @behavior Fade drawing MUST test it. */
    s32 fadeEnabled; /* 0x544 */
    /** Damage effect kind. @behavior The damage overlay MUST follow it. */
    s8 damageEffectMode; /* 0x548 */
    /** Frames before the damage effect. @behavior MUST count down. */
    s8 damageEffectDelay; /* 0x549 */
    /** Fade kind. @behavior Fade drawing MUST follow it. */
    s8 fadeMode; /* 0x54A */
    /** Fade red. @behavior Starting a fade MUST set it. */
    s8 fadeRed; /* 0x54B */
    /** Fade green. @behavior Starting a fade MUST set it. */
    s8 fadeGreen; /* 0x54C */
    /** Fade blue. @behavior Starting a fade MUST set it. */
    s8 fadeBlue; /* 0x54D */
    /** Fade start value. @behavior Starting a fade MUST set it. */
    s8 fadeStart; /* 0x54E */
    /** Fade end value. @behavior Starting a fade MUST set it. */
    s8 fadeEnd; /* 0x54F */
    /** Fade step. @behavior Starting a fade MUST set it. */
    s8 fadeStep; /* 0x550 */
    /** Fade progress. @behavior Starting a fade MUST set it. */
    s8 fadeState; /* 0x551 */
    /** Messages of this view. @behavior Drawing MUST advance them. */
    MessageList messageList; /* 0x554 */
    /** Sky effect pool of the view. @behavior The camera update MUST advance it. */
    Scene sceneEffects; /* 0x570 */
    /** Objects listed for the view. @behavior Setup MUST empty it. */
    IntrusiveList objects; /* 0xE40 */
    /** Billboard rotation facing the screen. @behavior The update MUST rebuild it. */
    f32 faceScreen[16]; /* 0xE54 */
    /** Billboard rotation about Y only. @behavior The update MUST rebuild it. */
    f32 faceScreenUpright[16]; /* 0xE94 */
} __attribute__((aligned(8)));


typedef struct CameraRenderState CameraRenderState;
/**
 * @behavior Render view that embeds a gameplay camera after the render mode words and ends with the camera runtime mode.
 */
struct CameraRenderState {
    /** Render mode. @behavior 2 MUST select the narrow aspect. */
    s32 renderMode; /* 0x0 */
    char pad4[4];
    /** Nonzero to build the HUD projection. @behavior The update MUST honour it. */
    s32 alternateViewEnabled; /* 0x8 */
    /** Camera of the fallback render view. @behavior MUST stay at 0x10. */
    GameplayCamera view; /* +0x10: g_fallbackScreenMessageEmitter, the render view embedded in g_playerWeaponClassMode */
    char padView[0x122F - 0x10 - sizeof(GameplayCamera)];
    /** Nonzero when the sequence view is ready. @behavior Aspect choice MUST test it. */
    u8 sequenceViewReady; /* 0x122F */
    char pad1230[0x590];
    /** Camera runtime mode. @behavior Drawing MUST test it. */
    CameraRuntimeMode state; /* 0x17C0 */
};
/* The camera render view the player weapon class code embeds its gameplay camera in. */



typedef struct Shared_CameraModeCallback Shared_CameraModeCallback;
/**
 * @behavior Table entry holding the function pointer that the camera calls for a given camera mode.
 */
struct Shared_CameraModeCallback {
    s32 (*fn)(s8 *); /* 0x0 */
    s32 pad4;
};


/**
 * @behavior Allocation handle with first index and count describing the message storage that follows an owner's primary camera.
 */
typedef struct MessageBuffer {
    /** Message storage handle. @behavior MUST be released with the owner. */
    s32 *allocation;
    /** First message index. @behavior MUST be zero after release. */
    s32 first;
    /** Number of messages. @behavior MUST be zero after release. */
    s32 count;
} MessageBuffer;
typedef struct ScreenMessageOwner ScreenMessageOwner;
/**
 * @behavior Per player screen message owner combining a camera group header, the primary camera, message storage and eight shake effects with free and active lists.
 */
struct ScreenMessageOwner {
    /** Camera group header. @behavior MUST describe the views of this owner. */
    RaceHeader header;
    /** Embedded camera of the owner. @behavior MUST stay valid with the owner. */
    GameplayCamera self; /* +0x40..+0xF17 */
    /** Message storage. @behavior MUST be released on reset. */
    MessageBuffer storage; /* 0xF18 */
    /** Messages on screen. @behavior The oldest MUST be recycled first. */
    IntrusiveList activeMessages; /* +0xF24: recycled owner entries */
    /** Shake records. @behavior Each MUST be in the free or active list. */
    CShake effects[8]; /* +0xF38..+0x11D7: Pools_ResetActorPools, consumed by viewport updates. */
    /** Free shakes. @behavior Posting a shake MUST take one. */
    IntrusiveList freeEffects; /* 0x11D8 */
    /** Running shakes. @behavior Updates MUST advance them. */
    IntrusiveList activeEffects; /* 0x11EC */
    /** 1 when there are no cameras. @behavior A reset MUST set it. */
    s32 state; /* 0x1200 */
};
/* Address of the message list inside the GameplayCamera that the given owner pointer designates. */
#define MESSAGE_LIST_OF(owner) ((char *)&((GameplayCamera *)(owner))->messageList)

#endif
