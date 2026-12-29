#include "Common/route_chase_records.h"
#include "Common/self.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Ai/shared_pickupgoalnode.h"
#include "Ai/Nav/Patrol/patrol.h"
#include "Scene/scene_findtrackedactors.h"
#include "Engine/Scene/scene_findtrackedactors.h"
#include "Behaviour/behaviour.h"
#include "Ai/nav_symbols.h"
#include "Ai/Nav/player.h"
#include "Ai/Nav/portal.h"

/* Runs a computer player's patrol step: starts its route on the first route of g_world_AchieveUpdateresultsscreen,
   or random roaming (-2) when there are none; once within g_patrolGoalArrivalDistance of its goal node it advances the
   route position (wrapping at the route length) and drops the goal; a dropped goal is then
   taken from the route through Scene_GetPlatformRoutePoint and Portal_FindNearestPointIndex_Patrol, or a random node of g_navigationGraph when
   roaming; finally runs Nav_SteerAlongRoute, Nav_RunBehaviorHandler and Nav_UpdatePlayerSteering. */

/**
 * Per frame update that patrols a level route, or wanders random nodes when the level has none.
 * @behavior Starts on route 0 (or -2 for random). Within g_patrolGoalArrivalDistance of the goal node advances the
 * route position, wrapping, then takes the node nearest the next route point or a random node. Follows the route,
 * runs a handler step and steers.
 * @param actor Actor whose player holds the patrol bot.
 */
void Nav_UpdatePatrolRoute(LevelActor *actor)
{
    AiController *bot = (AiController *)((Player *)actor->controller)->controller;
    CNavData *nodes = &g_navigationGraph;
    void *pos;
    Clip *route;

    if (bot->patrolRoute == -1) {
        Shared_World *routes = &g_world;

        if (*routes->routeCount > 0) {
            bot->patrolRoute = 0;
            bot->patrolPosition = 0;
            Scene_GetPlatformRoute(routes, bot->patrolRoute);
        } else {
            bot->patrolRoute = -2;
            bot->patrolPosition = -1;
        }
        bot->mode = -1;
    }
    if (bot->current == bot->mode) {
        pos = Scaled_GetControllerPosition(bot);
        if (Graphu64_GetPointDistance(pos, Portal_GetGraphPoint(nodes, bot->mode)) < g_patrolGoalArrivalDistance) {
            if (bot->patrolRoute >= 0) {
                route = Scene_GetPlatformRoute(&g_world, bot->patrolRoute);
                bot->patrolPosition++;
                if (bot->patrolPosition == route->frames) {
                    bot->patrolPosition = 0;
                }
            }
            bot->mode = -1;
        }
    }
    if (bot->mode == -1) {
        if (bot->patrolRoute == -2) {
            bot->mode = Graphu64_NextRandom() % nodes->m_nNavNodes;
        } else {
            bot->mode = Portal_FindNearestPointIndex(nodes, Scene_GetPlatformRoutePoint(&g_world, bot->patrolRoute, bot->patrolPosition));
        }
    }
    Nav_SteerAlongRoute(bot);
    Nav_RunBehaviorHandler(bot);
    Nav_UpdatePlayerSteering(bot);
}


/**
 * Enter routine of the patrol state.
 * @behavior Zeroes the handler index (0x220) and sets the patrol route (0x224) to -1, so the next update chooses a
 * route again.
 * @param actor Actor whose player holds the patrol bot.
 */
void Nav_ResetPatrolRouteSelection(RouteChaseActor *actor) {
    RouteChaseBot *bot = (RouteChaseBot *)((Player *)actor->actor.controller)->controller;
    bot->brain.state = 0;
    bot->brain.patrolRoute = -1;
}
