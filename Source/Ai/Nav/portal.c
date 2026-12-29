#include "Common/animationtriggerdefinition.h"
#include "Render/rangenode.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Portal/portal__player.h"
#include "Render/particle_spawninterpolatedtrail.h"
#include "Common/integerstate2c.h"
struct Shared_Arg0;
#include "Common/listheader.h"
#include "Render/movingai.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Ai/Nav/farthest.h"
#include "Ai/Nav/Route/route.h"
#include "Common/pooled_floats.h"
#include "Engine/Scene/scene_findtrackedactors.h"
#include "Gobjinst/gameobject_movetoxzkeepheight.h"
#include "Scene/scene_findtrackedactors.h"
#include "Engine/session.h"
#include "Ai/ai_functions.h"
#include "Ai/Nav/portal.h"
#include "Ai/Nav/player.h"
#include "Ai/nav.h"

/* Runs a computer player's engagement timer: while the countdown is positive it rerolls the
   wait as the config's base at 8 plus a random share (scale g_timedActionWaitRandomScale) of its spread
   and counts down; at zero it counts the opponents in range through Particle_CountOwnerListOneEffects (three counting as
   the whole wait) and either sets the waiting flag while fewer than the wait or starts pursuit with
   the countdown at -1 and a wait from the config's alternating wait base and spread (scale g_alternatingActionWaitRandomScale); during pursuit
   the wait runs down, ends early once the player is within g_alternatingActionTargetRange of its target on the target's
   height, and when it reaches zero sets the pursuit-ended flag and acts through Portal_InitializeRandomActionSettings. Written in the style of
   Portal_UpdateMeterGatedActionBurst with the random scale loaded into a local first. */




struct EffectSystem;


struct LevelActor;


/**
 * Runs the attack pacing that matches the computer player's character and weapon gear, then applies the fire input.
 * @behavior Returns while the player's cooldown is positive. Looks up g_actorBehaviorDispatchModes by
 *    selectedAction * 2 + gear - 1: 0 to 3 timed burst, 4 held burst, 5 alternating bursts, 6 meter gated burst,
 *    7 counted effect action, 8 one frame of fire; 9 or more returns. Timed and held bursts receive the half of the
 *    g_actorBehaviorActionConfigs record chosen by gear. While actionFlagFrames is positive it sets 0x4000 in
 *    actionFlags and inputFlags and decrements the count.
 * @param controller AI controller, NULL does nothing. Its player MUST be valid; a target is needed by the burst
 *    updates.
 * @hazard selectedAction and gear index the dispatch and config tables unchecked.
 */
void Portal_DispatchActorBehavior(void *controller)
{
    /* Dispatch the current actor mode through its per-type behavior table. */
    void *state;
    s32 mode;
    s32 type;
    Player *actor;

    state = controller;
    if (state == 0) {
        return;
    }
    actor = *(Player **)state;
    if (0.0f < actor->cooldown) {
        return;
    }

    mode = actor->actorParts[1].gear;
    type = actor->selectedAction;
    mode -= 1;
    {
        u32 dispatch = *(&g_actorBehaviorDispatchModes[0] + mode + type * 2);
        if (dispatch >= 9) {
            return;
        }
        switch (dispatch) {
        case 0: goto case_0;
        case 1: goto case_0;
        case 2: goto case_0;
        case 3: goto case_0;
        case 4: goto case_1;
        case 5: goto case_3;
        case 6: goto case_5;
        case 7: goto case_4;
        case 8: goto case_2;
        }
    }
case_0:
        Portal_UpdateTimedActionBurst(state, (char *)&((AiConfig *)&g_actorBehaviorActionConfigs)[type] + mode * ((char *)&((AiConfig *)0)->alternateDelayBase - (char *)0));
        goto dispatched;
case_1:
        Portal_UpdateHeldActionBurst(state, (char *)&((AiConfig *)&g_actorBehaviorActionConfigs)[type] + mode * ((char *)&((AiConfig *)0)->alternateDelayBase - (char *)0));
        goto dispatched;
case_2:
        ((Brain *)state)->actionFlagFrames = 1;
        goto dispatched;
case_3:
        Portal_UpdateAlternatingActionBursts(state, &((AiConfig *)&g_actorBehaviorActionConfigs)[type]);
        goto dispatched;
case_4:
        Portal_UpdateCountedEffectAction(state, &((AiConfig *)&g_actorBehaviorActionConfigs)[type]);
        goto dispatched;
case_5:
        Portal_UpdateMeterGatedActionBurst(state, &((AiConfig *)&g_actorBehaviorActionConfigs)[type]);
case_6:
case_7:
case_8:
dispatched:

    if (((Brain *)state)->actionFlagFrames > 0) {
        ((Brain *)state)->player->actionFlags |= 0x4000;
        ((Brain *)state)->player->inputFlags |= 0x4000;
        ((Brain *)state)->actionFlagFrames -= 1;
    }
}

/**
 * Paces attacks between a primary rhythm and an occasional alternate rhythm, requesting fire when aimed closely
 * enough.
 * @behavior A positive alternateCountdown ticks down; at 0 a random roll either starts the alternate phase
 *    (countdown -1, new alternate delay and duration) or rerolls the countdown. In the alternate phase
 *    actionDuration ticks down with actionFlagFrames held at 1, and on reaching 0 the primary timings and countdown
 *    are rerolled. A positive actionDelay then ticks down. Otherwise, if the signed angle to the target is not
 *    above the alternate or primary limit, fireRequested is set and the next delay loaded.
 * @param controller Controller to update. controller, its target and the target's player MUST be valid.
 * @param aiConfig Full action configuration record.
 * @hazard controller->target is dereferenced without a NULL check.
 * @bug The signed angle has only an upper bound, so any negative angle passes the aim test.
 */
void Portal_UpdateAlternatingActionBursts(AiController *controller, AiConfig *aiConfig)
{
    s32 remainingTicks;
    f32 randomRangeOrAngleLimit;
    f32 scaledActionDuration;
    f32 randomBurstScale;
    s32 nextActionDelay;

    remainingTicks = controller->alternateCountdown;
    if (remainingTicks > 0) {
        remainingTicks = remainingTicks - 1;
        controller->alternateCountdown = remainingTicks;
        if (remainingTicks == 0) {
            randomRangeOrAngleLimit = g_actionBurstRandomRange;
            if (Graphu64_RandomFloat(randomRangeOrAngleLimit) < g_actionBurstAlternateChance) {
                controller->alternateCountdown = -1;
                controller->actionDelay = aiConfig->alternateDelayBase;
                controller->actionDelay = (s32) ((f32) controller->actionDelay
                    + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->alternateDelaySpread));
                controller->actionDuration = aiConfig->alternateDurationBase;
                controller->actionDuration = (s32) ((f32) controller->actionDuration
                    + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->alternateDurationSpread));
            } else {
                controller->alternateCountdown = aiConfig->alternateCountdownBase;
                controller->alternateCountdown = (s32) ((f32) controller->alternateCountdown
                    + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->alternateCountdownSpread));
            }
        }
    }
    if (controller->alternateCountdown == -1) {
        remainingTicks = controller->actionDuration - 1;
        controller->actionDuration = remainingTicks;
        if (remainingTicks == 0) {
            randomRangeOrAngleLimit = g_actionBurstRestartRandomRange;
            controller->alternateCountdown = aiConfig->alternateCountdownBase;
            controller->alternateCountdown = (s32) ((f32) controller->alternateCountdown
                + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->alternateCountdownSpread));
            controller->actionDelay = aiConfig->primaryDelayBase;
            controller->actionDelay = (s32) ((f32) controller->actionDelay
                + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->primaryDelaySpread));
            controller->actionDuration = aiConfig->primaryDurationBase;
            scaledActionDuration = (f32) controller->actionDuration
                + (Graphu64_RandomFloat(randomRangeOrAngleLimit) * (f32) aiConfig->primaryDurationSpread);
            controller->actionFlagFrames = 0;
            controller->actionDuration = (s32) scaledActionDuration;
        } else {
            controller->actionFlagFrames = 1;
        }
    }
    remainingTicks = controller->actionDelay;
    if (remainingTicks > 0) {
        controller->actionDelay = remainingTicks - 1;
        return;
    }
    if (controller->actionFlagFrames > 0) {
        nextActionDelay = aiConfig->alternateDelayBase;
        randomBurstScale = Graphu64_RandomFloat(g_actionBurstAlternateDelayRandomRange);
        if (1) {
            randomRangeOrAngleLimit = g_actionBurstAlternateAngleLimit;
            nextActionDelay = (s32) ((f32) nextActionDelay + (randomBurstScale * (f32) aiConfig->alternateDelaySpread));
        }
    } else {
        nextActionDelay = aiConfig->primaryDelayBase;
        nextActionDelay = (s32) ((f32) nextActionDelay + (Graphu64_RandomFloat(g_actionBurstPrimaryDelayRandomRange) * (f32) aiConfig->primaryDelaySpread));
        randomRangeOrAngleLimit = g_actionBurstPrimaryAngleLimit;
    }
    {
        AiTarget *aiTarget = controller->target;
        Player *targetPlayer = aiTarget->record.actorParts[0].linkedPlayer;
        if (!(randomRangeOrAngleLimit < Barrel_GetSignedAngleToPoint(controller->player,
                                    targetPlayer->pos))) {
            controller->fireRequested = 1;
            controller->actionDelay = nextActionDelay;
        }
    }
}

