#ifndef COMMON_ROUTE_CHASE_RECORDS_H
#define COMMON_ROUTE_CHASE_RECORDS_H
#include "types.h"
#include "Common/level_actor.h"
#include "Common/brain.h"
#include "Common/ai_behaviour_types.h"
struct RouteChaseBot;
/**
 * The computer player state read by the chase and patrol steps.
 * @behavior Chase code uses brain for the node, goal, patrol route and arrival words and controller for the
 * destination vector and chased object; both views cover one record.
 */
typedef struct RouteChaseBot {
    union {
        Brain brain; /**< Route, goal and arrival view. */
        AiController controller; /**< Destination and chased object view. */
    };
} RouteChaseBot;
/**
 * A level actor that belongs to a computer player.
 * @behavior Chase code reaches the player through the actor's controller link and the bot through that player.
 */
typedef struct RouteChaseActor {
    LevelActor actor; /**< The actor record. */
} RouteChaseActor;


#endif
