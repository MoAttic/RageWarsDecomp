#include "Common/ai_behaviour_types.h"
#include "Game/attack_selectweightedattackbehavior.h"
#include "Reselect/reselect.h"
#include "Ai/Nav/attack.h"
#include "Ai/Nav/player.h"

/**
 * Rethinks the combat style of a computer player that has a target.
 * @behavior In states 3 to 5 calls ReselectCloseAttack (changes one time in four); in other states calls
 * Attack_SelectWeightedAttackBehavior. Does nothing without a target.
 * @param brainAddress AI controller to update.
 * @return Always 1.
 */
s32 UpdateCloseAttack(void *brainAddress) {
    AiController *brain = brainAddress;
    if (brain->target != 0) {
        if ((u32)(brain->state - 3) < 3U) {
            ReselectCloseAttack(brainAddress);
            return 1;
        }
        Attack_SelectWeightedAttackBehavior(brainAddress);
        return 1;
    }
    return 1;
}

/**
 * Switches the computer player into a combat state drawn from its character's weights.
 * @behavior Calls Reselect_ChooseWeightedAttackBehavior on the definition weights, stores the result as the combat
 * state and applies it with Scaled_SetBehaviourState.
 * @param brainAddress AI controller to update.
 */
void Attack_SelectWeightedAttackBehavior(void *brainAddress) {
    s32 selectedBehavior;
    ActorDefinitionHeader *attackDefinition =
        (ActorDefinitionHeader *)(((Brain *) brainAddress)->player->definition);
    selectedBehavior = Reselect_ChooseWeightedAttackBehavior((struct WeightSource *)&attackDefinition->flags);
    (((Brain *) brainAddress)->combat) = selectedBehavior;
    Scaled_SetBehaviourState(brainAddress, selectedBehavior);
}