/**
 * Waits until enough of the player's type 1007 or 1054 effects exist, then triggers them when they reach the target.
 * @behavior While `actionDelay` is positive it rerolls `actionDuration` from the primary wait values and
 *    decrements it. At 0
 *    it counts the effects (a count of 3 lowers `actionDuration` to 3); below `actionDuration` it sets
 *    `waitingFlag` and returns, else it sets `actionDelay` to -1 and rolls the alternate wait. Afterwards
 *    `actionDuration`
 *    ticks down and is forced to 0 when the mean effect position, at the target's height, is within
 *    g_alternatingActionTargetRange (squared) of the target. At 0 it sets actionFlagFrames to 1 and calls
 *    Portal_InitializeRandomActionSettings.
 * @param controller Controller of the computer player; its player and target MUST be set.
 * @param config Action configuration record giving the two wait bases and spreads.
 * @hazard controller->target is dereferenced without a NULL check.
 */
void Portal_UpdateCountedEffectAction(Brain *controller, AiConfig *config) {
    s32 count;
    CloseAttackActor *target;
    CVector3 pos;
    f32 range;
    f32 scale;

    if (controller->actionDelay > 0) {
        scale = g_timedActionWaitRandomScale;
        controller->actionDuration = config->primaryDurationBase;
        controller->actionDuration =
            (f32) controller->actionDuration
            + Graphu64_RandomFloat(scale) * (f32) config->primaryDurationSpread;
        controller->actionDelay -= 1;
        return;
    }
    if (controller->actionDelay == 0) {
        count = Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem[0], controller->player);
        if (count == 3) {
            controller->actionDuration = count;
        }
        if (count < controller->actionDuration) {
            controller->waitingFlag = 1;
            return;
        }
        controller->actionDelay = -1;
        scale = g_alternatingActionWaitRandomScale;
        controller->actionDuration = config->alternateDurationBase;
        controller->actionDuration =
            (f32) controller->actionDuration
            + Graphu64_RandomFloat(scale) * (f32) config->alternateDurationSpread;
        return;
    }
    controller->actionDuration -= 1;
    target = (CloseAttackActor *)controller->target->actorParts[0].linkedPlayer;
    Particle_AverageOwnerEffectPositions(&g_actorParticleEffectSystem[0], controller->player, &pos);
    range = g_alternatingActionTargetRange;
    pos.y = target->record.pos.y;
    if (Graphu64_GetSquaredDistance(&pos, &target->record.pos) < range) {
        controller->actionDuration = 0;
    }
    if (controller->actionDuration == 0) {
        controller->actionFlagFrames = 1;
        Portal_InitializeRandomActionSettings(controller, config);
    }
}

/**
 * Arms a fire press when another owner's effect is close, and paces aimed bursts.
 * @behavior A positive alternateCountdown ticks down. At 0, when the squared distance to the nearest foreign
 *    effect is under g_meterActionEffectDistanceLimit, a roll above meterThreshold sets actionFlagFrames from the
 *    alternate duration, and the countdown is rerolled from the meter cooldown plus actionFlagFrames. A positive
 *    actionDelay then ticks down. Delay -1 holds fireRequested and counts actionDuration down; delay 0 starts the
 *    burst once the signed target angle is not above Portal_GetEngagementDistance. When the duration reaches 0 it
 *    clears fireRequested and rerolls the timings.
 * @param object AI controller, NULL does nothing.
 * @param settings Full action configuration record.
 * @hazard controller->target is dereferenced without a NULL check while actionDelay is 0.
 * @bug The signed angle has only an upper bound, so any negative angle passes the aim test.
 */
void Portal_UpdateMeterGatedActionBurst(void *object, void *settings) {
    AiController *controller = object;
    AiConfig *aiConfig = settings;
    s32 timer;
    s32 minus_one;
    Player *record;
    f32 distance;

    if (controller == 0) {
        return;
    }

    timer = controller->alternateCountdown;
    if (timer == 0) {
        f32 value;

        Particle_FindNearestForeignEffectDistance(&g_actorParticleEffectSystem[0], controller->player, &value);
        if (value < g_meterActionEffectDistanceLimit) {
            f32 chanceBase = g_meterActionChanceBase;
            f32 threshold = Graphu64_RandomFloat(g_meterActionChanceRandomRange) + chanceBase;

            if ((f32) aiConfig->meterThreshold < threshold) {
                s32 base = aiConfig->alternateDurationBase;
                controller->actionFlagFrames =
                    (s32) ((f32) base + Graphu64_RandomFloat(chanceBase) * (f32) aiConfig->alternateDurationSpread);
            }
            controller->alternateCountdown = aiConfig->meterCooldownBase;
            controller->alternateCountdown =
                (s32) ((f32) controller->alternateCountdown +
                       Graphu64_RandomFloat(chanceBase) * (f32) aiConfig->meterCooldownSpread);
            controller->alternateCountdown += controller->actionFlagFrames;
        }
    } else {
        controller->alternateCountdown = timer - 1;
    }

    timer = controller->actionDelay;
    if (timer > 0) {
        controller->actionDelay = timer - 1;
        return;
    }
    minus_one = -1;
    if (timer == minus_one) {
        controller->fireRequested = 1;
        controller->actionDuration += minus_one;
    } else {
        record = controller->target->record.actorParts[0].linkedPlayer;
        distance = Barrel_GetSignedAngleToPoint(controller->player,
                                 record->pos);
        if (Portal_GetEngagementDistance(controller) < distance) {
            return;
        }
        controller->fireRequested = 1;
        controller->actionDelay = minus_one;
    }
    if (controller->actionDuration == 0) {
        controller->fireRequested = 0;
        Portal_InitializeRandomActionSettings(controller, aiConfig);
    }
}

/**
 * Loads the attack pacing configuration table from a resource pack.
 * @behavior Despite the name, copies 44 pack sections of 28 bytes each, as 22 pairs, into
 *    g_actorBehaviorActionConfigs.
 * @param resourcePack Pack whose sections 0 to 43 hold the records.
 * @hazard Each section is read as a full 28 byte record with no size or presence check.
 */
void Portal_LoadCollisionTable(void *resourcePack) {
    s32 queryInPair;
    s32 destinationOffset;
    s32 pairIndex;
    s32 pairByteOffset;
    s32 firstSectionOfPair;
    char *configTable;
    CollisionQuery *sourceQuery;
    char *destination;

    pairIndex = 0;
    configTable = &g_actorBehaviorActionConfigs;
    pairByteOffset = 0;
    do {
        queryInPair = 0;
        firstSectionOfPair = pairIndex * 2;
        destinationOffset = pairByteOffset;
        do {
            sourceQuery = SetN64_GetPackSection(resourcePack, firstSectionOfPair + queryInPair);
            destination = (char *)(destinationOffset + (s32)configTable);
            *(CollisionQuery *)destination = *sourceQuery;
            queryInPair += 1;
            destinationOffset += 28;
        } while (queryInPair < 2);
        pairIndex += 1;
        pairByteOffset += 56;
    } while (pairIndex < 22);
}

/**
 * Fires in bursts of a randomized duration, separated by a randomized delay and started only when aimed.
 * @behavior Calls Portal_UpdateRandomActionPulse, then a positive actionDelay ticks down. At delay 0 it returns
 *    while the signed target angle exceeds Portal_GetEngagementDistance, else sets fireRequested and delay -1. At
 *    delay -1 it sets fireRequested and counts actionDuration down. When the duration is 0 it clears
 *    fireRequested and calls Portal_InitializeRandomActionSettings.
 * @param controller AI controller, NULL does nothing.
 * @param settings Action configuration half for the current gear.
 * @hazard The controller's target is dereferenced without a NULL check while actionDelay is 0.
 * @bug The signed angle has only an upper bound, so any negative angle passes the aim test.
 */
void Portal_UpdateTimedActionBurst(void *controller, void *settings) {
    s32 timer;
    s32 minus_one;
    Player *record;
    f32 distance;

    if (controller == 0) {
        return;
    }
    Portal_UpdateRandomActionPulse(controller, settings);
    timer = ((AiController *)controller)->actionDelay;
    if (timer > 0) {
        ((AiController *)controller)->actionDelay = timer - 1;
        return;
    }
    minus_one = -1;
    if (timer == minus_one) {
        ((AiController *)controller)->fireRequested = 1;
        ((AiController *)controller)->actionDuration += minus_one;
    } else {
        record = ((AiController *)controller)->target->record.actorParts[0].linkedPlayer;
        distance = Barrel_GetSignedAngleToPoint(((AiController *)controller)->player, record->pos);
        if (Portal_GetEngagementDistance(controller) < distance) {
            return;
        }
        ((AiController *)controller)->fireRequested = 1;
        ((AiController *)controller)->actionDelay = minus_one;
    }
    if (((AiController *)controller)->actionDuration == 0) {
        ((AiController *)controller)->fireRequested = 0;
        Portal_InitializeRandomActionSettings(controller, settings);
    }
}

