#ifndef ENGINE_ANIMPOOL_H
#define ENGINE_ANIMPOOL_H
#include "types.h"


struct SceneStreamPair;
struct BitReader;
extern struct SceneStreamPair g_cameraVolumeBoundsMinZ;
struct CAnimPool;
struct Shared_World;
extern void Animpool_UpdateSceneEffects(struct CAnimPool *scene, struct Shared_World *world);

#include "Engine/bit_reader.h"
#endif
