#ifndef ACHIEVE_ACHIEVE_MATCH_SETUP_H
#define ACHIEVE_ACHIEVE_MATCH_SETUP_H
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"
#include "Common/characterselectionroot.h"
#include "Common/weapon_unlock_presets.h"
#include "Weapons/player_inventory.h"
extern s32 Achieve_MatchQualifies(void);
struct Player;
void Achieve_ApplyPlayerOptionOverrides(struct Player *p);
struct WeaponPlayer;
void Achieve_EnableLevelWeapons(struct WeaponPlayer *player);

extern void Achieve_OpenResultsFrontend(void);

extern void CPlayerPreview_ResetSelectionMessageState(void);
#endif