/**
 * Holds fire for a randomized duration and keeps holding afterwards while the target angle exceeds the limit.
 * @behavior Calls Portal_UpdateRandomActionPulse, then a positive actionDelay ticks down. At delay 0 it sets
 *    fireRequested and counts actionDuration down. Once the duration is 0 it sets actionDelay to -1; while the
 *    signed target angle is above Portal_GetEngagementDistance fireRequested stays set, otherwise it is cleared
 *    and Portal_InitializeRandomActionSettings rerolls the timings.
 * @param controller AI controller, NULL does nothing.
 * @param settings Action configuration half for the current gear.
 * @hazard The controller's target is dereferenced without a NULL check once the duration is 0.
 */
void Portal_UpdateHeldActionBurst(void *controller, void *settings) {
    AiController *brain = controller;
    s32 timer;
    Player *record;
    f32 distance;

    if (controller == 0) {
        return;
    }
    Portal_UpdateRandomActionPulse(controller, settings);
    timer = brain->actionDelay;
    if (timer > 0) {
        brain->actionDelay = timer - 1;
        return;
    }
    if (timer == 0) {
        brain->fireRequested = 1;
        brain->actionDuration -= 1;
    }
    if (brain->actionDuration != 0) {
        return;
    }
    brain->actionDelay = -1;
    record = brain->target->record.actorParts[0].linkedPlayer;
    distance = Barrel_GetSignedAngleToPoint(brain->player, record->pos);
    if (Portal_GetEngagementDistance(controller) < distance) {
        brain->fireRequested = 1;
        return;
    }
    brain->fireRequested = 0;
    Portal_InitializeRandomActionSettings(controller, settings);
}

/**
 * Occasionally injects a one-frame fire press with fresh timings between bursts.
 * @behavior A nonzero alternateCountdown is decremented. At 0, only when fireRequested is 0 and actionFlagFrames
 *    is not positive, a random roll above pulseChancePercent sets actionFlagFrames to 1 and calls
 *    Portal_InitializeRandomActionSettings; the countdown is then rerolled from its base and spread.
 * @param controller AI controller to update. controller MUST NOT be NULL.
 * @param settings Action configuration giving the pulse value and countdown base and spread.
 * @note The pulse happens when the roll exceeds pulseChancePercent, so a higher value makes it less likely.
 */
void Portal_UpdateRandomActionPulse(void *controller, void *settings) {
    AiController *randomPulseController = controller;
    AiConfig *pulseSettings = settings;
    s32 timer = randomPulseController->alternateCountdown;

    if (timer == 0) {
        if (randomPulseController->fireRequested == 0 && randomPulseController->actionFlagFrames <= 0) {
            f32 chanceBase = g_actionPulseChanceBase;
            f32 threshold = Graphu64_RandomFloat(g_actionPulseChanceRandomRange) + chanceBase;

            if ((f32) pulseSettings->pulseChancePercent < threshold) {
                randomPulseController->actionFlagFrames = 1;
                Portal_InitializeRandomActionSettings(controller, settings);
            }
            randomPulseController->alternateCountdown = pulseSettings->alternateCountdownBase;
            randomPulseController->alternateCountdown =
                (s32) ((f32) randomPulseController->alternateCountdown +
                       Graphu64_RandomFloat(chanceBase) * (f32) pulseSettings->alternateCountdownSpread);
        }
    } else {
        randomPulseController->alternateCountdown = timer - 1;
    }
}

/**
 * Rolls the timings of the next attack burst.
 * @behavior Sets actionDelay and actionDuration to the primary base plus a random share of the primary spread.
 *    When pulseChancePercent is exactly 100 it also sets actionFlagFrames to 1.
 * @param object AI controller to update. object MUST NOT be NULL.
 * @param settings Action configuration.
 */
void Portal_InitializeRandomActionSettings(void *object, void *settings) {
    AiController *controller = object;
    AiConfig *aiConfig = settings;
    f32 randomRange = g_actionSettingsRandomRange;

    controller->actionDelay = aiConfig->primaryDelayBase;
    controller->actionDelay = (s32) ((f32) controller->actionDelay + (Graphu64_RandomFloat(randomRange) * (f32) aiConfig->primaryDelaySpread));
    controller->actionDuration = aiConfig->primaryDurationBase;
    controller->actionDuration = (s32) ((f32) controller->actionDuration + (Graphu64_RandomFloat(randomRange) * (f32) aiConfig->primaryDurationSpread));
    if (aiConfig->pulseChancePercent == 100) {
        controller->actionFlagFrames = 1;
    }
}

/* Returns the difference between the constant after g_actionSettingsRandomRange and Scaled_GetDifficultyEngagementAdjustment's result, scaled by
   g_portalEngagementScale. */



/* Find the nearest world object matching each active target ID, clearing its active flag when no object is close enough. */


/**
 * Gives the aim angle limit used to start a burst, narrowed by the character's engagement value.
 * @behavior Returns (g_portalEngagementBase minus Scaled_GetDifficultyEngagementAdjustment) times
 *    g_portalEngagementScale. Callers compare it with a signed heading angle in radians, not with a distance.
 * @param controller Controller whose character and difficulty are read.
 * @return The angle limit in radians.
 */
f32 Portal_GetEngagementDistance(AiController *controller) {
    return (g_portalEngagementBase - Scaled_GetDifficultyEngagementAdjustment(controller)) * g_portalEngagementScale;
}


/* Give every platform-flagged search node the nearest moving platform and the
 * nearest point on it: a route platform (mode 4) offers each of its route points, any other platform
 * its base and its top (base + height, pushed out by radius along heading when radial). A node with
 * no platform loses its 0x200 flag. */


/* Collisions the actor would meet moving to a point (61.44 above it), without committing the move: the actor's header is saved and
 * restored around the trial move. */
/* Collects the points one portal away from a point, with the portal joining each; returns how many. */
/* Picks the controller's next point: follows a queued point when the actor may take it, otherwise the nearest reachable neighbour
 * (special portals and drops first while within the starting height). */

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif





#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif







/* Returns the difference between the constant after g_actionSettingsRandomRange and Scaled_GetDifficultyEngagementAdjustment's result, scaled by
   g_portalEngagementScale. */



/* Find the nearest world object matching each active target ID, clearing its active flag when no object is close enough. */


/**
 * Binds navigation points that stand for a world object to the nearest matching actor.
 * @behavior For each search node whose point has flag 1 and object id other than 1619, scans g_world actors:
 *    id 1614 matches actors with that object id, other ids match the model id of actors of type 1603 or 1604.
 *    The nearest match closer than g_navigationObjectLinkDistanceLimits[2] is stored in the node; otherwise the
 *    link is cleared and point flag 1 is removed.
 * @param graph Navigation graph with its search nodes and point table.
 */
void Portal_LinkNavigationObjects(Shared_Arg0 *graph)
{
  f32 candidateDistance;
  f32 nearestDistance;
  f32 emptyDistance;
  s32 *pointStorage;
  s32 actorByteOffset;
  s32 actorIndex;
  u32 candidateObjectId;
  u32 compare_id;
  Shared_WeaponSlot *candidateActor;
  NavigationPoint *navigationPoint;
  NavigationSearchNode *searchNode;
  Shared_WeaponSlot *nearestActor;
  Shared_World *ww;
  searchNode = graph->graph.searchNodes.head;
  ww = &g_world;
  if (searchNode != 0)
  {
    emptyDistance = g_navigationObjectLinkDistanceLimits[0];
    do
    {
      pointStorage = (s32 *)graph->graph.points;
      navigationPoint = (NavigationPoint *) (&((NavigationRawByteStorage *) pointStorage)->bytes[(searchNode->key * (*pointStorage)) + 8]);
      if (navigation_point_flags(navigationPoint) & 1)
      {
        nearestDistance = g_navigationObjectLinkDistanceLimits[1];
        nearestActor = 0;
        if (navigation_point_object_id(navigationPoint) != 1619)
        {
          actorIndex = 0;
          if (actorIndex < ww->actorCapacity)
          {
            actorByteOffset = 0;
            do
            {
              candidateActor = (Shared_WeaponSlot *) (&((NavigationRawByteStorage *) ww->actors)->bytes[actorByteOffset]);
              compare_id = navigation_point_object_id(navigationPoint);
              if (compare_id == 1614)
              {
                candidateObjectId = candidateActor->actor.type;
                goto compare;
              }
              if (((u32) (candidateActor->actor.type - 1603)) >= 2U)
              {
                goto advance;
              }
              candidateObjectId = Scene_GetModelIdAtIndex(ww, ((struct ActorActionDescriptor *)candidateActor->actor.definition)->info.id);
              compare_id = navigation_point_object_id(navigationPoint);
              compare:
              if (candidateObjectId == compare_id)
              {
                candidateDistance = Graphu64_GetPointDistance(navigationPoint, &candidateActor->actor.position0);
                if ((candidateDistance < nearestDistance) || (nearestDistance == emptyDistance))
                {
                  if (navigationPoint)
                  {
                    nearestDistance = candidateDistance;
                    nearestActor = candidateActor;
                  }
                  else
                  {
                    nearestDistance = candidateDistance;
                    nearestActor = candidateActor;
                  }
                }
              }

              advance:
              actorByteOffset += sizeof(LevelActor);

            }
            while ((++actorIndex) < ww->actorCapacity);
          }
          if (nearestActor != 0)
          {
            if (nearestDistance < g_navigationObjectLinkDistanceLimits[2])
            {
              searchNode->object = (Player *)nearestActor;
              goto next_node;
            }
          }
          searchNode->object = 0;
          navigation_point_clear_flags(navigationPoint, 1);
        }
      }
      next_node:
      searchNode = searchNode->next;

    }
    while (searchNode != 0);
  }
}

