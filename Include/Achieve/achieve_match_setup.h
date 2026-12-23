#ifndef ACHIEVE_ACHIEVE_MATCH_SETUP_H
#define ACHIEVE_ACHIEVE_MATCH_SETUP_H
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"
#include "Common/characterselectionroot.h"
#include "Common/weapon_unlock_presets.h"
/**
 * Player loadout selection fields.
 * @behavior Loadout code reads the player's info record and writes the 22 option flags and values through this layout.
 */
struct PlayerLoadoutSelectionView {
    char pad[0x5D8];
    struct PlayerLoadoutInfo *info;
    char pad5DC[0x26];
    struct {
        unsigned char flag;
        unsigned char value;
    } options[22];
};
#include "Weapons/player_inventory.h"
extern s32 Achieve_MatchQualifies(void);
struct PlayerLoadoutSelectionView;
void Achieve_ApplyPlayerOptionOverrides(struct PlayerLoadoutSelectionView *p);
struct WeaponPlayer;
void Achieve_EnableLevelWeapons(struct WeaponPlayer *player);

extern void Achieve_OpenResultsFrontend(void);

extern void CPlayerPreview_ResetSelectionMessageState(void);
#endif
