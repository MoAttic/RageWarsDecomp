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
 * Header of a Rob Northen compressed resource.
 * @behavior The loader reads the method, the decoded size and the packed size of a compressed resource through this layout, and the packed stream starts at the payload byte.
 */
struct RncHeader {
    s32 magicAndMethod;
    s32 decodedByteCount;
    s32 packedByteCount;
    u16 decodedChecksum;
    u16 packedChecksum;
    u8 leeway;
    u8 chunkCount;
    s8 payloadStart;
};
typedef struct RncHeader RncHeader;
struct EffectSystem;
struct CVector3_t;
void Particle_AverageOwnerEffectPositions(struct EffectSystem *effectSystem, void *ownerId, CVector3 *averagePositionOut);
struct Shared_Particle;
void Particle_UpdateMatrix(struct Shared_Particle *particle);
struct LevelActor;
extern void Particle_FindNearestForeignEffectDistance(struct EffectSystem *effectSystem, struct LevelActor *actor, f32 *distanceOut);
#endif
