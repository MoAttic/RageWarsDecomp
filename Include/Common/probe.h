#ifndef COMMON_PROBE_H
#define COMMON_PROBE_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/actor_definition.h"
#include "Common/resident_event_handler.h"


extern float g_actorBoneAimSourceY;

extern float g_actorBoneAimAngleScale;


extern float g_actorAffineMatrixHomogeneousUnit;


struct SoundRequest;
struct Node75;
/**
 * @behavior Stack record of a model effect spawn: only position and owner are written and read.
 * @invariant No code reads kind, pad or flags; their meaning is unknown.
 */
struct SoundRequest {
    s32 kind;
    CVector3 position;
    char pad[0x148];
    struct Node75 *owner;
    s32 flags;
};

extern float g_actorBoneAimUpY;


struct SoundRequest;
typedef struct SoundRequest SoundRequest;


/**
 * Enemy definition as collision queries read it: the common header followed by the enemy settings.
 * @behavior Definitions of kinds 1 and 4 MUST be read through this layout.
 * @invariant pad18, pad38 and pad40 hold enemy words these queries do not read.
 */
typedef struct EnemyCollisionDefinition {
    /** Common definition header. @behavior Its flag word MUST hold the enemy property bits. */
    ActorDefinitionHeader header; /* 0x00 */
    u8 pad18[0x10];
    /** Collision radius of the body. @behavior Radius queries MUST return it. */
    f32 bodyRadius; /* 0x28 */
    /** Radius of the shadow. @behavior Shadow and reach queries MUST return it. */
    f32 shadowRadius; /* 0x2C */
    /** Height of a live actor. @behavior Height queries MUST return it. */
    f32 bodyHeight; /* 0x30 */
    /** Height of an inactive actor. @behavior Inactive actors MUST use it. */
    f32 inactiveHeight; /* 0x34 */
    u8 unread38[4]; /* @unread */
    /** Territory radius. @behavior Territory queries MUST return it. */
    f32 territoryRadius; /* 0x3C */
    u8 unread40[0xC]; /* @unread */
    /** Collision option bits. @behavior Option queries MUST mask this word. */
    s32 optionFlags; /* 0x4C */
    /** Value read by InstHdr_GetTypeOneResourceValue50. @behavior Only kind 1 definitions MUST supply it. */
    f32 typeOneValue; /* 0x50 */
} EnemyCollisionDefinition;

/**
 * Definition with a collision cylinder right after the common header.
 * @behavior Radius and height queries of kinds 0, 5, 6, 8, 10, 12, 13 and 14 MUST read this layout.
 */
typedef struct CylinderCollisionDefinition {
    /** Common definition header. @behavior Its flag word MUST hold the property bits. */
    ActorDefinitionHeader header; /* 0x00 */
    /** Collision radius. @behavior Radius queries MUST return it. */
    f32 collisionRadius; /* 0x18 */
    /** Collision height. @behavior Height queries MUST return it. */
    f32 collisionHeight; /* 0x1C */
    /** Height of the origin above the base. @behavior Base offset queries of kind 0 MUST return it. */
    f32 baseOffset; /* 0x20 */
} CylinderCollisionDefinition;

/**
 * Destructible definition, named as in the retail CDestructibleIntelligence_t record.
 * @behavior Kind 7 radius and height queries MUST read this layout.
 */
typedef struct DestructibleCollisionDefinition {
    /** Common definition header. @behavior Its flag word MUST hold the destructible flags. */
    ActorDefinitionHeader header; /* 0x00 */
    /** Starting health. @behavior MUST match the intelligence record. */
    s16 health; /* 0x18 */
    /** Collision radius. @behavior Radius queries MUST return it. */
    f32 collisionRadius; /* 0x1C */
    /** Collision height. @behavior Height queries MUST return it. */
    f32 collisionHeight; /* 0x20 */
} DestructibleCollisionDefinition;

/**
 * @behavior Describes a kind 2 collision resource with a collision mode halfword followed by the height, width and depth of its shape.
 * @invariant pad24 holds a word no code reads.
 */
typedef struct CollisionShapeResource {
    /** Common definition header. */
    ActorDefinitionHeader header; /* 0x00 */
    /** Shape mode. @behavior Mode 2 MUST select the largest extent as radius. */
    u16 mode; /* 0x18 */
    /** Height of the shape. @behavior Radius queries MUST use it. */
    f32 height; /* 0x1C */
    /** Width of the shape. @behavior Radius queries of mode 2 MUST compare it. */
    f32 width; /* 0x20 */
    u8 unread24[4]; /* @unread */
    /** Depth of the shape. @behavior Radius queries of mode 2 MUST compare it. */
    f32 depth; /* 0x28 */
} CollisionShapeResource;
extern f32 g_activePlayerActorRadius;
extern f32 g_collisionShapeRadiusScale;
#endif
