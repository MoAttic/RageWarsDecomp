#ifndef ENGINE_SCENE_SCENE_FINDTRACKEDACTORS_H
#define ENGINE_SCENE_SCENE_FINDTRACKEDACTORS_H
#include "types.h"
struct PathMotionWaypoint;

extern struct PathMotionWaypoint *Scene_GetPlatformRoutePoint(void *a, s32 b, s32 c);
extern s32 Scene_FindNearestRouteFrame(void *worldPointer, s32 routeIndex, void *queryPosition);

#endif
