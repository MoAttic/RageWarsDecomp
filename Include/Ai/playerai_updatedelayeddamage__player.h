#ifndef AI_PLAYERAI_UPDATEDELAYEDDAMAGE__PLAYER_H
#define AI_PLAYERAI_UPDATEDELAYEDDAMAGE__PLAYER_H
#include "types.h"
#include "Common/small_records.h"

struct Slot;
/**
 * One damage packet slot of twenty four bytes.
 * @behavior A delayed hit waits in a slot until its timer ends and then lands on the player.
 */
struct Slot {
    char data[24];
};
typedef struct Slot Slot;

#include "types.h"
extern void Playerai_UpdateDelayedDamage(void *);

#endif
