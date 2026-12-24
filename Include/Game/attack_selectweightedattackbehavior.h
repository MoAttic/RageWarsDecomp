#ifndef GAME_ATTACK_SELECTWEIGHTEDATTACKBEHAVIOR_H
#define GAME_ATTACK_SELECTWEIGHTEDATTACKBEHAVIOR_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/box_contact.h"
#include "Ai/player_updateplayercamera.h"
typedef struct WeightSource WeightSource;
/**
 * The character intelligence read to choose an attack.
 * @behavior Attack selection weighs the close, medium and far attack comfort of the character.
 */
struct WeightSource {
    PlayerIntelligence intelligence; /**< Intelligence block of the character definition. */
};
extern void Attack_SelectWeightedAttackBehavior(void *brainAddress);
#endif