/**
 * Binds each platform point of the graph to the nearest platform actor and the nearest stop on it.
 * @behavior Collects actors with id 1602 from g_navigationPlatformActors. For each node whose point has flag
 *    0x200 it measures every route point of mode 4 platforms, or the base and top (height, plus radius along
 *    heading when radial) of others, and stores the closest platform and position in the node. With no candidate it
 *    stores a NULL platform and clears flag 0x200.
 * @param graph Navigation graph whose nodes are updated.
 * @hazard The local platform list holds 30 entries and the count is not limited.
 */
void Portal_AssignPlatformEndpoints(CNavData *graph) {
    NavigationPlatform *platforms[30];
    CVector3 chosenPosition, start, end;
    NavigationSearchNode *node;
    NavigationPoint *point;
    NavigationPlatform **slot;
    NavigationPlatform *candidate, *actor, *chosen;
    ActorMotionState *motion;
    CPlatformIntelligence *definition;
    PlatformRoute *route;
    CVector3 *position;
    f32 distance, best;
    s32 count, i, j, k, n;

    for (k = 29; k >= 0; k--) {
        platforms[k] = 0;
    }
    count = 0;
    for (n = 0; n < g_navigationPlatformActorCount; n++) {
        candidate = &g_navigationPlatformActors[n];
        if (candidate->objectId == 1602) {
            slot = &platforms[count];
            *slot = candidate;
            count++;
        }
    }
    for (node = graph->searchNodes.head; node != 0; node = node->next) {
        point = navigationRecord(graph->points, node->key);
        if (navigation_point_flags(point) & 0x200) {
            chosen = 0;
            best = -1.0f;
            for (i = 0; i < count; i++) {
                actor = platforms[i];
                motion = &actor->motion;
                definition = &actor->resource->motion;
                if (motion->ai.mode == 4) {
                    route = Scene_GetPlatformRoute(&g_world, motion->ai.route);
                    if (route != 0) {
                        for (j = 0; j < route->count; j++) {
                            position = &Scene_GetPlatformRoutePoint(&g_world, motion->ai.route, j)->pos;
                            distance = Graphu64_GetPointDistance(point, position);
                            if (distance < best || best == -1.0f) {
                                chosen = platforms[i];
                                best = distance;
                                chosenPosition = *position;
                            }
                        }
                    }
                } else {
                    start = motion->ai.startPosition;
                    end = motion->ai.startPosition;
                    end.y += definition->rise;
                    if (definition->radial != 0) {
                        end.x += definition->radius * Gu_Sinf(definition->heading);
                        end.z += definition->radius * Math_Cosf(definition->heading);
                    }
                    distance = Graphu64_GetPointDistance(point, &start);
                    if (distance < best || best == -1.0f) {
                        chosen = platforms[i];
                        best = distance;
                        chosenPosition = start;
                    }
                    distance = Graphu64_GetPointDistance(point, &end);
                    if (distance < best || best == -1.0f) {
                        chosen = platforms[i];
                        best = distance;
                        chosenPosition = end;
                    }
                }
            }
            if (chosen != 0) {
                node->platform = chosen;
                node->endpoint = chosenPosition;
            } else {
                node->platform = 0;
                navigation_point_clear_flags(point, 0x200);
            }
        }
    }
}

s32 Insthdr_IsInactiveOrCollisionOption4(void *actor);

/**
 * Trial moves an actor to a navigation point to see whether the move collides.
 * @behavior Raises the point by 61.44, picks a collision query from the actor's flags, moves it with
 *    Unicol_MoveActorWithCollision, then restores the first 80 bytes of the actor.
 * @param actor Actor to move and restore.
 * @param graph Navigation graph holding the points.
 * @param index Destination point index.
 * @return The number of collisions reported, 0 when there were none or the actor did not move.
 */
static __inline__ s32 navigationBlocked(Player *actor, CNavData *graph, s32 index) {
    CVector3 position;
    CollisionQuery query;
    u8 saved[80];
    s32 mode, result;
    position = ((NavigationPoint *)navigationRecord(graph->points, index))->position;
    position.y += 61.44f;
    if (actor->kind == 1 && (actor->actorParts[0].flags & 0x300000)) {
        query = g_portalAlternateCollisionQuery;
    } else {
        mode = Insthdr_GetModelCollisionFlag1(actor);
        if (Insthdr_IsInactiveOrCollisionOption4(actor) == 0) {
            if (mode != 0) query = g_portalModeCollisionQuery;
            else query = g_portalAlternateCollisionQuery;
        } else if (Insthdr_GetModelCollisionFlag8(actor) == 0) query = g_portalNoModelFlagCollisionQuery;
        else query = g_portalDefaultCollisionQuery;
    }
    query.w[0] = 0x4000;
    __builtin_memcpy(saved, actor, sizeof(saved));
    result = Unicol_MoveActorWithCollision(actor, position, &query);
    __builtin_memcpy(actor, saved, sizeof(saved));
    return result;
}
/**
 * Lists the points that share a link with a point, ignoring link direction and kind.
 * @behavior Scans all links and records the other end and the link index for each end that equals current.
 * @param graph Navigation graph holding the links.
 * @param current Point whose neighbors are wanted.
 * @param targets Receives the neighbor point indices.
 * @param portals Receives the matching link indices.
 * @return The number of entries written.
 * @hazard The output arrays are not bounded.
 */
static __inline__ s32 navigationNeighbours(CNavData *graph, s32 current, s32 *targets, s32 *portals) {
    NavigationPortal *portal;
    s32 count = 0;
    s32 i;
    for (i = 0; i < graph->m_nNavLinks; i++) {
        portal = navigationRecord(graph->m_pusNavLinks, i);
        if (portal->first == current) {
            targets[count] = portal->second;
            portals[count] = i;
            count++;
        }
        if (portal->second == current) {
            targets[count] = portal->first;
            portals[count] = i;
            count++;
        }
    }
    return count;
}
/**
 * Keeps the controller's current navigation point in step with where the player is.
 * @behavior For a computer player with a queued point that is in a motion state, pose 15 or movement flag 0x2000,
 *    it takes queue[0] when nearer and less than 307.2 vertically, then returns; a motion state while inactive
 *    instead clears queue[0]. Otherwise it picks a nearer linked point whose trial move has no collision. Points
 *    reached by link kinds 3, 10 or 5, or with flag 0x20 outside flag 0x1000, take priority when vertically closer.
 *    Points with attributes 0x300000 need flag 0x1000 or 0x2000. previous is saved when current changes.
 * @param graph Navigation graph holding the points and links.
 * @param actor Player whose controller is updated. actor and its controller MUST be valid.
 * @hazard The current point is not checked against -1 and the 64 entry neighbor arrays are not bounded.
 */
void Portal_UpdateActorCurrentNode(CNavData *graph, Player *actor) {
    s32 targets[64];
    s32 portalIds[64];
    CVector3 delta;
    NavigationPoint *point;
    NavigationPortal *portal;
    s32 climbing, swimming;
    s32 best, target;
    s32 count, found;
    s32 busy, hanging, release;
    s32 i;
    f32 dist, bestDist, height, dy;

    for (i = 0; i < 64; i++) {
        targets[i] = -1;
        portalIds[i] = -1;
    }
    found = 0;
    climbing = actor->movementFlags & 0x2000;
    swimming = actor->movementFlags & 0x1000;
    Graphu64_SubtractVectors(&delta, navigationRecord(graph->points, actor->controller->current), &actor->pos);
    if (climbing || swimming) {
        dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    } else {
        dist = delta.x * delta.x + delta.z * delta.z;
    }
    height = delta.y;
    bestDist = dist;
    if (height < 0.0f) {
        height = -height;
    }
    best = actor->controller->current;
    if (actor->computer != 0 && actor->controller->queue[0] != -1) {
        busy = InstHdr_GetActorMotionState(actor);
        hanging = actor->pose == 15;
        release = busy && !actor->active;
        if (busy || hanging || climbing) {
            if (!release) {
                target = actor->controller->queue[0];
                if (target == -1) {
                    target = actor->controller->mode;
                }
                point = navigationRecord(graph->points, target);
                Graphu64_SubtractVectors(&delta, &point->position, &actor->pos);
                if (climbing || swimming || (navigation_point_flags(point) & 0x200)) {
                    dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                } else {
                    dist = delta.x * delta.x + delta.z * delta.z;
                }
                if (dist < bestDist) {
                    /* within five steps (5 x 61.44) up or down */
                    if (delta.y < 0.0f ? -delta.y < 5 * 61.44f : delta.y < 5 * 61.44f) {
                        actor->controller->previous = actor->controller->current;
                        actor->controller->current = target;
                    }
                }
                return;
            }
            actor->controller->queue[0] = -1;
        }
    }
    count = navigationNeighbours(graph, actor->controller->current, targets, portalIds);
    for (i = 0; i < count; i++) {
        target = targets[i];
        point = navigationRecord(graph->points, target);
        portal = navigationRecord(graph->m_pusNavLinks, portalIds[i]);
        if (!(navigation_attributes(point) & 0x300000) || swimming || climbing) {
            Graphu64_SubtractVectors(&delta, &point->position, &actor->pos);
            if (climbing || swimming) {
                dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            } else {
                dist = delta.x * delta.x + delta.z * delta.z;
            }
            dy = delta.y;
            if (dy < 0.0f) {
                dy = -dy;
            }
            if (portal->kind == 3 || portal->kind == 10 || portal->kind == 5 || (!swimming && (navigation_point_flags(point) & 0x20))) {
                if (dy < height) {
                    if (!found) {
                        bestDist = -1.0f;
                        found = 1;
                    }
                    if (dist < bestDist || bestDist == -1.0f) {
                        if (!navigationBlocked(actor, graph, target)) {
                            bestDist = dist;
                            best = target;
                        }
                    }
                }
            } else if (dist < bestDist) {
                if (!navigationBlocked(actor, graph, target)) {
                    bestDist = dist;
                    best = target;
                }
            }
        }
    }
    if (actor->controller->current != best) {
        actor->controller->previous = actor->controller->current;
    }
    actor->controller->current = best;
}

