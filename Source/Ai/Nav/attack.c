#include "Common/ai_behaviour_types.h"
#include "Game/attack_selectweightedattackbehavior.h"
#include "Reselect/reselect.h"

/**
 * Reselects the close attack while in states 3 to 5, otherwise selects a weighted attack behavior, when the brain has a target.
 * @param brainAddress AI controller to update.
 * @return Always 1.
 * @behavior A computer player with a target rethinks its close attack while fighting up close, and otherwise picks one.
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
 * Chooses a weighted attack behavior from the actor's attack definition and sets it as the brain's behavior.
 * @param brainAddress AI controller whose actor definition holds the weights.
 * @behavior A computer player picks a random attack style, favoring the styles its character weights higher.
 */
void Attack_SelectWeightedAttackBehavior(void *brainAddress) {
    s32 selectedBehavior;
    ActorDefinitionHeader *attackDefinition =
        (ActorDefinitionHeader *)(((struct AttackBehaviorDefinitionView *) (((struct WeightedAttackSelectionBrainView *) brainAddress)->actor))->attackDefinitionAddress);
    selectedBehavior = Reselect_ChooseWeightedAttackBehavior((struct WeightSource *)&attackDefinition->flags);
    (((struct WeightedAttackSelectionBrainView *) brainAddress)->selectedBehavior) = selectedBehavior;
    Scaled_SetBehaviourState(brainAddress, selectedBehavior);
}
