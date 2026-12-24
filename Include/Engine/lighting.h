#include "Data/rest_source_records.h"
#ifndef ENGINE_LIGHTING_H
#define ENGINE_LIGHTING_H
#include "Ai/ai_shared_symbols.h"
#include "Common/effectrender.h"
#include "Ai/player_symbols.h"
#include "Common/vector.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Actors/vertex_light_and_actor_views.h"
struct LightVolumeRecord;
struct Vertices38;
struct FixedPointMatrix;
struct SceneLightVolume;
/**
 * Light volume of a scene.
 *
 * @behavior Holds what the engine needs to test and light a point inside the volume.
 */
struct SceneLightVolume {
    /** Falloff of the light. @behavior The intensity MUST fall by it toward the edge. */
    f32 falloff;
    /** Base light value. @behavior MUST scale the light. */
    f32 value;
    /** Light colour of the volume. @behavior Settings flag 0x4000 MUST zero it. */
    CVector3 direction; /* 0x08 */
    /** Axis of a shape 1 volume. @behavior MUST be set from the stored tilt. */
    CVector3 axis; /* 0x14 */
    /** World to volume matrix. @behavior Point tests MUST use it. */
    f32 inverse[16]; /* 0x20: world to volume, Graphu64_InvertAffineMatrix(inverse, transform) */
    /** Volume to world matrix. @behavior inverse MUST be its inverse. */
    f32 transform[16]; /* 0x60: volume to world */
    /** World box of the volume. @behavior Queries MUST reject boxes outside it. */
    Box bounds; /* 0xA0: Region_ComputePointBounds_LightVolumeAndTriggerViews over the 8 corners */
    /** Flag byte copied from the record. @behavior Lighting MUST test it for the surface normal. */
    u8 flagB8;
    /** Set when the volume has almost no rotation. @behavior Evaluation MAY skip the rotation then. */
    u8 flagB9;
    /** Animation mode. @behavior Nonzero MUST animate the light. */
    u8 animatedLight; /* 0xBA: Link_GetLightAnimationOffset */
    /** Volume shape. @behavior 1 MUST use the axis instead of a rotation. */
    u8 shape; /* 0xBB */
    /** Seed of the animation. @behavior Link_GetLightAnimationOffset MUST read it. */
    u8 animationSeed; /* 0xBC */
    /** Set when only listed instances are lit. @behavior Instance queries MUST consult the id list. */
    u8 instanceFiltered; /* 0xBD: Lighting_DecodeBoxTransform */
};
typedef struct SceneLightVolume SceneLightVolume;
/**
 * Light volumes of a world sector, section 2 of the sector model pack.
 *
 * @behavior Gives the light queries the number of volumes and the first one.
 */
typedef struct LightVolumeList {
    /** Byte stride of one volume. @behavior Readers MUST NOT assume another stride. */
    s32 stride;
    /** Number of volumes. @behavior Queries MUST stop at it. */
    s32 count;
    /** First volume. @behavior MUST be followed by the remaining count minus one volumes. */
    struct SceneLightVolume volumes[1];
} LightVolumeList;
extern s32 Lighting_EvaluateLightVolume(struct SceneLightVolume *lightVolume, CVector3 worldPoint, CVector3 surfaceNormal, f32 *lightTransform, CVector3 *lightContribution, f32 *contributionWeight);
extern void Lighting_AccumulateVertexLighting(struct SceneLightVolume * *lights, s32 lightCount, struct Vertices38 *mesh, struct FixedPointMatrix *matrices, CVector3 *output, s32 multiple);
extern void Lighting_AccumulateDirectionalLighting(struct Vertices38 *data, struct FixedPointMatrix *matrices, CVector3 *output, s32 skin);
#if defined(VERSION_DE)
extern unsigned int g_actionInitBreakableMotionRecordTable_de[339];
#endif
/**
 * Light volume as the level resource stores it, 76 bytes long.
 *
 * @behavior Lighting_DecodeBoxTransform expands it into a SceneLightVolume.
 */
