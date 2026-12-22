#ifndef ENGINE_ANIMPOOL_H
#define ENGINE_ANIMPOOL_H
#include "types.h"


struct SceneStreamPair;
struct BitReader;
extern struct SceneStreamPair g_cameraVolumeBoundsMinZ;
struct CAnimPool;
extern void Animpool_UpdateSceneEffects(struct CAnimPool *scene, s32 world);

extern void Gobjinst_DispatchActorTypeUpdate(char *actor);
#include "Engine/bit_reader.h"
#endif
