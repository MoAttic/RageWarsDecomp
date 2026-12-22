#ifndef MENU_ITEMS_OPTION_H
#define MENU_ITEMS_OPTION_H
#include "types.h"
#include "Common/runtime_declarations.h"
struct MenuBuildEntry;
struct MenuOptionLabel;
extern s32 Option_UpdateOptionInvincibilityItem(TextBoundsText *optionItem);
extern s32 Option_ToggleOptionInfiniteLives(void);
extern s32 Option_UpdateOptionInfiniteLivesItem(TextBoundsText *item);
extern s32 Option_RefreshOptionInfiniteLivesItem(struct MenuOptionLabel *optionItem);
extern s32 Option_ToggleOptionAllWeapons(void);
extern s32 Option_UpdateOptionAllWeaponsItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionUnlimitedAmmo(void);
extern s32 Option_UpdateOptionUnlimitedAmmoItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionAllSpecialObjects(void);
extern s32 Option_UpdateOptionAllSpecialObjectsItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionBigHeadMode(void);
extern s32 Option_UpdateOptionBigHeadModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionTinyMode(void);
extern s32 Option_UpdateOptionTinyModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionStickMode(void);
extern s32 Option_UpdateOptionStickModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionBigHandsFeetMode(void);
extern s32 Option_UpdateOptionBigHandsFeetModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionPenAndInkMode(void);
extern s32 Option_UpdateOptionPenAndInkModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionGouraudMode(void);
extern s32 Option_UpdateOptionGouraudModeItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionJuansCheat(void);
extern s32 Option_UpdateOptionJuansCheatItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionZachAttackCheat(void);
extern s32 Option_UpdateOptionZachAttackCheatItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionAllMap(void);
extern s32 Option_UpdateOptionAllMapItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionBlackout(void);
extern s32 Option_UpdateOptionBlackoutItem(struct MenuBuildEntry *item);
extern s32 Option_ToggleOptionFrootyStripes(void);
extern s32 Option_UpdateOptionFrootyStripesItem(struct MenuBuildEntry *item);
#endif
