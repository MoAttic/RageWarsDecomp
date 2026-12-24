#ifndef FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#define FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#include "Common/label.h"
#include "Common/route_cursor.h"
struct ModelPreview;
struct ModelPreview;
struct ModelPreview;
extern void Preview_SetPreviewFacing(struct ModelPreview *preview, CVector3 v);
struct ModelPreview;
extern void Preview_SelectPreviewModel(struct ModelPreview *preview, s32 id, s32 extra, s32 expected);
extern void Preview_SelectMatchingPreviewModel(struct ModelPreview *preview, s32 id, s32 extra, s32 expected);
extern void Preview_SetPreviewAngle(struct ModelPreview *preview, s32 angle);
extern void Preview_SetPreviewPosition(struct ModelPreview *preview, CVector3 v);
/**
 * The 0x188 byte actor definition a model preview copies in to describe the actor it shows.
 * @behavior Gives the preview its actor kind, flags, bounds and scale, which the preview's embedded actor is built from.
 */
typedef struct PreviewActorDefinition {
    /** Actor definition kind. @behavior Previews MUST clear it. */
    s32 kind; /* +0x000 */
    /** Gate word of the definition. @behavior Previews MUST clear it. */
    s32 gate; /* +0x004 */
    /** Float set to 10240 for previews. @behavior Previews MUST set it before the actor is initialised. */
    f32 presetFloat; /* +0x008 */
    /** Character the definition describes. @behavior Model matching MUST compare it. */
    s16 character; /* +0x00C */
    /** First selector byte. @behavior MUST be kept with the definition. */
    s8 first; /* +0x00E */
    u8 padF;                   /* +0x00F */
    /** Second selector byte. @behavior MUST be kept with the definition. */
    s8 second; /* +0x010 */
    u8 pad11;                  /* +0x011 */
    /** Third selector byte. @behavior MUST be kept with the definition. */
    s8 send; /* +0x012 */
    u8 pad13;                  /* +0x013 */
    /** Flag word of the definition. @behavior Previews MUST clear it. */
    s32 flags; /* +0x014 */
    /** Radius of a plain definition, starting health of a player definition. @behavior Previews MUST clear it. */
    s32 boundsA; /* +0x018 */
    /** Height of a plain definition. @behavior Previews MUST clear it. */
    s32 boundsB; /* +0x01C */
    char pad20[0xEC - 0x20];   /* +0x020 */
    /** Collision radius of a player definition. @behavior Radius queries MUST return it for player actors. */
    f32 playerRadius; /* +0x0EC */
    /** Extent used by player collision queries. @behavior MUST apply to player definitions only. */
    f32 collisionExtent; /* +0x0F0 */
    /** Standing height of a player definition. @behavior Height queries MUST return it for player actors. */
    f32 playerHeight; /* +0x0F4 */
    /** Height of an inactive player. @behavior Height queries MUST return it for inactive players. */
    f32 inactiveHeight; /* +0x0F8 */
    /** Body scale of a player definition. @behavior Player setup MUST copy it to the player scale. */
    CVector3 spawnScale; /* +0x0FC */
    char pad108[0x188 - 0x108]; /* +0x108 */
} PreviewActorDefinition;
/**
 * The 0x2E8 byte level actor a model preview embeds, laid out as LevelActor so the object functions can drive it.
 * @behavior Stands in for a level actor on the menu screens so a character model can animate and draw there without a level.
 */
