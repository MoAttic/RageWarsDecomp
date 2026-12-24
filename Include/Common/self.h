#ifndef COMMON_SELF_H
#define COMMON_SELF_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/brain.h"
#include "Common/navigation_node_and_route_views.h"
extern float g_wheelNegativeAngleWrap;



struct Self;
/**
 * A player record as the visible pursuit update receives it.
 * @behavior The pursuit update MUST treat it as a whole player.
 */
struct Self {
    /** The player. @behavior MUST be linked to a computer player brain. */
    Player record;
};


struct CloseAttackBrain;
typedef struct CloseAttackBrain CloseAttackBrain;
/**
 * The brain as the close attack pickup search sees it.
 * @behavior The search MUST set the route phase of the brain.
 */
struct CloseAttackBrain {
    /** The brain. @behavior Its current node MUST be valid. */
    Brain brain;
};


extern float g_wheelMinimumSectorAngle;

struct CloseAttackActor;
typedef struct CloseAttackActor CloseAttackActor;

/**
 * A player record as the close attack updates receive it.
 * @behavior Combat updates MUST treat it as a whole player.
 */
struct CloseAttackActor {
    /** The player. @behavior MUST be linked to a computer player brain. */
    Player record;
};






struct WheelProbeState;
/**
 * The brain as the wheel probe reset sees it.
 * @behavior A reset MUST refill both wheel tables of a brain that has a player.
 */
struct WheelProbeState {
    /** The brain. @behavior Its player MUST be non null for a reset. */
    Brain brain;
};



struct WheelProbeClipState;
/**
 * The brain as the wheel probe step sees it.
 * @behavior Each step MUST measure one ray and advance the ray index.
 */
struct WheelProbeClipState {
    /** The brain. @behavior Its wheel ray index MUST stay between 0 and 8. */
    Brain brain;
};

struct WheelProbeClipState;
typedef struct WheelProbeClipState WheelProbeClipState;



extern float g_wheelSectorConversionLimits;


extern float g_wheelPositiveAngleWrap;

extern float g_wheelMaximumSectorAngle;


struct Shared_Actor;











extern float g_wheelAngleToSectorScale;


struct Self;
typedef struct Self Self;


extern float g_wheelSectorAngleOffset;

struct LevelActor;







extern float g_behaviorInitialPlayerLevel;

extern float g_behaviorInitialPlayerDistance;






extern s32 Graphu64_NextRandom(void);

extern s32 Portal_CollectIncidentLinks(CNavData *, s32, s32 *, s32 *);
#endif
