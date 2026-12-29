#ifndef ENGINE_INSTANCE_INSTHDR_H
#define ENGINE_INSTANCE_INSTHDR_H
#include "types.h"
extern f32 InstHdr_GetActorTerritoryRadius(void *object);
#include "Common/vector.h"
struct Node75;
struct RegionSet;
extern void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, struct Node75 *effectOwner, f32 initialLifetime);
#include "Frontend/frontend.h"
#include "Ai/shared_pickupgoalnode.h"
#include "Common/navigation_node_and_route_views.h"
struct CNavData_t;
#include "Common/probe.h"
#include "Common/objb.h"
#include "types.h"

struct ActorSurfaceSampleVector;

typedef struct ActorSurfaceSampleVector ActorSurfaceSampleVector;

extern void *InstHdr_GetTypeOneItemValue(void *actorStorage);
struct Shared_CollisionActor;
extern f32 InstHdr_GetActorGroundHeight(struct Shared_CollisionActor *actor, s32 unusedFlag);
extern s32 InstHdr_CanActorCastShadow(void *actor);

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

struct Shared_PoseActor;

struct StateFlags;


extern s32 InstHdr_IsActorControllerActive(char *actor);

extern float g_defaultActorShadowRadius;

extern void Insthdr_PlayActorGraphSound(void *actor, CVector3 position, s32 sound, f32 volume);
extern s32 Insthdr_GetModelPropertyFlag1(void *obj);
extern s32 Insthdr_GetModelPropertyFlag2(void *obj);


extern s32 InstHdr_HasEnabledMotionHooks(void *actor);
extern f32 InstHdr_GetActorBaseOffset(void *actorStorage);
#endif
