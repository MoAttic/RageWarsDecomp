#include "Common/ai_behaviour_types.h"
#include "Game/attack_selectweightedattackbehavior.h"
#include "Reselect/reselect.h"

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

void Attack_SelectWeightedAttackBehavior(void *brainAddress) {
    s32 selectedBehavior;
    ActorDefinitionHeader *attackDefinition =
        (ActorDefinitionHeader *)(((struct AttackBehaviorDefinitionView *) (((struct WeightedAttackSelectionBrainView *) brainAddress)->actor))->attackDefinitionAddress);
    selectedBehavior = Reselect_ChooseWeightedAttackBehavior((struct WeightSource *)&attackDefinition->flags);
    (((struct WeightedAttackSelectionBrainView *) brainAddress)->selectedBehavior) = selectedBehavior;
    Scaled_SetBehaviourState(brainAddress, selectedBehavior);
}
