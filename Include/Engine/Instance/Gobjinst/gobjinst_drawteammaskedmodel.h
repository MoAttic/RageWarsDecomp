#ifndef ENGINE_INSTANCE_GOBJINST_GOBJINST_DRAWTEAMMASKEDMODEL_H
#define ENGINE_INSTANCE_GOBJINST_GOBJINST_DRAWTEAMMASKEDMODEL_H
#include "Common/model_render.h"
#include "Common/object_instance_transform_and_render_views.h"
#include "Common/triple.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Render/rangenode.h"
#include "Engine/link.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Common/actorresourceheader.h"
#include "Engine/Instance/gobjinst.h"
#include "Common/sharedplayer.h"
#include "Common/approachlocation.h"
#include "Common/level_actor.h"
#include "Common/localdecoderange.h"
#include "Common/mtx.h"
#include "Game/builddirectionmatrix.h"
#include "Scene/cache_allocateresourceat.h"
#include "Particle/graphu64_matrixfromeulerxyz.h"
#include "Scene/cache_allocateresourceat.h"
#include "System/engine_data_source.h"
#include "Common/vector4f.h"
extern void Cache_MarkResourceInUse(s32 heap, struct CacheResourceNode *resource);
extern char g_GameObject_BuildLitActorResourceAddress;
extern char s_actorLitModelResourceTag;
extern char g_actorParticleEffectSystem[];
extern void GameObject_DrawActorShadow(char *obj, s32 shadowContext, char *info);

extern s32 Gastate_GetAnimationEventEntries(void *animationState);

extern CQuatern Gobjinst_BuildActorAimQuaternion(char *actor);
#endif
