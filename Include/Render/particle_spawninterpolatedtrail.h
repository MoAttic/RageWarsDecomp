#ifndef RENDER_PARTICLE_SPAWNINTERPOLATEDTRAIL_H
#define RENDER_PARTICLE_SPAWNINTERPOLATEDTRAIL_H
#include "Common/packedmeshmaterial.h"
#include "Common/sharedplayer.h"
/**
 * Resource payload and its size.
 * @behavior Particle code reads the payload pointer and its byte count through this layout.
 */
struct ResourcePayloadSize {
    void * payload;
    s32 byteCount;
};
typedef struct ResourcePayloadSize ResourcePayloadSize;
/**
 * Header of a compressed resource.
 * @behavior The loader reads the method, the decoded size and the packed size of a compressed resource through this layout.
 */
struct RncCompressedResourceHeaderView {
    s32 magicAndMethod;
    s32 decodedByteCount;
    s32 packedByteCount;
    char pad8[0x6];
    s8 payloadStart;
};
struct EffectSystem;
struct CVector3_t;
void Particle_AverageOwnerEffectPositions(struct EffectSystem *effectSystem, s32 ownerId, CVector3 *averagePositionOut);
struct Shared_Particle;
void Particle_UpdateMatrix(struct Shared_Particle *particle);
struct LevelActor;
extern void Particle_FindNearestForeignEffectDistance(struct EffectSystem *effectSystem, struct LevelActor *actor, f32 *distanceOut);
#endif