f32 Graphu64_GetSquaredDistance(f32 *a, f32 *b);



struct CNavData_t;

/**
 * Lists the points one link away in a travel direction, nearest to a preferred point first.
 * @behavior Forward lists the second end of links starting at nodeKey (not kind 6) and the first end of links of
 *    kind 1, 4 or 7 ending there. Reverse lists the first end of all links ending at nodeKey and the second end of
 *    kind 1, 4 or 7 links starting there, and adds preferredNodeKey again when a link leads to it and its point has
 *    flag 2. With a preferred point the list is sorted by squared distance to it.
 * @param graph Navigation graph holding the points and links.
 * @param nodeKey Point whose neighbors are wanted.
 * @param preferredNodeKey Point to sort toward, or -1 to keep table order.
 * @param neighborsOut Receives the neighbor point indices.
 * @param reverseDirection Nonzero to collect in the reverse direction.
 * @return The number of entries written.
 * @hazard neighborsOut is not bounded.
 */
s32 Portal_CollectDirectedNeighbors(CNavData *graph, s32 nodeKey, s32 preferredNodeKey, s32 *neighborsOut, s32 reverseDirection) {
    NavigationPoint *point;
    NavigationBuffer *points;
    NavigationBuffer *m_pusNavLinksValue;
    s32 *neighborCursor;
    s32 i;
    s32 neighborCount;
    s32 j;
    s32 linkIndex;
    s32 reverseIsBidirectional;
    s32 forwardIsBidirectional;
    s32 kind;
    s32 reverseKind;
    NavigationPortal *portal;

    if (preferredNodeKey != -1) {
        points = graph->points;
        point = navigationRecord(points, preferredNodeKey);
    } else {
        point = NULL;
    }
    linkIndex = 0;
    neighborCount = 0;
    if (graph->m_nNavLinks > 0) {
        s32 reversibleKind4 = 4;
        s32 reversibleKind1 = 1;
        s32 reversibleKind7 = 7;
        s32 noRoom = -1;
        s32 forwardExcludedKind = 6;
        neighborCursor = neighborsOut;
        do {
            m_pusNavLinksValue = graph->m_pusNavLinks;
            portal = navigationRecord(m_pusNavLinksValue, linkIndex);
            if (reverseDirection != 0) {
                if (portal->second == nodeKey) {
                    neighborCount += 1;
                    *neighborCursor = (s32) portal->first;
                    neighborCursor += 1;
                }
                if (portal->first == nodeKey) {
                    kind = portal->kind;
                    if (kind != reversibleKind4) {
                        if ((s32) kind < 5) {
                            reverseIsBidirectional = 0;
                            if (kind != reversibleKind1) {

                            } else {
                                goto block_14;
                            }
                        } else {
                            reverseIsBidirectional = 0;
                            if (kind == reversibleKind7) {
                                goto block_14;
                            }
                        }
                    } else {
block_14:
                        reverseIsBidirectional = 1;
                    }
                    if (reverseIsBidirectional != 0) {
                        neighborCount += 1;
                        *neighborCursor = (s32) portal->second;
                        neighborCursor += 1;
                    }
                }
                if ((preferredNodeKey != noRoom) && (portal->first == nodeKey) && (portal->second == preferredNodeKey)
                        && (point != NULL) && (navigation_point_flags(point) & 2)) {
                    *neighborCursor = preferredNodeKey;
                    neighborCursor += 1;
                    neighborCount += 1;
                }
            } else {
                if ((portal->first == nodeKey) && (portal->kind != forwardExcludedKind)) {
                    neighborCount += 1;
                    *neighborCursor = (s32) portal->second;
                    neighborCursor += 1;
                }
                if (portal->second == nodeKey) {
                    reverseKind = portal->kind;
                    if (reverseKind != reversibleKind4) {
                        if ((s32) reverseKind < 5) {
                            forwardIsBidirectional = 0;
                            if (reverseKind != reversibleKind1) {

                            } else {
                                goto block_32;
                            }
                        } else {
                            forwardIsBidirectional = 0;
                            if (reverseKind == reversibleKind7) {
                                goto block_32;
                            }
                        }
                    } else {
block_32:
                        forwardIsBidirectional = 1;
                    }
                    if (forwardIsBidirectional != 0) {
                        neighborCount += 1;
                        *neighborCursor = (s32) portal->first;
                        neighborCursor += 1;
                    }
                }
            }
            linkIndex += 1;
        } while (linkIndex < graph->m_nNavLinks);
    }
    if (preferredNodeKey == -1) return neighborCount;
    if (point != 0) {
            for (j = 0; j < neighborCount - 1; j++) {
                for (i = j + 1; i < neighborCount; i++) {
                    NavigationBuffer *table = graph->points;
                    s32 firstIndex = neighborsOut[j] * table->stride;
                    s32 secondIndex = neighborsOut[i] * table->stride;
                    void *first = table->data + firstIndex;
                    void *other = table->data + secondIndex;
                    f32 distance = Graphu64_GetSquaredDistance(&point->position.x, first);
                    if (Graphu64_GetSquaredDistance(&point->position.x, other) < distance) {
                        s32 saved = neighborsOut[j];
                        neighborsOut[j] = neighborsOut[i];
                        neighborsOut[i] = saved;
                    }
                }
            }
    }
    return neighborCount;
}

/**
 * Searches for a path from a point to any point related to the requested one.
 * @behavior Resets all search nodes and the goal list, weighs pickup goals for owner, adds requested as a goal,
 *    then every point marked related to it in graph->links without attributes 0x04300000; when there is none, every
 *    related point without flag 0x400. Runs Portal_SearchPath from key and copies graph->result to selected.
 * @param obj Navigation graph to search.
 * @param key Start point index.
 * @param requested Point whose related points become goals.
 * @param owner Controller passed to Nav_SetPickupGoalWeights.
 * @return graph->result.
 * @hazard A key with no search node passes NULL to Portal_SearchPath.
 * @bug result is not cleared first, so a failed search returns the value of an earlier one.
 */
s32 Portal_SearchRelatedGoalPath(CNavData *obj, s32 key, s32 requested, void *owner) {
    NavigationSearchNode *node;
    s32 found;

    {
        NavigationSearchNode *reset;

        reset = obj->searchNodes.head;
        while (reset != 0) {
            reset->value = g_portalResetSearchValue;
            reset->state = -1;
            reset->extra = 0;
            reset->cost = 0;
            reset->estimate = 0;
            reset->total = 0;
            reset->open = 0;
            reset->goal = 0;
            reset->parent = 0;
            reset = reset->next;
        }
    }

    obj->selected = -1;
    obj->value = g_portalRelatedGoalDefaultValue;
    Route_ClearGoalList(obj);
    found = 0;
    Nav_SetPickupGoalWeights(owner);
    Nav_AddGoalNode((CNavData *)obj, requested);

    {
        s32 i;
        s32 count;
        u32 mask;

        i = found;
        count = obj->m_nNavNodes;
        if (count > 0) {
            mask = 0x04300000;
            do {
            char *record;
            s32 product;

            product = i * count;
            if (i != requested) {
                if (*((product + requested) * obj->links->stride + obj->links->data) != 0) {
                    record = (char *)obj->points +
                             (i * obj->points->stride + 8);
                    if (record != 0 && (navigation_attributes((NavigationPoint *)record) & mask) == 0) {
                        Nav_AddGoalNode((CNavData *)obj, i);
                        found++;
                    }
                }
            }
                i++;
                count = obj->m_nNavNodes;
            } while (i < count);
        }

        if (found == 0) {
            for (i = 0; i < obj->m_nNavNodes; i++) {
                char *record;
                s32 product;

                product = i * obj->m_nNavNodes;
                if (i != requested) {
                    if (*((product + requested) * obj->links->stride + obj->links->data) != 0) {
                        record = (char *)obj->points +
                                 (i * obj->points->stride + 8);
                        if (record != 0 && (navigation_point_flags((NavigationPoint *)record) & 0x400) == 0) {
                            Nav_AddGoalNode((CNavData *)obj, i);
                        }
                    }
                }
            }
        }
    }

    node = obj->searchNodes.head;
    if (node == 0) {
        goto not_found;
    }
    do {
        if (node->key == key) {
            goto search_done;
        }
        node = node->next;
    } while (node != 0);
not_found:
    node = 0;
search_done:
    Portal_SearchPath(obj, node);
    return obj->selected = obj->result;
}

