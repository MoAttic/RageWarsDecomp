#include "Common/route_chase_records.h"
#include "Common/self.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Ai/shared_pickupgoalnode.h"
#include "Ai/Nav/Patrol/patrol.h"
#include "Scene/scene_findtrackedactors.h"
#include "Engine/Scene/scene_findtrackedactors.h"
#include "Behaviour/behaviour.h"
#include "Ai/nav_symbols.h"

/* Runs a computer player's patrol step: starts its route on the first route of g_world_AchieveUpdateresultsscreen,
   or random roaming (-2) when there are none; once within g_patrolGoalArrivalDistance of its goal node it advances the
   route position (wrapping at the route length) and drops the goal; a dropped goal is then
   taken from the route through Scene_GetPlatformRoutePoint and Portal_FindNearestPointIndex_Patrol, or a random node of g_navigationGraph when
   roaming; finally runs Nav_SteerAlongRoute, Nav_RunBehaviorHandler and Nav_UpdatePlayerSteering. */

/**
 * Follows the bot's patrol route: advances the route position on arrival, picks the next goal node and runs steering and the behavior handler.
 * @param actor Patrol actor whose bot state is updated.
 * @behavior A patrolling bot walks its route, picks the next goal node on arrival and keeps steering and acting along the way.
 */
void Nav_UpdatePatrolRoute(PatrolActor *actor)
{
    PatrolBot *bot = actor->player->bot;
    CNavData *nodes = &g_navigationGraph;
    void *pos;
    Clip *route;

    if (bot->route == -1) {
        Shared_World *routes = &g_world;

        if (*routes->routeCount > 0) {
            bot->route = 0;
            bot->routePos = 0;
            Scene_GetPlatformRoute(routes, bot->route);
        } else {
            bot->route = -2;
            bot->routePos = -1;
        }
        bot->goal = -1;
    }
    if (bot->node == bot->goal) {
        pos = Scaled_GetControllerPosition(bot);
        if (Graphu64_GetPointDistance(pos, Portal_GetGraphPoint(nodes, bot->goal)) < g_patrolGoalArrivalDistance) {
            if (bot->route >= 0) {
                route = Scene_GetPlatformRoute(&g_world, bot->route);
                bot->routePos++;
                if (bot->routePos == route->frames) {
                    bot->routePos = 0;
                }
            }
            bot->goal = -1;
        }
    }
    if (bot->goal == -1) {
        if (bot->route == -2) {
            bot->goal = Graphu64_NextRandom() % nodes->m_nNavNodes;
        } else {
            bot->goal = Portal_FindNearestPointIndex(nodes, Scene_GetPlatformRoutePoint(&g_world, bot->route, bot->routePos));
        }
    }
    Nav_SteerAlongRoute(bot);
    Nav_RunBehaviorHandler(bot);
    Nav_UpdatePlayerSteering(bot);
}


/**
 * Clears the bot's close attack state and resets its patrol route selection.
 * @param actor Route chase actor whose bot is reset.
 * @behavior The bot forgets its close attack and its patrol route choice, so it picks fresh ones.
 */
void Nav_ResetPatrolRouteSelection(RouteChaseActor *actor) {
    RouteChaseBot *bot = actor->player->bot;
    bot->closeAttackState = 0;
    bot->resetWord224 = -1;
}
