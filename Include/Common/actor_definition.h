#ifndef COMMON_ACTOR_DEFINITION_H
#define COMMON_ACTOR_DEFINITION_H
#include "types.h"
struct ActorDefinitionHeader;
struct EffectDefinitionBounds;
/**
 * @behavior Common header of an actor definition. Holds the kind, gate, character, selector bytes and flag word.
 */
typedef struct ActorDefinitionHeader {
    s32 kind;
    s32 gate;
    u8 pad8[4];
    s16 character;
    s8 first;
    u8 padF;
    s8 second;
    u8 pad11;
    s8 send;
    u8 pad13;
    s32 flags;
} ActorDefinitionHeader;

/**
 * @behavior Bounded variant of the effect definition. Extends the common actor definition header with two float bound values.
 */
typedef struct EffectDefinitionBounds {
    ActorDefinitionHeader header;
    f32 boundsA;
    f32 boundsB;
} EffectDefinitionBounds;

/**
 * @behavior Definition of a movement trigger. Extends the bounded definition with the radius to enter, to exit and to touch it.
 */
typedef struct SceneTriggerDefinition {
    EffectDefinitionBounds bounds;
    f32 enterRadius;
    f32 exitRadius;
    f32 touchRadius;
} SceneTriggerDefinition;

/**
 * @behavior Tail of a powerup definition from its flag word on. Holds the flags, the two bounds and the amount the powerup grants.
 */
typedef struct EffectAmount {
    s32 flags;
    f32 boundsA;
    f32 boundsB;
    f32 amount;
} EffectAmount;

extern struct ActorDefinitionHeader g_defaultEffectDefinition;
extern struct EffectDefinitionBounds g_boundedEffectDefinition;
#endif