s32 Portal_SearchPortalRoute(CNavData *, s32, s32, u8, s32, f32 *, f32);
/**
 * Lists the points that share a link with a point, ignoring link direction and kind.
 * @behavior Scans all links and records the other end and the link index for each end that equals key.
 * @param graph Navigation graph holding the links.
 * @param key Point whose neighbors are wanted.
 * @param out Receives the neighbor point indices.
 * @param edges Receives the matching link indices.
 * @return The number of entries written.
 * @hazard The output arrays are not bounded.
 */
static __inline__ s32 navigationNeighbors(CNavData *graph, s32 key, s32 *out, s32 *edges) {
    s32 i;
    s32 count = 0;
    for (i = 0; i < graph->m_nNavLinks; i++) {
        NavigationPortal *portal = navigationRecord(graph->m_pusNavLinks, i);
        if (portal->first == key) {
            out[count] = portal->second;
            edges[count] = i;
            count++;
        }
        if (portal->second == key) {
            out[count] = portal->first;
            edges[count] = i;
            count++;
        }
    }
    return count;
}
/**
 * Looks for a nearby point that starts a link of the wanted kind.
 * @behavior Returns startNode when a link of portalKind starts at it. Otherwise it runs
 *    Portal_SearchPortalRoute from each linked neighbor with depth maxDepth - 1 and the squared step distance, and
 *    keeps the last result that is not -1.
 * @param graph Navigation graph to search.
 * @param startNode Start point index.
 * @param portalKind Link kind wanted.
 * @param maxDepth Search depth.
 * @return The point found, or -1.
 * @bug A later neighbor's result replaces an earlier one without a distance comparison, so a farther point can win.
 * @hazard The 64 entry neighbor arrays are not bounded.
 */
s32 Portal_FindPortalRoute(CNavData *graph, s32 startNode, u8 portalKind, s32 maxDepth) {
    s32 neighborNodes[64];
    s32 neighborLinks[64];
    f32 distance;
    f32 *origin;
    f32 bestDistance;
    s32 foundNode;
    s32 result;
    s32 index;
    s32 neighborCount;
    NavigationPortal *portal;

    result = -1;
    bestDistance = g_portalSearchInitialBestDistance;
    for (index = 0; index < graph->m_nNavLinks; index++) {
        portal = navigationRecord(graph->m_pusNavLinks, index);
        if (portal->first == startNode && portal->kind == portalKind) return startNode;
    }
    origin = navigationRecord(graph->points, startNode);
    neighborCount = navigationNeighbors(graph, startNode, neighborNodes, neighborLinks);
    for (index = 0; index < neighborCount; index++) {
        distance = Graphu64_GetSquaredDistance(origin, navigationRecord(graph->points, neighborNodes[index]));
        foundNode = Portal_SearchPortalRoute(graph, startNode, neighborNodes[index], portalKind, maxDepth - 1, &distance, bestDistance);
        if (foundNode != -1) {
            bestDistance = distance;
            result = foundNode;
        }
    }
    return result;
}

/**
 * Depth limited recursive search for a point that starts a link of the wanted kind.
 * @behavior Returns currentNode when a link of portalKind starts there, or -1 at depth 0. Otherwise it expands the
 *    neighbors of previousNode, adding squared distances, recurses while under distanceLimit and keeps the shortest
 *    result, writing its length to routeDistance when under the limit.
 * @param graph Navigation graph to search.
 * @param previousNode Point whose neighbors are expanded.
 * @param currentNode Point tested for the link.
 * @param portalKind Link kind wanted.
 * @param remainingDepth Recursion levels left.
 * @param routeDistance Summed squared length so far, updated on success.
 * @param distanceLimit Upper bound on the summed length.
 * @return The point found, or -1.
 * @bug The neighbors expanded are those of previousNode, not currentNode, so the visited chain is not a link path.
 * @hazard The 64 entry neighbor arrays are not bounded.
 */
s32 Portal_SearchPortalRoute(CNavData *graph, s32 previousNode, s32 currentNode, u8 portalKind, s32 remainingDepth, f32 *routeDistance, f32 distanceLimit) {
    s32 neighborNodes[64];
    s32 neighborLinks[64];
    f32 candidateDistance;
    f32 *previousPosition;
    f32 bestDistance;
    s32 result;
    s32 index;
    s32 neighborCount;
    s32 portalNode;
    NavigationPortal *portal;

    bestDistance = g_portalRelatedGoalEmptyDistance;
    result = -1;
    for (index = 0; index < graph->m_nNavLinks; index++) {
        portal = navigationRecord(graph->m_pusNavLinks, index);
        if (portal->first == currentNode && portal->kind == portalKind) return currentNode;
    }
    if (remainingDepth == 0) return -1;
    previousPosition = navigationRecord(graph->points, previousNode);
    neighborCount = navigationNeighbors(graph, previousNode, neighborNodes, neighborLinks);
    for (index = 0; index < neighborCount; index++) {
        f32 *point = navigationRecord(graph->points, neighborNodes[index]);
        if (point != previousPosition) {
            candidateDistance = *routeDistance + Graphu64_GetSquaredDistance(previousPosition, point);
            if (candidateDistance < distanceLimit) {
                portalNode = Portal_SearchPortalRoute(graph, currentNode, neighborNodes[index], portalKind, remainingDepth - 1,
                    &candidateDistance, distanceLimit);
            } else {
                portalNode = -1;
            }
            if (portalNode != -1 && candidateDistance < bestDistance) {
                bestDistance = candidateDistance;
                result = portalNode;
            }
        }
    }
    if (bestDistance < distanceLimit) {
        *routeDistance = bestDistance;
    }
    return result;
}


/**
 * Gives the search heuristic of a node: the straight-line distance to the closest goal.
 * @behavior Takes the minimum distance from the node's point to every goal list entry, then also from the far end
 *    of each kind 9 link starting at the node.
 * @param graph Navigation graph holding the points, links and goal list.
 * @param node Search node to estimate from.
 * @return The smallest distance, or g_portalEstimateEmptyDistance when the goal list is empty.
 * @hazard The 64 entry neighbor arrays are not bounded.
 */
f32 Portal_EstimateGoalDistance(CNavData *graph, NavigationSearchNode *node)
{
    s32 neighbors[64];
    s32 portalIds[64];
    NavigationBuffer *portalTable;
    NavigationBuffer *exitPoints;
    NavigationBuffer *goalPoints;
    NavigationBuffer *exitGoalPoints;
    f32 empty;
    f32 distance;
    f32 exitDistance;
    f32 best;
    s32 goal;
    s32 exitGoal;
    s32 goalIndex;
    s32 neighborIndex;
    s32 neighborCount;
    NavigationPortal *portal;
    NavigationPoint *origin;
    NavigationPoint *exitPoint;
    best = g_portalEstimateEmptyDistance;
    empty = best;
    origin = navigationRecord(graph->points, node->key);
    for (goalIndex = 0; goalIndex < 64; goalIndex++)
    {
        goal = graph->m_nGoalList[goalIndex];
        if (goal == -1)
        {
            continue;
        }
        goalPoints = graph->points;
        distance = Graphu64_GetPointDistance(&origin->position.x, navigationRecord(goalPoints, goal));
        if ((distance < best) || (best == empty))
        {
            best = distance;
        }
    }

    for (goalIndex = 0; goalIndex < 64; goalIndex++)
    {
        neighbors[goalIndex] = -1;
        portalIds[goalIndex] = -1;
    }

    {
        s32 key = node->key;
        s32 *neighborBase = neighbors;
        s32 *portalBase = portalIds;
        s32 portalIndex = 0;
        s32 count = 0;
        s32 *neighborOut;
        s32 *portalOut;
        NavigationBuffer *links;
        NavigationPortal *link;
        if (graph->m_nNavLinks > portalIndex)
        {
            portalOut = portalBase;
            neighborOut = neighborBase;
            do
            {
                links = graph->m_pusNavLinks;
                link = navigationRecord(links, portalIndex);
                if (link->first == key)
                {
                    count += 1;
                    *neighborOut = link->second;
                    *portalOut = portalIndex;
                    portalOut++;
                    neighborOut++;
                }
                if (link->second == key)
                {
                    count += 1;
                    *neighborOut = link->first;
                    *portalOut = portalIndex;
                    portalOut++;
                    neighborOut++;
                }
                portalIndex += 1;
            }
            while (portalIndex < graph->m_nNavLinks);
        }
        neighborCount = count;
    }
    {
        for (neighborIndex = 0; neighborIndex < neighborCount; neighborIndex++)
        {
            portalTable = graph->m_pusNavLinks;
            portal = navigationRecord(portalTable, portalIds[neighborIndex]);
            if ((portal->kind == 9) && (portal->first == node->key))
            {
                exitPoints = graph->points;
                exitPoint = navigationRecord(exitPoints, portal->second);
                for (goalIndex = 0; goalIndex < 64; goalIndex++)
                {
                    exitGoal = graph->m_nGoalList[goalIndex];
                    if (exitGoal == -1)
                    {
                        continue;
                    }
                    exitGoalPoints = graph->points;
                    exitDistance = Graphu64_GetPointDistance(&exitPoint->position.x, navigationRecord(exitGoalPoints, exitGoal));
                    if ((exitDistance < best) || (best == g_portalExitEstimateEmptyDistance))
                    {
                        best = exitDistance;
                    }
                }

            }
        }

    }
    return best;
}


