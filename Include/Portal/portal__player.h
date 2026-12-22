#ifndef PORTAL_PORTAL_PLAYER_H
#define PORTAL_PORTAL_PLAYER_H
struct AiController;
f32 Portal_GetEngagementDistance(struct AiController *controller);
struct CNavData_t;
extern void Portal_AssignPlatformEndpoints(struct CNavData_t *graph);
#endif
