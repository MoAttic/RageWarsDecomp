#ifndef MENU_PLAYER_SETTINGS_TEXT_H
#define MENU_PLAYER_SETTINGS_TEXT_H
#include "types.h"
#include "Common/textlayermetrics.h"
#include "Menu/built_menu.h"
struct Player;
struct OwnerCMenuProfileUpdateProfileModeLabel;
/**
 * A player's option record as the settings screens edit it: the record an owner holds at 0x5D8, or the defaults g_playerPartnerNameFallback.
 * @behavior Settings rows MUST edit this record through the player of the menu, or the fallback record when there is none.
 */
typedef struct PlayerOptions {
    /** Head of the record, shown as the name when there is no owner. @behavior Name lookups MUST return its address. */
    char text[121];
    /** Horizontal stick sensitivity. @behavior Its row MUST adjust it from controller input. */
    u8 horizAnalog;
    /** Vertical stick sensitivity. @behavior Its row MUST adjust it from controller input. */
    u8 vertAnalog;
    /** Control type: 0 expert, 1 arcade. @behavior Its row MUST keep it at 0 or 1. */
    s8 controlType;
    /** Control side: 0 right, 1 left. @behavior Its row MUST keep it at 0 or 1. */
    u8 controlSide;
    /** Look spring: 0 off, 1 on. @behavior Its row MUST keep it at 0 or 1. */
    u8 lookSpring;
    /** Auto aim: 0 off, 1 on. @behavior Its row MUST keep it at 0 or 1. */
    u8 autoAim;
    /** Controller index of the player. @behavior Settings rows MUST NOT change it. */
    s8 controller;
    /** Character of the player. @behavior Settings rows MUST NOT change it. */
    s8 character;
    /** Costume of the character. @behavior Settings rows MUST NOT change it. */
    s8 characterSkin;
    /** Quick weapon selection mode. @behavior Its row MUST toggle it. */
    u8 weaponSelect;
} PlayerOptions;
extern struct PlayerOptions g_playerPartnerNameFallback;
struct Player;



#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Items_FormatPackedGameOption(struct MenuBuildEntry *field);
#endif

extern u8 *g_packedGameOptionZeroText[];
extern u8 *g_opacityOpaqueText[];
extern const char g_fmtDecPadShort[];
#endif