typedef struct ModelPreviewActor {
    /** Actor kind. @behavior MUST be 1 once the actor is initialised. */
    u8 kind; /* +0x000 */
    /** Team of the actor. @behavior MUST select team colours where drawing uses them. */
    s8 team; /* +0x001 */
    /** Second spawn byte, as in LevelActor. @behavior MUST be kept with the actor. */
    s8 spawnSecond; /* +0x002 */
    /** Render pass of the actor. @behavior Drawing MUST honour it. */
    s8 actorStateByte; /* +0x003 */
    /** Index of the bound model. @behavior MUST be set before the model is loaded. */
    u16 modelIndex; /* +0x004 */
    /** World position. @behavior Drawing MUST reset it before posing and drawing. */
    CVector3 position; /* +0x008 */
    /** Ground record the actor starts on. @behavior Previews MUST pass 0. */
    s32 modelRecord; /* +0x014 */
    /** Actor definition. @behavior MUST point at the preview's definition copy. */
    void *definition; /* +0x018 */
    /** X of the second position vector, as raw bits. @behavior MUST be initialised with the actor. */
    s32 velocityXBits; /* +0x01C */
    /** Y of the second position vector, as raw bits. @behavior MUST be initialised with the actor. */
    s32 velocityYBits; /* +0x020 */
    /** Z of the second position vector, as raw bits. @behavior MUST be initialised with the actor. */
    s32 velocityZBits; /* +0x024 */
    /** X of the motion angles, as raw bits. @behavior MUST be reset with the actor motion. */
    s32 motionAngleXBits; /* +0x028 */
    /** Y of the motion angles, as raw bits. @behavior MUST be reset with the actor motion. */
    s32 motionAngleYBits; /* +0x02C */
    /** Z of the motion angles, as raw bits. @behavior MUST be reset with the actor motion. */
    s32 motionAngleZBits; /* +0x030 */
    /** Address of the attached object. @behavior MAY be 0 when nothing is attached. */
    s32 attachedObjectAddress; /* +0x034 */
    /** Motion state. @behavior The type update MUST own it. */
    s32 motionState; /* +0x038 */
    /** Motion index. @behavior The type update MUST own it. */
    s32 motionIndex; /* +0x03C */
    /** Height of the floor below the actor. @behavior MUST be updated by ground tests. */
    f32 floorHeight; /* +0x040 */
    /** X of the floor direction, as raw bits. @behavior MUST be kept with the floor height. */
    s32 floorDirectionXBits; /* +0x044 */
    /** Y of the floor direction. @behavior MUST be kept with the floor height. */
    f32 floorDirectionY; /* +0x048 */
    /** Z of the floor direction, as raw bits. @behavior MUST be kept with the floor height. */
    s32 floorDirectionZBits; /* +0x04C */
    /** Scale per axis. @behavior Previews MUST scale it to the viewport. */
    CVector3 scale; /* +0x050 */
    /** X of the rotation quaternion, as raw bits. @behavior MUST hold the ground rotation. */
    s32 rotationXBits; /* +0x05C */
    /** Y of the rotation quaternion, as raw bits. @behavior MUST hold the ground rotation. */
    s32 rotationYBits; /* +0x060 */
    /** Z of the rotation quaternion, as raw bits. @behavior MUST hold the ground rotation. */
    s32 rotationZBits; /* +0x064 */
    /** W of the rotation quaternion, as raw bits. @behavior MUST hold the ground rotation. */
    s32 rotationWBits; /* +0x068 */
    /** Yaw in radians. @behavior Drawing MUST set it from the preview angle. */
    f32 yaw; /* +0x06C */
    /** Eye height, as raw bits. @behavior MUST start at zero. */
    s32 eyeHeightBits; /* +0x070 */
    /** Pose transform of the actor. @behavior Pitch MUST be applied to it after the root displacement. */
    Matrix transform; /* +0x074 */
    /** Address of the animation matrix buffer. @behavior MUST be rotated before each draw. */
    s32 animationMatrixBufferAddress; /* +0x0B4 */
    /** Address of the other animation matrix buffer. @behavior MUST be rotated before each draw. */
    s32 previousAnimationMatrixBufferAddress; /* +0x0B8 */
    /** Address of the shadow. @behavior MAY be 0. */
    s32 shadowAddress; /* +0x0BC */
    char padC0[4];                             /* +0x0C0 */
    /** Model resource. @behavior MUST be set by the model loader. */
    s32 resource; /* +0x0C4 */
    /** Cache key of the model resource. @behavior MUST be used to request it. */
    s32 resourceKey; /* +0x0C8 */
    /** Cache key of the animation resource. @behavior MUST be used to request it. */
    s32 animationKey; /* +0x0CC */
    /** Flags of the resource request. @behavior MUST be passed with the request. */
    s32 resourceFlags; /* +0x0D0 */
    /** Alignment of the resource request. @behavior MUST be passed with the request. */
    s32 resourceAlignment; /* +0x0D4 */
    /** Cache handle of the resource. @behavior MUST be set by the model loader. */
    s32 resourceHandle; /* +0x0D8 */
    /** Load state of the resource. @behavior MUST be set by the model loader. */
    s32 resourceState; /* +0x0DC */
    /** Load window of the resource. @behavior MUST be set by the model loader. */
    s32 resourceWindow; /* +0x0E0 */
    /** Model id of the actor. @behavior 0xFFFF MUST mean no model is matched. */
    u16 type; /* +0x0E4 */
    /** Animation count of the model. @behavior Animation selection MUST stay below it. */
    s8 actorStateE6; /* +0x0E6 */
    /** State byte beside the animation count. @behavior MUST start at zero. */
    s8 actorStateE7; /* +0x0E7 */
    /** World space box. @behavior Visibility tests MUST use it. */
    Box bounds; /* +0x0E8 */
    /** Actor flags. @behavior Bit 0x40000 MUST mean the model is loaded. */
    s32 flags; /* +0x100 */
    /** Start of the playing animation track. @behavior MUST be reset when the actor is initialised. */
    f32 animationTime; /* +0x104 */
    /** Current animation frame. @behavior The animation track MUST own it. */
    s16 animation; /* +0x108 */
    /** Next animation frame. @behavior The animation track MUST own it. */
    s16 nextAnimation; /* +0x10A */
    /** Frame count of the current track. @behavior MUST bound the frame indices. */
    u16 animationFrames; /* +0x10C */
    /** Nonzero while an animation blends in. @behavior Drawing MUST then keep the pose unless updates are forced. */
    s8 animationPending; /* +0x10E */
    /** Flag of the current track. @behavior The animation track MUST own it. */
    s8 animationChanged; /* +0x10F */
    /** Length of the current track. @behavior The animation track MUST own it. */
    s32 animationLength; /* +0x110 */
    /** Resource of the current track. @behavior The animation track MUST own it. */
    void *animationResource; /* +0x114 */
    /** Time of the track blended from. @behavior MUST only be used during a blend. */
    s32 previousAnimationTime; /* +0x118 */
    /** Frame of the track blended from. @behavior MUST only be used during a blend. */
    s16 previousAnimation; /* +0x11C */
    /** Next frame of the track blended from. @behavior MUST only be used during a blend. */
    s16 previousNextAnimation; /* +0x11E */
    /** Frame count of the track blended from. @behavior MUST bound its frame indices. */
    u16 previousAnimationFrames; /* +0x120 */
    /** Blend flag of the track blended from. @behavior MUST only be used during a blend. */
    s8 previousAnimationPending; /* +0x122 */
    /** Flag of the track blended from. @behavior MUST only be used during a blend. */
    s8 previousAnimationChanged; /* +0x123 */
    /** Length of the track blended from. @behavior MUST only be used during a blend. */
    s32 previousAnimationLength; /* +0x124 */
    /** Resource of the track blended from. @behavior MUST only be used during a blend. */
    void *previousAnimationResource; /* +0x128 */
    /** Frames of the animation blend. @behavior MUST drive the blend duration. */
    s16 blendFrames; /* +0x12C */
    /** Current blend weight. @behavior MUST advance while blending. */
    f32 blend; /* +0x130 */
    /** Time spent in the blend. @behavior MUST advance while blending. */
    f32 blendTime; /* +0x134 */
    /** Start byte of the blend. @behavior MUST be set when a blend begins. */
    u8 blendStart; /* +0x138 */
    /** End byte of the blend. @behavior MUST be set when a blend begins. */
    u8 blendEnd; /* +0x139 */
    /** Opacity of the shadow. @behavior Shadow drawing MUST use it. */
    u8 shadowAlpha; /* +0x13A */
    /** Ribbons holding the actor. @behavior MUST start at zero. */
    u8 ribbonReferenceCount; /* +0x13B */
    char pad13C[4];                            /* +0x13C */
    /** First light buffer. @behavior Previews MUST load the menu lighting into it. */
    Box lightingZero; /* +0x140 */
    /** Second light buffer. @behavior Previews MUST load the menu lighting into it. */
    Box lightingOne; /* +0x158 */
    /** Start of the behavior block. @behavior Spawn setup MUST receive its address. */
    s32 behaviorFlags; /* +0x170 */
    /** Active state of the actor. @behavior MUST be set by spawn setup. */
    s32 active; /* +0x174 */
    char pad178[4];                            /* +0x178 */
    /** Team draw mask. @behavior The team draw callback MUST use it. */
    s32 mask; /* +0x17C */
    char pad180[0x1A0 - 0x180];                /* +0x180 */
    /** Nonzero when the actor collides. @behavior Initialisation MUST apply the lean only then. */
    s32 collisionEnabled; /* +0x1A0 */
    /** AI mode byte. @behavior MUST be owned by the type update. */
    u8 aiMode; /* +0x1A4 */
    /** Animation state byte. @behavior MUST be owned by the type update. */
    s8 animationState; /* +0x1A5 */
    char pad1A6[0x1B0 - 0x1A6];                /* +0x1A6 */
    /** Motion threshold. @behavior MUST be owned by the type update. */
    f32 motionThreshold; /* +0x1B0 */
    char pad1B4[4];                            /* +0x1B4 */
    /** Aim point. @behavior Target aiming MUST read it. */
    CVector3 aimPosition; /* +0x1B8 */
    /** Position used for menu drawing. @behavior MUST be reset together with position. */
    CVector3 referencePosition; /* +0x1C4 */
    char pad1D0[4];                            /* +0x1D0 */
    /** Hold timer. @behavior MUST be owned by the type update. */
    f32 holdTime; /* +0x1D4 */
    /** Address of the linked actor. @behavior Previews MUST leave it 0. */
    s32 controllerAddress; /* +0x1D8 */
    char pad1DC[0x1F0 - 0x1DC];                /* +0x1DC */
    /** Lock-on target. @behavior MAY be null. */
    char *lockOn; /* +0x1F0 */
    /** Model stood on before the last move. @behavior MUST be updated by movement. */
    u16 *previousModel; /* +0x1F4 */
    char pad1F8[0x204 - 0x1F8];                /* +0x1F8 */
    /** Route cursor. @behavior MUST only be initialised when a route is given. */
    struct RouteCursorState routeCursor; /* +0x204 */
    /** Heading the actor turns to. @behavior MUST be owned by steering. */
    f32 targetHeading; /* +0x20C */
    char pad210[0x238 - 0x210];                /* +0x210 */
    /** Kind of the active animation. @behavior Facing tests MUST read it. */
    s16 animationType; /* +0x238 */
    /** Lean of the actor. @behavior The model loader MUST receive its negation for colliding actors. */
    s8 lean; /* +0x23A */
    /** Update counter. @behavior MUST be owned by the type update. */
    u8 updateCount; /* +0x23B */
    /** Nonzero when an action may start. @behavior MUST be owned by the type update. */
    s32 actionReady; /* +0x23C */
    char pad240[8];                            /* +0x240 */
    /** Attachment world point. @behavior Effects MUST spawn from it. */
    CVector3 attachmentPosition; /* +0x248 */
    /** Emission direction of the attachment. @behavior Effects MUST follow it. */
    CVector3 attachmentDirection; /* +0x254 */
    /** Second attachment world point. @behavior Effects MAY spawn from it. */
    CVector3 secondaryAttachmentPosition; /* +0x260 */
    char pad26C[4];                            /* +0x26C */
    /** Effect mode of the actor. @behavior MUST be set by events. */
    u8 effectMode; /* +0x270 */
    char pad271[0x27C - 0x271];                /* +0x271 */
    /** Address of the actor update callback. @behavior Team actors MUST get the team masked draw. */
    s32 actorUpdateAddress; /* +0x27C */
    char pad280[4];                            /* +0x280 */
    /** Address of the contact callback. @behavior MAY be 0. */
    s32 contactCallbackAddress; /* +0x284 */
    /** Address of the projectile contact callback. @behavior MAY be 0. */
    s32 projectileContactCallbackAddress; /* +0x288 */
    /** Address of the controller update callback. @behavior MAY be 0. */
    s32 controllerUpdateAddress; /* +0x28C */
    char pad290[4];                            /* +0x290 */
    /** Pitch of the actor. @behavior MUST be owned by the type update. */
    f32 pitch; /* +0x294 */
    char pad298[0x2A4 - 0x298];                /* +0x298 */
    /** Pitch at rest. @behavior MUST be owned by the type update. */
    f32 restPitch; /* +0x2A4 */
    char pad2A8[4];                            /* +0x2A8 */
    /** Gear of the actor. @behavior MUST be owned by the type update. */
    s32 gear; /* +0x2AC */
    char pad2B0[0x2E0 - 0x2B0];                /* +0x2B0 */
    /** Render flags. @behavior Initialisation MUST set the default word. */
    s32 renderFlags; /* +0x2E0 */
    /** Draw resource key. @behavior MUST be advanced for each new actor. */
    s32 drawResourceKey; /* +0x2E4 */
} ModelPreviewActor;
/**
 * A model preview with its actor kind, actor definition copy, embedded actor, position, facing, angle and pitch.
 * @behavior Shows a spinning character or object model on a menu screen, which callers create, select a model for, move and draw.
 */
