#include "Common/self.h"
#include "Common/actorrec.h"
#include "Game/attack_selectweightedattackbehavior.h"
#include "Reselect/reselect.h"

/**
 * Reconsiders the close attack on one in four calls by choosing a new weighted behavior.
 * @param brainAddress AI controller whose attack behavior may change.
 * @behavior About one call in four switches the computer player to a new close attack style.
 */
void ReselectCloseAttack(void *brainAddress) {
    CloseAttackBrain *brain = brainAddress;
    WeightSource *weights;
    s32 selectedState;
    if (Graphu64_NextRandom() % 4 == 1) {
        weights = (WeightSource *)(&((ActorDefinitionHeader *)((Player *)brain->player)->definition)->flags);
        selectedState = Reselect_ChooseWeightedAttackBehavior(weights);
        brain->combat = selectedState;
        Scaled_SetBehaviourState(brainAddress, selectedState);
    }
}

/**
 * Picks behavior 3, 4 or 5 at random by the three attack weights.
 * @param weights Weight source holding the three weights.
 * @return The chosen behavior, 3 when the weights sum to zero.
 * @behavior The caller gets one of three attack styles, chosen at random with odds that follow the weights.
 */
s32 Reselect_ChooseWeightedAttackBehavior(WeightSource *weights) {
    s32 first;
    s32 second;
    s32 third;
    s32 first_end;
    s32 second_end;
    s32 total;
    s32 value;

    first = (s32)weights->first;
    second = (s32)weights->second;
    third = (s32)weights->third;
    first_end = 0;
    if (first > 0) {
        first_end = first;
    }
    second_end = 0;
    if (second > 0) {
        second_end = first_end + second;
    }
    total = first + second + third;
    if (total == 0) {
        return 3;
    }
    value = (Graphu64_NextRandom() % total) + 1;
    if (first_end < value) {
        if (second_end >= value) {
            return 4;
        }
        return 3;
    }
    return 5;
}
