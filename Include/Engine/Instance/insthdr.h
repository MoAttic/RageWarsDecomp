#ifndef ENGINE_INSTANCE_INSTHDR_H
#define ENGINE_INSTANCE_INSTHDR_H
#include "types.h"
extern f32 InstHdr_GetActorTerritoryRadius(void *object);
#include "Common/vector.h"
extern void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, s32 effectOwner, f32 initialLifetime);
#include "Frontend/frontend.h"
#include "Ai/portal_isnodemovementblocked.h"
#include "Common/probe.h"
#include "Common/objb.h"
#include "types.h"

struct ActorSurfaceSampleVector;

typedef struct ActorSurfaceSampleVector ActorSurfaceSampleVector;

struct ActorSurfaceHeightView;

typedef struct ActorSurfaceHeightView ActorSurfaceHeightView;

struct InstanceItemValueView;

/**
 * View of an instance record that holds an item value.
 *
 * @behavior Exposes the kind byte, the item value pointer at offset 0x34 and the flag word after it.
 */
struct InstanceItemValueView {
    unsigned char kind;
    char pad[0x33];
    void *value;
    unsigned flags;
};

extern int InstHdr_GetTypeOneItemValue(void *actorStorage);
struct Shared_CollisionActor;
extern f32 InstHdr_GetActorGroundHeight(struct Shared_CollisionActor *actor, s32 unusedFlag);
extern s32 InstHdr_CanActorCastShadow(void *actor);

/**
 * View of an actor's surface height state.
 *
 * @behavior Exposes the base surface height at offset 0x0C and the pointer to the ground triangle at 0x14.
 */
struct ActorSurfaceHeightView {
    unsigned char padding_0[12];
    f32 surfaceBaseHeight;
    unsigned char padding_10[4];
    void *groundTriangle;
};

struct LevelActor;

extern int InstHdr_IsDefinitionKindOne(struct LevelActor *actor);

/**
 * Three word sample used to project a position onto the ground.
 *
 * @behavior Holds an x float, a zero word for the height and a z float.
 */
struct ActorSurfaceSampleVector {
    f32 a;
    s32 b;
    f32 c;
};

struct ActorSurfaceKeyView;

struct StateFlags;

/**
 * View of an actor's surface key.
 *
 * @behavior Exposes the pointer to the state flags of the surface at offset 0x14.
 */
struct ActorSurfaceKeyView {
    char pad[0x14];
    struct StateFlags *key;
};

extern s32 InstHdr_IsActorControllerActive(char *actor);

extern float g_defaultActorShadowRadius;

extern void Insthdr_PlayActorGraphSound(void *actor, CVector3 position, s32 sound, f32 volume);
extern s32 Insthdr_GetModelPropertyFlag1(void *obj);
extern s32 Insthdr_GetModelPropertyFlag2(void *obj);


extern s32 InstHdr_HasEnabledMotionHooks(void *actor);
#endif