typedef struct ModelPreview {
    /** Actor definition kind shown. @behavior Model matching MUST compare it. */
    s32 actorKind; /* +0x000 */
    /** Copy of the actor definition. @behavior The actor MUST be built from this copy. */
    PreviewActorDefinition definition; /* +0x004 */
    char pad18C[4];                     /* +0x18C */
    /** Embedded actor that is drawn. @behavior MUST only be used when modelLoaded is set. */
    ModelPreviewActor actor; /* +0x190 */
    /** Nonzero once a definition was found. @behavior Drawing MUST do nothing when zero. */
    s32 modelLoaded; /* +0x478 */
    char pad47C[4];                     /* +0x47C */
    /** Model scale given at creation. @behavior Creation MUST scale it by the viewport. */
    CVector3 position; /* +0x480 */
    /** Location of the model in camera space. @behavior Every draw MUST transform it into the actor position. */
    CVector3 facing; /* +0x48C */
    union {
        /** Yaw in degrees. @behavior MUST be converted to radians for the actor. */
        f32 angleDegrees;
        /** The yaw as raw float bits. @behavior MUST alias angleDegrees. */
        s32 angleBits;
    }; /* +0x498 */
    /** Nonzero recomputes the pose every draw. @behavior Zero MUST recompute only while no animation is pending. */
    s32 updatePose; /* +0x49C */
    /** Pitch applied to the pose, in degrees. @behavior Zero MUST apply no pitch. */
    s32 pitchDegrees; /* +0x4A0 */
} ModelPreview;
extern void *Preview_InitModelPreview(struct ModelPreview *, s32, s32, s32, s32, CVector3, CVector3, f32, s32);
extern void Preview_DrawModelPreview(struct ModelPreview *self);
extern void Preview_SetPreviewTransformUpdate(struct ModelPreview *preview, s32 value);
#endif
