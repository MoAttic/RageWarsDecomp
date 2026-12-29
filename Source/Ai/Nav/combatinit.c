#include "Common/self.h"
#include "Ai/Nav/player.h"

#if defined(VERSION_DE)

/**
 * Enter routine of the pursuit state (DE build).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe
 * pattern (0 or 1).
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitPursuitStrafe(CloseAttackActor *actor) {
    Brain *brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    brain->state = 0;
    Scaled_ResetBehaviorState(brain);
    brain->timer = Graphu64_NextRandom() % 4 + 12;
    brain->pattern = Graphu64_NextRandom() % 2;
}
#endif

#if defined(VERSION_DE)
/**
 * Enter routine of ranged combat (DE build).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, rolls timer (12 to 15), pattern (0 or 1) and
 * squared preferred distance (360000 to 609999), sets fireTimer to -1 and clears frames and visible.
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitRangedCombat(CloseAttackActor *actor) {
    Brain *brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    brain->state = 0;
    Scaled_ResetBehaviorState(brain);
    brain->timer = Graphu64_NextRandom() % 4 + 12;
    brain->pattern = Graphu64_NextRandom() % 2;
    brain->distance = Graphu64_NextRandom() % 250000 + 360000;
    brain->fireTimer = -1;
    brain->frames = 0;
    brain->visible = 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Enter routine of close combat (DE build).
 * @behavior Zeroes the handler index, rolls timer (2 to 5), pattern (0 or 1) and squared preferred distance (10000
 * to 42399), calls Scaled_ResetBehaviorState, clears frames and visible and sets fireTimer to -1.
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitCloseCombat(CloseAttackActor *actor) {
    Brain *brain = (Brain *)actor->record.actorParts[0].linkedPlayer->controller;
    brain->state = 0;
    brain->timer = Graphu64_NextRandom() % 4 + 2;
    brain->pattern = Graphu64_NextRandom() % 2;
    brain->distance = Graphu64_NextRandom() % 32400 + 10000;
    Scaled_ResetBehaviorState(brain);
    brain->frames = 0;
    brain->visible = 0;
    brain->fireTimer = -1;
}
#endif

#if defined(VERSION_DE)
/**
 * Enter routine of the visible target pursuit state (DE build).
 * @behavior Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe
 * pattern (0 or 1).
 * @param actor Player whose AI controller is reset.
 */
void Nav_InitVisiblePursuit(CloseAttackActor *actor) {
    CloseAttackActor *level1 = (CloseAttackActor *)actor->record.actorParts[0].linkedPlayer;
    Brain *inner = (Brain *)level1->record.controller;
    s32 r1, r2;

    inner->state = 0;
    Scaled_ResetBehaviorState(inner);

    r1 = Graphu64_NextRandom();
    inner->timer = r1 % 4 + 12;

    r2 = Graphu64_NextRandom();
    inner->pattern = r2 % 2;
}
#endif
