#include "Achieve/achieve_match_setup.h"
#include "Common/aiprofile.h"
#include "Common/gameplay_settings.h"


/**
 * Copies the player's enabled option flags and values into the loadout option list.
 * @param p Player whose settings record and weapon slots are read and written.
 * @behavior The loadout takes the options a present, unlocked player has enabled.
 */
void Achieve_ApplyPlayerOptionOverrides(struct Player *p) {
    int i;

    if (p->settingsRecord->locked != 1 && p->settingsRecord->enabled != 0) {
        for (i = 0; i < 22; i++) {
            if (p->settingsRecord->weapons[i] == 1) {
                p->actions[i][0] = p->settingsRecord->weapons[i];
                p->actions[i][1] = p->settingsRecord->loadoutLevels[i];
            }
        }
    }
}

/**
 * Grants the weapons listed in the level data to the player's weapon table.
 * @param player Weapon player whose weapon slots are filled from the level data.
 * @behavior The weapons the level lists become available to the player with their slot index.
 */
void Achieve_EnableLevelWeapons(WeaponPlayer *player) {
    Player *record = (Player *)player;
    Shared_PlayerSettingsRecord *status = record->settingsRecord;
    s32 i;
    u16 *entries;
    s32 id;
    s32 active;

    if (status->locked != 1 && status->enabled != 0) {
        void *table = Scene_GetBlLevelData(&g_world, g_selectedLevelId);
        i = 0;
        active = 1;
        entries = table;
        do {
            id = entries[3];
            if (id >= 1219) {
                id -= 1219;
                record->actions[id][0] = active;
                record->actions[id][1] = i;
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
