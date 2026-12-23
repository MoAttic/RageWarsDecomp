struct LevelActor;
#ifndef GOBJINST_GOBJINST_BUILDACTORTRANSFORM_H
#define GOBJINST_GOBJINST_BUILDACTORTRANSFORM_H
#include "Engine/graphics_math.h"
#include "Common/shared_menureply.h"
struct WeightedTable;
struct Shared_ParticleLighting;
void Gobjinst_DrawMaskedModelWithLighting(void *actor, void *unusedShadowContext, void *renderSettings, struct Shared_ParticleLighting *lighting);
#endif
