#ifndef GAME_ATTACK_SELECTWEIGHTEDATTACKBEHAVIOR_H
#define GAME_ATTACK_SELECTWEIGHTEDATTACKBEHAVIOR_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/box_contact.h"
/**
 * Three weights of an attack choice.
 * @behavior Attack selection reads the first, second and third weight from this layout.
 */
struct WeightSource {
    char pad[0x2C];
    f32 first;
    f32 second;
    f32 third;
};
/**
 * Brain fields used to select a weighted attack.
 * @behavior Attack selection reads the actor and writes the selected behavior through this layout.
 */
struct WeightedAttackSelectionBrainView {
    void * actor;
    char pad0[0x230 - 0x0 - sizeof(void*)];
    s32 selectedBehavior;
};
/**
 * Attack behavior definition field.
 * @behavior Attack selection reads the address of the attack definition through this layout.
 */
struct AttackBehaviorDefinitionView {
    char pad0[0x18];
    s32 attackDefinitionAddress;
};
extern void Attack_SelectWeightedAttackBehavior(void *brainAddress);
#endif
