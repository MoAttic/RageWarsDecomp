#ifndef FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#define FRONTEND_FRONTEND_DRAWMODELPREVIEW_H
#include "Common/label.h"
#include "Common/level_actor.h"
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
    union {
        /** Common actor definition header. @behavior Previews MUST clear its kind, gate and flags, and model matching MUST compare its character. */
        ActorDefinitionHeader header;
        /** The leading words with the float the header does not name. @behavior MUST alias header. */
        struct {
            /** Actor definition kind. @behavior MUST alias header.kind. */
            s32 kind;
            /** Gate word of the definition. @behavior MUST alias header.gate. */
            s32 gate;
            /** Float set to 10240 for previews. @behavior Previews MUST set it before the actor is initialised. */
            f32 presetFloat;
        } preset;
    }; /* +0x000 */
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
 * A model preview with its actor kind, actor definition copy, embedded actor, position, facing, angle and pitch.
 * @behavior Shows a spinning character or object model on a menu screen, which callers create, select a model for, move and draw.
 */
typedef struct ModelPreview {
    /** Actor definition kind shown. @behavior Model matching MUST compare it. */
    s32 actorKind; /* +0x000 */
    /** Copy of the actor definition. @behavior The actor MUST be built from this copy. */
    PreviewActorDefinition definition; /* +0x004 */
    /** Embedded level actor that is drawn, 8-byte aligned for its libultra light blocks. @behavior MUST only be used when modelLoaded is set. */
    LevelActor actor __attribute__((aligned(8))); /* +0x190 */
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
