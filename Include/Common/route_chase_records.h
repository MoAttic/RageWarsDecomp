#ifndef COMMON_ROUTE_CHASE_RECORDS_H
#define COMMON_ROUTE_CHASE_RECORDS_H
#include "types.h"
#include "Common/sharedplayer.h"
struct RouteChaseBot;
struct RouteChasePlayer;
struct RouteChaseThing;
/**
 * @behavior Chase target record from the legacy US revision C that exposes the world position at offset 0x8.
 */
typedef struct RouteChaseThing {
    u8 pad0[8];
    CVector3 pos;
} RouteChaseThing;
/**
 * @behavior Chase bot record that tracks the current route node, goal, destination, target and arrival state at measured offsets.
 */
typedef struct RouteChaseBot {
    struct RouteChaseThing *self;
    s32 node;
    u8 pad8[4];
    s32 goal;
    u8 pad10[0x1C];
    CVector3 dest;
    u8 pad38[0x30];
    struct RouteChaseThing *target;
    u8 pad6C[0x28];
    s8 routeReady; /* 0x94 */
    u8 pad95[0x27];
    s32 targetId;
    u8 padC0[0x160];
    s32 closeAttackState;
    s32 resetWord224;
    u8 pad228[0x10];
    s32 arrived;
} RouteChaseBot;
/**
 * @behavior Chase view of a player that reaches the controlling RouteChaseBot at offset 0x1454.
 */
typedef struct RouteChasePlayer {
    u8 pad0[0x1454];
    struct RouteChaseBot *bot;
} RouteChasePlayer;
/**
 * @behavior Chase view of an actor that reaches its RouteChasePlayer at offset 0x1D8.
 */
typedef struct RouteChaseActor {
    u8 pad0[0x1D8];
    struct RouteChasePlayer *player;
} RouteChaseActor;


#endif
