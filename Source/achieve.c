#include "../Sdk/Include/LIBC.H"
#include "Achieve/preset_and_weapon_unlock_views.h"
#include "Common/playerprofiles.h"
#include "World/playerprofile.h"
#include "Engine/defs.h"
#include "Menu/event.h"
#include "Achieve/achieve.h"

/* Upgrades the thirteen weapon levels of player record g_localPlayerProfiles[index] from the number of its 50
   achievement flags Defs_TestBit reports set: every two achievements from 2 raise one more weapon
   to level 2 and, from 28, one more of twelve to level 3, in a fixed weapon order. */
/**
 * Counts the achievements a player has earned.
 * @param index Player profile index.
 * @return Number of set flags among the 50 achievements.
 */
static inline s32 Achieve_CountPlayerAchievements(s32 index) {
    s32 count;
    s32 i;

    count = 0;
    i = 0;
    do {
        if (Defs_TestBit(g_localPlayerProfiles[index].achievementFlags, i) == 1) {
            count++;
        }
        i++;
    } while (i < 50);
    return count;
}


/* Counts the enabled entries in a fifty-entry player table. */

/* Marks available inventory entries with their slot indices. */
/**
 * Marks the character completion achievement of the current arena for a player and reports which one was newly earned.
 * @param p Index of the player whose profile is updated.
 * @return The achievement index newly set, or -1 when nothing was earned.
 * @behavior After a human win in mode 1 on stage 35 or later, the player's character slot sets its own completion flag once, and the three combo flags set when their three member flags are all held.
 */
s32 Achieve_AwardCharacterCompletionUnlock(s32 p) {
    Profile *record;
    Shared_Game *settings;
    s32 given;

    record = &g_localPlayerProfiles[p];
    settings = &g_gameSettings;
    given = -1;
    if (settings->controllerMode == 1 && settings->counters.humanWon == 1 && g_selectedLevelId >= 35) {
        switch (settings->playerSettings[p].character) {
        case 0:
            if (Player_TestAchievementFlag7(record, 17) == 0) {
                Player_SetAchievementFlag7(record, 17);
                given = 17;
            }
            break;
        case 1:
            if (Player_TestAchievementFlag7(record, 6) == 0) {
                Player_SetAchievementFlag7(record, 6);
                given = 6;
            }
            break;
        case 2:
            if (Player_TestAchievementFlag7(record, 3) == 0) {
                Player_SetAchievementFlag7(record, 3);
                given = 3;
            }
            break;
        case 3:
            if (Player_TestAchievementFlag7(record, 4) == 0) {
                Player_SetAchievementFlag7(record, 4);
                given = 4;
            }
            break;
        case 4:
            if (Player_TestAchievementFlag7(record, 14) == 0) {
                Player_SetAchievementFlag7(record, 14);
            }
            break;
        case 5:
            if (Player_TestAchievementFlag7(record, 1) == 0) {
                Player_SetAchievementFlag7(record, 1);
                given = 1;
            }
            break;
        case 6:
            if (Player_TestAchievementFlag7(record, 18) == 0) {
                Player_SetAchievementFlag7(record, 18);
                given = 18;
            }
            break;
        case 7:
            if (Player_TestAchievementFlag7(record, 8) == 0) {
                Player_SetAchievementFlag7(record, 8);
                given = 8;
            }
            break;
        case 8:
            if (Player_TestAchievementFlag7(record, 9) == 0) {
                Player_SetAchievementFlag7(record, 9);
                given = 9;
            }
            break;
        case 9:
            if (Player_TestAchievementFlag7(record, 10) == 0) {
                Player_SetAchievementFlag7(record, 10);
                given = 10;
            }
            break;
        case 17:
            if (Player_TestAchievementFlag7(record, 2) == 0) {
                Player_SetAchievementFlag7(record, 2);
                given = 2;
            }
            break;
        case 18:
            break;
        }
        if (Player_TestAchievementFlag7(record, 17) == 1 && Player_TestAchievementFlag7(record, 1) == 1 &&
            Player_TestAchievementFlag7(record, 8) == 1 && Player_TestAchievementFlag7(record, 11) == 0) {
            Player_SetAchievementFlag7(record, 11);
        }
        if (Player_TestAchievementFlag7(record, 2) == 1 && Player_TestAchievementFlag7(record, 6) == 1 &&
            Player_TestAchievementFlag7(record, 9) == 1 && Player_TestAchievementFlag7(record, 12) == 0) {
            Player_SetAchievementFlag7(record, 12);
        }
        if (Player_TestAchievementFlag7(record, 3) == 1 && Player_TestAchievementFlag7(record, 18) == 1 &&
            Player_TestAchievementFlag7(record, 10) == 1 && Player_TestAchievementFlag7(record, 13) == 0) {
            Player_SetAchievementFlag7(record, 13);
        }
    }
    return given;
}

