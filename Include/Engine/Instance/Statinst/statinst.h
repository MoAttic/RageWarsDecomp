#ifndef ENGINE_INSTANCE_STATINST_STATINST_H
#define ENGINE_INSTANCE_STATINST_STATINST_H
#include "Common/objb.h"
#include "Engine/geometry.h"
#include "Menu/scene_resource_preview_and_collision_views.h"
#include "Common/model_render.h"
#include "Render/material_color_and_fog_views.h"
#include "Common/propgeometry.h"
#include "World/static_model_instance_views.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/gameplay_camera.h"
#include "types.h"
#include "Scene/cache_allocateresourceat.h"
#include "Scene/cache_allocateresourceat.h"
#include "Particle/graphu64_matrixfromeulerxyz.h"
#include "Engine/link.h"
#include "Engine/session.h"
#include "Statinst/statinst_acquiregeometry.h"
#include "Common/approachlocation.h"
#include "System/engine_data_source.h"
extern s32 g_gameFrameCounter;
extern f32 g_staticObjectFadeThresholdAndAlpha[];
/* The resource tag string every static placed object reads; each version names the same text differently. */
#if defined(VERSION_EU)
extern char s_staticInstanceResourceTag[];
#elif defined(VERSION_EU_X)
extern char s_staticModelResourceTag[];
#elif defined(VERSION_US)
extern char s_staticGeometryResourceTag[];
#elif defined(VERSION_US_REV1)
extern char s_staticPropResourceTag[];
#endif
struct LevelActor;
extern int Statinst_SelectDistanceVariant(void *object);
extern void Statinst_RefreshResourceUsage(void *resourceBinding);
extern s8 Statinst_SelectGameModeVariant(struct LevelActor *actor);
extern void Statinst_DrawForGameMode(void *owner, void *camera);
#endif
