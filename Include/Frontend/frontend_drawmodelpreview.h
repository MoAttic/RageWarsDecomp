#ifndef FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#define FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#include "Common/label.h"
struct ModelPreview;
struct PreviewAngleView;
struct PreviewFacingView;
struct PreviewPositionView;
extern void Preview_SetPreviewFacing(struct PreviewFacingView *preview, CVector3 v);
struct ModelPreview;
extern void Preview_SelectPreviewModel(struct ModelPreview *preview, s32 id, s32 extra, s32 expected);
extern void Preview_SelectMatchingPreviewModel(struct ModelPreview *preview, s32 id, s32 extra, s32 expected);
extern void Preview_SetPreviewAngle(struct PreviewAngleView *preview, s32 angle);
extern void Preview_SetPreviewPosition(struct PreviewPositionView *preview, CVector3 v);
/**
 * The 0x188 byte actor definition a model preview copies in to describe the actor it shows.
 * @behavior Gives the preview its actor kind, flags and bounds, which the preview's embedded actor is built from.
 */
typedef struct PreviewActorDefinition {
    s32 kind;
    s32 gate;
    f32 presetFloat;
    s32 characterWord;
    char pad10[0x14 - 0x10];
    s32 flags;
    s32 boundsA;
    s32 boundsB;
    char pad20[0x180 - 0x20];
    s32 reservedWordLow;
    s32 reservedWord;
} PreviewActorDefinition;
/**
 * The stripped down level actor a model preview embeds, with its position, motion, transform, animation and render state.
 * @behavior Stands in for a level actor on the menu screens so a character model can animate and draw there without a level.
 */
typedef struct ModelPreviewActor {
    u8 kind;
    s8 team;
    s8 reserved2;
    s8 actorStateByte;
    u16 modelIndex; /* 0x4: LevelActor modelIndex */
    char pad6[0x8 - 0x6];
    CVector3 position;
    s32 modelRecord;
    void *definition;
    s32 velocityXBits;
    s32 velocityYBits;
    s32 velocityZBits;
    s32 motionAngleXBits;
    s32 motionAngleYBits;
    s32 motionAngleZBits;
    s32 attachedObjectAddress;
    s32 motionState;
    s32 motionIndex;
    f32 floorHeight;
    s32 floorDirectionXBits;
    f32 floorDirectionY;
    s32 floorDirectionZBits;
    CVector3 scale;
    s32 rotationXBits;
    s32 rotationYBits;
    s32 rotationZBits;
    s32 rotationWBits;
    f32 yaw;
    s32 eyeHeightBits;
    Matrix transform;
    s32 animationMatrixBufferAddress;
    s32 previousAnimationMatrixBufferAddress;
    s32 shadowAddress;
    char padC0[0xC4 - 0xC0];
    s32 resource;
    s32 resourceKey;
    s32 animationKey;
    s32 resourceFlags;
    s32 resourceAlignment;
    s32 resourceHandle;
    s32 resourceState;
    s32 resourceWindow;
    u16 type; /* 0xE4: LevelActor type */
    s8 actorStateE6;
    s8 actorStateE7;
    char padE8[0x100 - 0xE8];
    s32 flags;
    f32 animationTime;
    s16 animation;
    s16 nextAnimation;
    char pad10C[0x10E - 0x10C];
    s8 animationPending;
    s8 animationChanged;
    char pad110[0x138 - 0x110];
    s8 actorState138;
    s8 actorState139;
    char pad13A[0x13B - 0x13A];
    s8 actorState13B;
    char pad13C[0x140 - 0x13C];
    Box lightingZero;
    Box lightingOne;
    char pad170[0x1A0 - 0x170];
    s32 collisionEnabled;
    char pad1A4[0x1A5 - 0x1A4];
    s8 animationState;
    char pad1A6[0x1C4 - 0x1A6];
    CVector3 referencePosition;
    char pad1D0[0x1D8 - 0x1D0];
    s32 controllerAddress;
    char pad1DC[0x23A - 0x1DC];
    s8 lean;
    u8 updateCount;
    char pad23C[0x27C - 0x23C];
    s32 actorUpdateAddress;
    char pad280[0x28C - 0x280];
    s32 controllerUpdateAddress;
    char pad290[0x2E0 - 0x290];
    s32 renderFlags;
    s32 reservedWord1;
} ModelPreviewActor;
/**
 * A model preview with its actor kind, actor definition copy, embedded actor, position, facing, angle and pitch.
 * @behavior Shows a spinning character or object model on a menu screen, which callers create, select a model for, move and draw.
 */
typedef struct ModelPreview {
    s32 actorKind;
    PreviewActorDefinition copy4;
    char pad18C[0x190 - 0x18C];
    ModelPreviewActor sub190;
    s32 modelLoaded;
    char pad47C[0x480 - 0x47C];
    CVector3 position;
    CVector3 facing;
    f32 angleDegrees;
    s32 updatePose;
    s32 pitchDegrees;
} ModelPreview;
extern void *Preview_InitModelPreview(struct ModelPreview *, s32, s32, s32, s32, CVector3, CVector3, f32, s32);
extern void Preview_DrawModelPreview(struct ModelPreview *self);
extern void Preview_SetPreviewTransformUpdate(struct Object49C *object, s32 value);
#endif
