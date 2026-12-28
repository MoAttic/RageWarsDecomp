#ifndef COMMON_GAMEPLAY_TRANSITION_H
#define COMMON_GAMEPLAY_TRANSITION_H
#include "types.h"
#include "Common/pickup_entry_tables.h"
#include "onscrn.h"
#include "Common/hud_effects.h"

#include "Common/sharedplayer.h"
#include "Common/level_actor.h"

struct AmmoBundleDefinition;
struct Shared_PickupAmmoDefinition;
/* Player-transition records from origin/legacy shared headers. */

#include "Common/aiprofile.h"

#include "Common/player_settings.h"
#include "MenuChoice/frontend_initplaymodemenu.h"
#include "Ai/Player/player_resetplayerforround.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Ovlgame/ovlgame_initializeplayerpool.h"


typedef struct Shared_GlobalPlayers Shared_GlobalPlayers;
/**
 * The header of the global player list.
 * @behavior Global player list header holding the player array pointer, the player count, controller bytes and the effects byte.
 */
struct Shared_GlobalPlayers {
    u32 pad0;
    char *players; /**< First player record. */
    s32 count; /**< Number of players. */
    char controller[20]; /**< Controller bytes. */
    char effects; /**< Effects byte. */
};

typedef struct Shared_PickupAmmoDefinition Shared_PickupAmmoDefinition;
/**
 * One ammo pickup.
 * @behavior Ammo pickup definition holding a lookup id, the label slot naming the item, a message id, three ammo drop amounts and the apply entry.
 */
struct Shared_PickupAmmoDefinition {
    void **labelSlot; /**< Entry of g_pickupLabelDirectory naming the ammo item. */
    s16 id; /**< Lookup key. */
    s16 sharedMessageId; /**< Message shown on pickup. */
    s16 unusedAfterMessageId[2];
    s16 firstAmmoDrop; /**< First ammo drop amount. */
    s16 secondAmmoDrop; /**< Second ammo drop amount. */
    s16 thirdAmmoDrop; /**< Third ammo drop amount. */
    s16 unusedAfterAmmoDrops;
    void *applyEntry; /**< Apply entry of the pickup. */
};
extern struct Shared_PickupAmmoDefinition g_pickupAmmoDefinitions[16]; /* item records, looked up by id */

typedef struct Shared_HeightBonuses Shared_HeightBonuses;
/**
 * The height bonuses of a spawn.
 * @behavior Height bonus pair holding the spawn height and the projectile height.
 */
struct Shared_HeightBonuses {
    f32 spawn; /**< Height added at spawn. */
    f32 projectile; /**< Height added to projectiles. */
};
#endif