/**
 * Raises the weapon tier flags of a player profile from the number of achievements it holds.
 * @param index Index of the local player profile.
 * @behavior Every two achievements raise one more weapon to tier 2, and from 28 achievements the same weapons rise to tier 3 in the same order.
 */
void Achieve_UpdateUnlockTiers(s32 index) {
    Profile *record;
    s32 count;

    record = &g_localPlayerProfiles[index];
    count = Achieve_CountPlayerAchievements(index);
    if (count >= 2) {
        record->achievementFlags[13] = 2;
    }
    if (count >= 4) {
        record->achievementFlags[18] = 2;
    }
    if (count >= 6) {
        record->achievementFlags[14] = 2;
    }
    if (count >= 8) {
        record->achievementFlags[22] = 2;
    }
    if (count >= 10) {
        record->achievementFlags[15] = 2;
    }
    if (count >= 12) {
        record->achievementFlags[16] = 2;
    }
    if (count >= 14) {
        record->achievementFlags[23] = 2;
    }
    if (count >= 16) {
        record->achievementFlags[19] = 2;
    }
    if (count >= 18) {
        record->achievementFlags[30] = 2;
    }
    if (count >= 20) {
        record->achievementFlags[20] = 2;
    }
    if (count >= 22) {
        record->achievementFlags[17] = 2;
    }
    if (count >= 24) {
        record->achievementFlags[21] = 2;
    }
    if (count >= 26) {
        record->achievementFlags[31] = 2;
    }
    if (count >= 28) {
        record->achievementFlags[13] = 3;
    }
    if (count >= 30) {
        record->achievementFlags[18] = 3;
    }
    if (count >= 32) {
        record->achievementFlags[14] = 3;
    }
    if (count >= 34) {
        record->achievementFlags[22] = 3;
    }
    if (count >= 36) {
        record->achievementFlags[15] = 3;
    }
    if (count >= 38) {
        record->achievementFlags[16] = 3;
    }
    if (count >= 40) {
        record->achievementFlags[23] = 3;
    }
    if (count >= 42) {
        record->achievementFlags[30] = 3;
    }
    if (count >= 44) {
        record->achievementFlags[20] = 3;
    }
    if (count >= 46) {
        record->achievementFlags[17] = 3;
    }
    if (count >= 48) {
        record->achievementFlags[21] = 3;
    }
    if (count >= 50) {
        record->achievementFlags[31] = 3;
    }
}

/**
 * Copies one preset out of the level's preset table into a shared buffer.
 * @param key Level data key of the preset table.
 * @param row Row of the table.
 * @param column Preset column inside the row.
 * @return The shared copy of the preset, or 0 when the level has no preset table.
 * @behavior A caller gets a stable copy of the chosen preset, or nothing when the table is missing.
 */
Preset *Achieve_CopyPreset(s32 key, s32 row, s32 column) {
    PresetTable *table;

    table = (PresetTable *)Scene_GetBlLevelData(&g_world, key);
    if (table == 0) {
        return 0;
    }
    Libc_CopyBytes(&g_achievementPresetCopy, &table->rows[row].presets[column], sizeof(Preset));
    return &g_achievementPresetCopy;
}

/**
 * Records the selected level as played in the profile table of the current game mode.
 * @param slot Index of the profile slot.
 * @behavior The selected level's played bit is set for this profile under the current mode, and an unknown mode records nothing.
 */
void Achieve_MarkLevelPlayed(s32 slot) {
    switch (g_gameSettings.controllerMode) {
    case 1:
        Defs_SetBitValue(&g_profileModePlayedLevels[0][slot * 400], g_selectedLevelId, 1);
        return;
    case 2:
        Defs_SetBitValue(&g_profileModePlayedLevels[1][slot * 400], g_selectedLevelId, 1);
        return;
    case 3:
        Defs_SetBitValue(&g_profileModePlayedLevels[2][slot * 400], g_selectedLevelId, 1);
        return;
    case 4:
        Defs_SetBitValue(&g_profileModePlayedLevels[3][slot * 400], g_selectedLevelId, 1);
        return;
    }
}