typedef struct LightVolumeRecord {
    /** Position in fixed point. @behavior MUST be scaled before use. */
    s32 translation[3];
    /** Rotation or tilt in fixed point. @behavior MUST be scaled before use. */
    s32 rotation[3];
    /** Scale in fixed point. @behavior MUST be scaled before use. */
    s32 scale[3];
    /** Falloff in fixed point. @behavior MUST be scaled before use. */
    s32 falloff;
    /** Base value in fixed point. @behavior MUST be scaled before use. */
    s32 value;
    /** Shape in the low byte of the word. @behavior 1 MUST mean a tilted volume. */
    u32 shape;
    /** Stored record word at 0x30. @readers none. @behavior Meaning unproven. */
    u32 pad;
    /** Flag in the low byte of the word. @behavior The decoder MUST copy it. */
    u32 flagB8;
    /** Animation mode in the low byte of the word. @behavior The decoder MUST copy it. */
    u32 animatedLight;
    /** Light colour in fixed point. @behavior MUST be scaled before use. */
    u32 direction[3];
    /** Instance filter flag in the low byte of the word. @behavior The decoder MUST copy it. */
    u32 instanceFiltered;
} LightVolumeRecord;
extern void Lighting_DecodeBoxTransform(struct SceneLightVolume *self, struct LightVolumeRecord *src);
extern s32 Lighting_EvaluateLocalVolume(struct SceneLightVolume *lightVolume, CVector3 localPosition, CVector3 *vectorComponents, f32 *intensity);
extern char g_actionEnterDispatchTriggerPairs_eu[];
extern char g_actionEnterDispatchTriggerPairs_eu_x[];
extern char g_actionMotionDispatchTriggerPairs_eu[];
extern char g_actionMotionDispatchTriggerPairs_eu_x[];
extern char g_actionMotionDispatchTriggerPairs_us[];
extern char g_damageDispatchTriggerPairs_eu[];
extern char g_damageDispatchTriggerPairs_eu_x[];
extern char g_damageDispatchTriggerPairs_us[];
extern char g_movingMotionDispatchTriggerPairs_de[];
extern char g_movingMotionDispatchTriggerPairs_eu[];
extern char g_movingMotionDispatchTriggerPairs_us[];
/**
 * End state word that closes an actor dispatch table.
 *
 * @behavior US rev 1 tables end with one.
 */
typedef struct ActorEndFragment {
    /** End state word. @behavior The table walk MUST stop on it. */
    s32 endState;
} ActorEndFragment;
extern ActorEndFragment g_secondaryCollisionContextAnimIdEndFragment;
extern ActorEndFragment g_deviceRespondToActivationEndFragment;
extern ActorEndFragment g_spawnAIDispatchSpawnChoiceEndFragment;
extern ActorEndFragment g_movingAIGetDeviceHealthEndFragment;
extern ActorEndFragment g_defaultCollisionInfoNullEndFragment;
extern char g_spawnActorDispatchTriggerPairs_de[];
extern char g_spawnActorDispatchTriggerPairs_eu[];
extern char g_triggeredMotionDispatchTriggerPairs_de[];
extern char g_triggeredMotionDispatchTriggerPairs_eu[];
extern char g_triggeredMotionDispatchTriggerPairs_us[];
extern char g_turretDispatchTriggerPairs_de[];
extern char g_turretDispatchTriggerPairs_eu[];
extern char g_turretDispatchTriggerPairs_eu_x[];
extern char g_turretDispatchTriggerPairs_us[];
extern char s_litVerticesAllocationTag[13];
extern s32 g_vertexLightingMode;
extern CVector3 g_vertexLightAccumulation[];
extern char g_primaryCollisionContext[];
#if defined(VERSION_DE)
extern const unsigned int k_litVerticesTrailingWord;
#endif
#endif