/**
 * Tests whether the search still has a node in a given open state.
 * @behavior Walks the search node list comparing the open field.
 * @param graph Navigation graph to scan.
 * @param status Value of open to look for.
 * @return 1 when a node matches, otherwise 0.
 */
static inline s32 navHasOpenNode(CNavData *graph, s32 status) {
    NavigationSearchNode *node = graph->searchNodes.head;
    while (node) {
        if (node->open == status) return 1;
        node = node->next;
    }
    return 0;
}
/**
 * Looks up the search node of a navigation point.
 * @behavior Walks the search node list comparing keys.
 * @param graph Navigation graph to scan.
 * @param key Point index.
 * @return The first matching node, or NULL.
 */
static inline NavigationSearchNode *navFindNode(CNavData *graph, s32 key) {
    NavigationSearchNode *node = graph->searchNodes.head;
    while (node) {
        if (node->key == key) return node;
        node = node->next;
    }
    return 0;
}
/**
 * Runs an A* search from a node to the first reachable goal node.
 * @behavior Repeatedly closes the open node (open 1 to 2) with the lowest total; a goal node's key is written to
 *    graph->result. Links of kind 1, 4 and 7 run both ways, others only from first to second; kinds 10 and 11 are
 *    skipped and kind 9 has zero length. A step costs the length plus the neighbor's extra, plus
 *    g_portalFlaggedNodeCost for point flag 0x400, at least 0. Cheaper routes reopen nodes.
 * @param graph Navigation graph with prepared search nodes and goals.
 * @param start Start node. MUST NOT be NULL.
 * @note When no goal is reached graph->result is left unchanged.
 * @hazard A neighbor without a search node is dereferenced as NULL.
 */
void Portal_SearchPath(CNavData *graph, NavigationSearchNode *start) {
    s32 neighbors[64];
    s32 portals[64];
    NavigationPoint *origin;
    NavigationPoint *destination;
    f32 initialEstimate;
    f32 estimate;
    f32 cost;
    f32 distance;
    f32 edgeCost;
    s32 neighborKey;
    s32 state;
    s32 index;
    s32 count;
    const s32 open = 1;
    s32 reversible;
    u8 edgeKind;
    NavigationPortal *portal;
    NavigationSearchNode *current;
    NavigationSearchNode *node;
    NavigationSearchNode *best;
    f32 minimum;
    NavigationSearchNode *next;

    start->cost = 0.0f;
    initialEstimate = Portal_EstimateGoalDistance(graph, start);
    start->estimate = initialEstimate;
    start->parent = 0;
    start->open = open;
    start->total = start->cost + initialEstimate;
    while (navHasOpenNode(graph, open)) {
        node = graph->searchNodes.head;
        best = 0;
        minimum = g_portalSearchInitialMinimum;
        while (node) {
            if (node->open == open) {
                if (node->total < minimum) {
                    best = node;
                    minimum = node->total;
                } else if (minimum == g_portalSearchEmptyTotal) {
                    best = node;
                    minimum = node->total;
                }
            }
            node = node->next;
        }
        if (best) best->open = 0;
        current = best;
        origin = navigationRecord(graph->points, current->key);
        if (current->goal != 0) {
            graph->result = current->key;
            return;
        }
        for (index = 0; index < 64; index++) {
            neighbors[index] = -1;
            portals[index] = -1;
        }
        count = navigationNeighbors(graph, current->key, neighbors, portals);
        for (index = 0; index < count; index++) {
            f32 minimumCost = 0.0f;
            neighborKey = neighbors[index];
            destination = navigationRecord(graph->points, neighborKey);
            next = navFindNode(graph, neighborKey);
            portal = navigationRecord(graph->m_pusNavLinks, portals[index]);
            switch (portal->kind) {
                case 1:
                case 4:
                case 7:
                    reversible = 1;
                    break;
                default:
                    reversible = 0;
                    break;
            }
            if (reversible == 0 && portal->first != current->key) continue;
            edgeKind = portal->kind;
            if (edgeKind == 10) continue;
            if (edgeKind == 11) continue;
            if (edgeKind == 9) {
                distance = 0.0f;
            } else {
                distance = Graphu64_GetPointDistance(&destination->position.x, &origin->position.x);
            }
            edgeCost = distance + next->extra;
            if (navigation_point_flags(destination) & 0x400) {
                edgeCost += g_portalFlaggedNodeCost;
            }
            if (edgeCost < minimumCost) {
                edgeCost = minimumCost;
            }
            state = next->open;
            cost = current->cost + edgeCost;
            if (((state ^ 2) == 0) || ((state ^ 1) == 0)) {
                if (!(next->cost <= cost)) {
                    goto update_neighbor;
                }
            } else {
update_neighbor:
                next->parent = current;
                next->cost = cost;
                estimate = Portal_EstimateGoalDistance(graph, next);
                next->estimate = estimate;
                next->total = next->cost + estimate;
                if ((next->open ^ 2) == 0) {
                    next->open = 0;
                }
                if ((next->open ^ open) != 0) {
                    next->open = open;
                }
            }
        }
        current->open = 2;
    }
}

/**
 * Tests whether a link may be travelled in both directions.
 * @behavior Matches link->type against 1, 4 and 7.
 * @param link Link to test.
 * @return 1 for those types, otherwise 0.
 */
static inline int isTwoWay(Link *link) {
    switch (link->type) {
    case 1:
    case 4:
    case 7:
        return 1;
    }
    return 0;
}



/**
 * Addresses a record in a table that carries its own stride.
 * @behavior Returns table + 8 + index * table[0].
 * @param table Table whose first word is the record stride, followed by 4 more header bytes.
 * @param index Record index, not range checked.
 * @return Pointer to the record.
 */
static inline void *Portal_PointRecordAt(s32 *table, s32 index) {
  return (u8 *)table + (index * table[0] + 8);
}


/**
 * Gives a navigation point by index.
 * @behavior Reads the point table pointer from the first word of table and calls Portal_PointRecordAt.
 * @param table Navigation graph, whose first word is the point table.
 * @param index Point index.
 * @return Pointer to the point record.
 * @hazard index is not range checked.
 */
void *Portal_GetGraphPoint(void *table, int index) {
    return Portal_PointRecordAt(*(s32 **)table, index);
}

/**
 * Gives a navigation link by index.
 * @behavior Returns the record at index in object->m_pusNavLinks, using the table's stride.
 * @param object Navigation graph.
 * @param index Link index.
 * @return Pointer to the link record.
 * @hazard index is not range checked.
 */
void *Portal_GetStridedTableEntry(struct CNavData_t *object, int index) {
    char *base = (char *)object->m_pusNavLinks;
    int stride = *(int *)base;
    return base + (index * stride + 8);
}

/**
 * Tests whether a link may be travelled in both directions.
 * @behavior Matches link->type against 1, 4 and 7.
 * @param link Link to test. link MUST NOT be NULL.
 * @return 1 for those types, otherwise 0.
 */
s32 Portal_IsReversibleLink(Link *link) {
    u8 linkTypeByte;
    s32 linkType;

    linkTypeByte = link->type;
    linkType = linkTypeByte;
    if (linkType == 4) {
        goto ret1;
    }
    if (linkType >= 5) {
        goto ge_5;
    }
    if (linkType == 1) {
        goto ret1;
    }
    goto ret0;
ge_5:
    if (linkType != 7) {
        goto ret0;
    }
ret1:
    return 1;
ret0:
    return 0;
}

/**
 * Prepares the search node of one navigation point when the level is set up.
 * @behavior Sets the key, initial value, state -1 and clears the list links, object, platform and endpoint. From
 *    the point in g_navigationGraph: flag 2 sets wait to g_portalNodeWaitAndHeightOffset, flag 0x40 sets ticks
 *    and flag 0x80 sets delay to a random 5 to 9; ticks and delay are otherwise 0.
 * @param searchNode Node storage to initialize.
 * @param nodeKey Index of the navigation point.
 * @note wait is written only for points with flag 2.
 */
void Portal_InitSearchNode(void *searchNode, s32 nodeKey)
{
  NavigationPoint *entry;
  NavigationSearchNode *node = searchNode;
  u16 flags;
  s32 *base;
  char *nodeStorage;
  node->value = g_portalNodeInitialValue;
  node->key = nodeKey;
  node->state = -1;
  node->previous = 0;
  node->next = 0;
  base = (s32 *)g_navigationGraph.points;
  nodeStorage = (char *)base + ((nodeKey * (*base)) + 8);
  entry = (NavigationPoint *)nodeStorage;
  flags = navigation_point_flags(entry);
  if (flags & 2)
  {
    node->wait = g_portalNodeWaitAndHeightOffset;
  }
  node->object = 0;
  node->ticks = 0;
  node->delay = 0;
  node->platform = 0;
  node->endpoint.x = 0;
  node->endpoint.y = 0;
  node->endpoint.z = 0;
  flags = navigation_point_flags(entry);
  if (flags & 0x40)
  {
    node->ticks = (Graphu64_NextRandom() % 5) + 5;
  }
  flags = navigation_point_flags(entry);
  if (flags & 0x80)
  {
    node->delay = (Graphu64_NextRandom() % 5) + 5;
  }
}
/**
 * Finds the navigation point closest to a world position.
 * @behavior Compares squared 3D distances over all points; the first of equal points wins.
 * @param pointSet Navigation graph holding the points.
 * @param point Position as a vector.
 * @return The point index, or -1 when the graph has no points.
 */