/**
 * Awards the milestone of the current stage once per profile.
 * @param profileIndex Index of the profile slot.
 * @return 5052 when the milestone was newly completed, otherwise -1.
 * @behavior Stages 4, 9, 22 and 35 each own one milestone bit, and the first completion of one sets it and reports the award.
 */
s32 Achieve_AwardMilestoneCompletion(s32 profileIndex) {
    s32 result;
    s32 track;
    u8 *slot;

    result = -1;
    switch (g_selectedLevelId) {
    case 4:
        track = 0;
        break;
    case 9:
        track = 1;
        break;
    case 22:
        track = 2;
        break;
    case 35:
        track = 3;
        break;
    default:
        track = -1;
        break;
    }
    if (track != -1) {
        slot = &g_profileMilestoneCompletionBits[profileIndex * 400];
        if (Defs_TestBit(slot, track) == 0) {
            result = 5052;
            Defs_SetBitValue(slot, track, 1);
        }
    }
    return result;
}

/**
 * Awards the all milestones achievement when a player holds every track flag.
 * @param player Index of the player.
 * @param award Receives 49 when the achievement was newly granted.
 * @behavior An enabled, unlocked player who has all four track flags and no achievement 49 yet gets it set and reported.
 */
void Achieve_AwardAllMilestoneAchievement(s32 player, s32 *award) {
    Shared_PlayerSettingsRecord *record;
    s32 all;
    s32 i;

    record = &g_playerSettings[player];
    all = 1;
    if (record->enabled == 1 && record->locked == 0) {
        if (Defs_TestBit(g_localPlayerProfiles[player].achievementFlags, 49) == 0) {
            for (i = 0; i < 4; i++) {
                if (all != 1) {
                    return;
                }
                if (Defs_TestBit(&g_localPlayerProfiles[player].trackFlags, i) == 0) {
                    all = 0;
                }
            }
            if (all == 1) {
                Defs_SetBitValue(g_localPlayerProfiles[player].achievementFlags, 49, 1);
                *award = 49;
            }
        }
    }
}

/**
 * Counts the achievements a profile has earned.
 * @param index Index of the profile.
 * @return The number of set unlock flags among the fifty.
 * @behavior The result is how many of the fifty unlock flags of the profile are set.
 */
s32 Achieve_CountEarnedAchievements(s32 index) {
    s32 slot;
    s32 count;
    count = 0;
    slot = 0;
    do {
        if (Defs_TestBit(&g_profileUnlockFlagBase[index], slot) == 1) {
            count += 1;
        }
        slot += 1;
    } while (slot < 50);
    return count;
}

/**
 * Marks which of the player's weapon slots the profile has unlocked.
 * @param player Player view with its profile and model.
 * @behavior Each of the eight model slots that holds an unlockable weapon the profile has the flag for is marked available with its slot index, unless the profile is locked.
 */
void Achieve_ApplyProfileWeaponUnlocks(struct Player *player) {
    s32 item;
    s32 unlockAvailable;
    s32 i;
    struct Shared_PlayerSettingsRecord *profile;
    struct Character *model;
    s32 profileByteOffset;
    profile = player->settingsRecord;
    if (profile->locked != 1) {
        i = 0;
        if (profile->enabled != 0) {
            model = (struct Character *)player->definition;
            profileByteOffset = (s8)profile->slot * 400;
                        do {
                item = model->loadout[i];
                if (item >= 1219) {
                    item = item - 1219;
                    unlockAvailable = Player_HasProfileUnlockFlag(profileByteOffset + g_localPlayerProfiles->name, item);
                    if (unlockAvailable == 1) {
                        player->weaponSlots[item].owned = unlockAvailable;
                        player->weaponSlots[item].action = i;
                    }
                }
                i += 1;
            } while (i < 8);
        }
    }
}

#if defined(VERSION_EU)
unsigned int k_achieveFragment[1] = {
    0x00600061,
};
#endif

#if defined(VERSION_DE)
void *k_achieveFragment[1] = {
    (void *)(g_Frontend_DispatchPlayModeEventAddress + 10088),
};
#endif
