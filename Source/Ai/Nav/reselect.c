#include "Common/self.h"
#include "Common/actorrec.h"
#include "Game/attack_selectweightedattackbehavior.h"
#include "Reselect/reselect.h"
#include "Ai/Nav/player.h"

/**
 * Now and then changes which combat style the computer player is using.
 * @behavior With one chance in four, picks state 3, 4 or 5 from the character's weights, stores it as the combat
 * state and switches to it with Scaled_SetBehaviourState.
 * @param brainAddress AI controller to update.
 */
void ReselectCloseAttack(void *brainAddress) {
    Brain *brain = brainAddress;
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
 * Draws one of the three combat behavior states according to a character's weights.
 * @behavior Draws from 1 to the sum of the weights using Graphu64_NextRandom. Writes nothing else.
 * @param weights Three weights, truncated to integers: first for state 5, second for 4, third for 3.
 * @return 3, 4 or 5; 3 when the weights sum to zero.
 */
s32 Reselect_ChooseWeightedAttackBehavior(WeightSource *weights) {
    s32 first;
    s32 second;
    s32 third;
    s32 first_end;
    s32 second_end;
    s32 total;
    s32 value;

    first = (s32)weights->intelligence.closeAttackComfort;
    second = (s32)weights->intelligence.mediumAttackComfort;
    third = (s32)weights->intelligence.farAttackComfort;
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
