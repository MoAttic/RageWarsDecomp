#include "Achieve/achieve_match_setup.h"


/**
 * Copies the player's enabled option flags and values into the loadout option list.
 * @param p Loadout selection view whose info and options are read and written.
 * @behavior The loadout takes the options a present, unlocked player has enabled.
 */
void Achieve_ApplyPlayerOptionOverrides(PlayerLoadoutSelectionView *p) {
    int i;

    if (p->info->locked != 1 && p->info->present != 0) {
        for (i = 0; i < 22; i++) {
            if (p->info->enabled[i] == 1) {
                p->options[i].flag = p->info->enabled[i];
                p->options[i].value = p->info->values[i];
            }
        }
    }
}

/**
 * Grants the weapons listed in the level data to the player's weapon table.
 * @param player Weapon player whose weapons table is filled from the level data.
 * @behavior The weapons the level lists become available to the player with their slot index.
 */
void Achieve_EnableLevelWeapons(WeaponPlayer *player) {
    WeaponStatus *status = player->status;
    s32 i;
    u16 *entries;
    s32 id;
    s32 active;

    if (status->out != 1 && status->active != 0) {
        void *table = Scene_GetBlLevelData(&g_world, g_selectedLevelId);
        i = 0;
        active = 1;
        entries = table;
        do {
            id = entries[3];
            if (id >= 1219) {
                id -= 1219;
                player->weapons[id][0] = active;
                player->weapons[id][1] = i;
            }
            i++;
            entries++;
        } while (i < 8);
    }
}


/**
 * Checks whether the current match counts, needing a lap or player limit and two shooters with 76 shots.
 * @return 1 when the match qualifies, otherwise 0.
 * @behavior A match counts only with a lap or player limit and at least two shooters who fired 76 shots.
 */
s32 Achieve_MatchQualifies(void) {
    struct Shared_Game *match;
    s32 i;
    s32 count;
    s32 result;
    Shared_PlayerSettingsRecord *slot;

    match = &g_gameSettings;
    if (match->laps <= 0 && match->players <= 0) {
        return 0;
    }
    result = 1;
    count = 0;
    for (i = 0; i < 8; i++) {
        slot = &g_gameSettings.playerSettings[i];
        if (slot->enabled == 1 && slot->locked != slot->enabled && g_playerCountedShots[i] >= 76) {
            count++;
        }
    }
    if (count < 2) {
        result = 0;
    }
    return result;
}
