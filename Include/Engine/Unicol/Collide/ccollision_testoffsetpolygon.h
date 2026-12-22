#ifndef ENGINE_UNICOL_COLLIDE_CCOLLISION_TESTOFFSETPOLYGON_H
#define ENGINE_UNICOL_COLLIDE_CCOLLISION_TESTOFFSETPOLYGON_H
#include "Collide/ccollision_testsegmentdisk.h"
#include "Common/sharedplayer.h"
#include "Common/output.h"
#include "types.h"
#include "Engine/Unicol/plane.h"
#include "Graphu64/graphu64_getangledistance.h"
#include "Common/approachlocation.h"
#include "Common/sky_layers.h"
#include "Common/motion_step.h"
#include "Common/ballisticparams.h"
#include "Common/Lone/collision_current_actor.h"
#include "Common/runtime_declarations.h"
#include "Engine/Unicol/collide.h"
#include "Plane/ccollision_intersectfrontplanepoint.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Common/weapon_screen_message_operations.h"
#include "Common/triple.h"
#include "Common/virtual_pager.h"
#include "Common/rendersortrecord.h"
#include "Anim/collision_ray.h"
extern f32 g_collisionSlackThresholdFactors_de[];
extern s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction);

extern f32 g_collisionSlackThresholdFactors_de[];

extern s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction);

extern void CInstanceCollision_TraceInteractiveActors(char *obj);
#endif