s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point) {
    CVector3 offset;
    f32 distanceSq;
    f32 bestDistanceSq;
    void *items;
    s32 index;
    s32 bestIndex;
    s32 stride;

    bestIndex = -1;
    bestDistanceSq = 0.0f;
    index = 0;
    if (pointSet->m_nNavNodes > 0) {
        do {
            items = pointSet->points;
            stride = *(s32 *)items;
            Graphu64_SubtractVectors(&offset, point, (char *)items + (index * stride + 8));
            distanceSq = (offset.x * offset.x) + (offset.y * offset.y) + (offset.z * offset.z);
            if ((bestIndex < 0) || (distanceSq < bestDistanceSq)) {
                bestIndex = index;
                bestDistanceSq = distanceSq;
            }
            index += 1;
        } while (index < pointSet->m_nNavNodes);
    }
    return bestIndex;
}
/**
 * Finds the link that leads from one point to another.
 * @behavior Returns the first link stored as from to to, or stored reversed with type 1, 4, 7 or 6.
 * @param graph Navigation graph holding the links.
 * @param from Start point index.
 * @param to End point index.
 * @return The link index, or -1 when none matches.
 */
int Portal_FindLinkIndex(CNavData *graph, int from, int to) {
    int i;
    Link *link;

    for (i = 0; i < graph->m_nNavLinks; i++) {
        link = (Link *)((char *)graph->m_pusNavLinks->data + i * graph->m_pusNavLinks->stride);
        if (link->from == from && link->to == to) {
            return i;
        }
        if (link->to == from && link->from == to && isTwoWay(link)) {
            return i;
        }
        if (link->to == from && link->from == to && link->type == 6) {
            return i;
        }
    }
    return -1;
}
/**
 * Lists every link touching a point, with the point at its other end.
 * @behavior Scans links in table order, ignoring direction and kind, and writes the partner and link index for
 *    each end equal to value.
 * @param list Navigation graph holding the links.
 * @param value Point index.
 * @param partners Receives the partner point indices.
 * @param indices Receives the link indices.
 * @return The number of entries written.
 * @hazard The output arrays are not bounded.
 */
s32 Portal_CollectIncidentLinks(CNavData *list, s32 value, s32 *partners, s32 *indices) {
    s32 i;
    s32 found;

    i = 0;
    found = 0;
    if (list->m_nNavLinks > 0) {
        do {
            s32 product = i * list->m_pusNavLinks->stride;
            s32 offset = product + 8;
            u16 *entry;
            u16 *other_entry;

            entry = (u16 *)((char *)list->m_pusNavLinks + offset);
            other_entry = entry;

            if (entry[0] == value) {
                found++;
                *partners = entry[1];
                *indices = i;
                indices++;
                partners++;
            }
            if (other_entry[1] == value) {
                found++;
                *partners = other_entry[0];
                *indices = i;
                indices++;
                partners++;
            }
            i++;
        } while (i < list->m_nNavLinks);
    }
    return found;
}

/**
 * Trial moves an actor to a navigation point and reports whether the move returned no collisions.
 * @behavior Raises the point by 61.44, picks a collision query from the actor's flags, calls
 *    Unicol_MoveActorWithCollision and then restores the actor's instance header.
 * @param nodeStorage Address of the point table pointer, such as a navigation graph.
 * @param instance Actor to move and restore.
 * @param nodeKey Destination point index.
 * @return 1 when the move result is 0 (no collision or no movement), otherwise 0.
 * @note The result is the opposite of what the name says: collisions give 0.
 */
s32 Portal_IsNodeMovementBlocked(s32 **nodeStorage, void *instance, s32 nodeKey) {
    CVector3 position;
    CollisionQuery collision;
    struct ActorInstanceHeader saved;
    s32 first_test;
    s32 result;
    s32 *table;
    void *entry;

    table = *nodeStorage;
    entry = Portal_PointRecordAt(table, nodeKey);
    position = *(CVector3 *)entry;
    position.y += *(&g_portalNodeWaitAndHeightOffset + 1);

    if ((((LevelActor *)instance)->kind == 1) && (((LevelActor *)instance)->flags & 0x300000)) {
        collision = g_portalAlternateCollisionQuery;
    } else {
        first_test = Insthdr_GetModelCollisionFlag1(instance);
        if (Insthdr_IsInactiveOrCollisionOption4(instance) == 0) {
            if (first_test != 0) {
                collision = g_portalModeCollisionQuery;
            } else {
                collision = g_portalAlternateCollisionQuery;
            }
        } else if (Insthdr_GetModelCollisionFlag8(instance) == 0) {
            collision = g_portalNoModelFlagCollisionQuery;
        } else {
            collision = g_portalDefaultCollisionQuery;
        }
    }
    collision.w[0] = 0x4000;
    saved = *(struct ActorInstanceHeader *)instance;
    result = Unicol_MoveActorWithCollision(instance, position, &collision);
    *(struct ActorInstanceHeader *)instance = saved;
    return result == 0;
}

/**
 * Looks up the search node of a navigation point.
 * @behavior Walks the graph's search node list comparing keys.
 * @param object Navigation graph.
 * @param current Point index.
 * @return The first matching node, or NULL.
 */
void *Portal_FindSearchNode(char *object, s32 current) {
    CNavData *graph = (CNavData *)object;
    NavigationSearchNode *record = graph->searchNodes.head;
    if (record != 0) {
        do {
            if (record->key == current) {
                return record;
            }
            record = record->next;
        } while (record != 0);
    }
    return 0;
}

/**
 * Discards the progress of the previous path search.
 * @behavior For every search node sets value and state to -1 and zeroes extra, cost, estimate, total, open, goal
 *    and parent; sets graph->value and graph->selected to -1. graph->result and the goal list are not changed.
 * @param graph Navigation graph to reset. graph MUST NOT be NULL.
 */
void Portal_ResetSearchState(struct CNavData_t *graph) {
    struct NavigationSearchNode *node;
    f32 blockedNodeValue;

    node = graph->searchNodes.head;
    if (node != 0) {
        blockedNodeValue = (-1.0f);
        do {
            node->value = blockedNodeValue;
            node->state = -1;
            node->extra = 0;
            node->cost = 0;
            node->estimate = 0;
            node->total = 0;
            node->open = 0;
            node->goal = 0;
            node->parent = 0;
            node = node->next;
        } while (node != 0);
    }
    graph->value = (-1.0f);
    graph->selected = -1;
}













#if defined(VERSION_US)
unsigned int k_PortalEngagementAndSearchLiteralData[1] = {
    0x5F446973,
};
#endif

#if defined(VERSION_EU_X)
unsigned int k_portalEngagementSearchOffset[1] = {
    0xC2480000,
};
#endif

#if defined(VERSION_EU)
unsigned int k_portalEngagementLoadUpperInstruction[1] = {
    0x3C04800E,
};
#endif

#if defined(VERSION_DE)
unsigned int k_portalEngagementNegativeUnit[1] = {
    0xBF800000,
};
#endif

#if defined(VERSION_US_REV1)
unsigned int g_PortalEngagementAndSearchLiteralData[1] = {
    0x3FC00000,
};
#endif

const float g_navigationObjectLinkDistanceLimits[3] = {
    -1.0f, -1.0f, 512.0f,
};

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const float g_Portal_SearchRelatedGoalPathConstantWords_de_eu_eu_x_us[2] = {
    -1.0f, -1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Portal_SearchRelatedGoalPathConstantWords_us_rev1[2] = {
    -1.0f, -1.0f,
};
#endif

const float g_Portal_FindPortalRouteConstantWords[1] = {
    1000000000.0f,
};

const float g_Portal_SearchPortalRouteConstantWords[1] = {
    1e+07f,
};
#if !(defined(VERSION_US_REV1))
const float g_Portal_EstimateGoalDistanceConstantWords_de_eu_eu_x_us[2] = {
    -1.0f, -1.0f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_Portal_EstimateGoalDistanceConstantWords_us_rev1[2] = {
    -1.0f, -1.0f,
};
#endif

const float g_Portal_SearchPathConstantWords[3] = {
    -1.0f, -1.0f, 5.12e+04f,
};

const float g_Portal_InitSearchNodeConstantWords[2] = {
    -1.0f, 15.0f,
};

const float g_Portal_IsNodeMovementBlockedConstantWords[1] = {
    61.44f,
};

const float g_Portal_UpdateAlternatingActionBurstsConstantWords[7] = {
    1.0f, 0.3f, 1.0f, 1.0f,
    0.26179942f, 1.0f, 0.52359885f,
};

const float g_Portal_UpdateCountedEffectActionConstantWords[3] = {
    1.0f, 1.0f, 94371.83f,
};

const float g_Portal_UpdateMeterGatedActionBurstConstantWords[3] = {
    41943.035f, 98.0f, 1.0f,
};

const float g_Portal_UpdateRandomActionPulseConstantWords[2] = {
    98.0f, 1.0f,
};

const float g_Portal_InitializeRandomActionSettingsConstantWords[1] = {
    1.0f,
};

const float g_Portal_GetEngagementDistanceConstantWords[2] = {
    1.0f, 0.52359885f,
};
