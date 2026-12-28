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
/**
 * The head of a live menu block, up to the player the menu belongs to.
 * @behavior Menu callbacks MUST reach the menu entries and the owning player through this layout.
 */
typedef struct MenuPlayerContext {
    /** Index of the selected entry. @behavior Cursor code MUST keep it within the entry count. */
    s16 selected;
    /** Vertical offset of the menu. @behavior Drawing MUST add it to the entry positions. */
    s16 y;
    /** Menu kind. @behavior The menu builder MUST copy it from the definition. */
    s16 kind;
    /** Allocation handle of the block. @behavior Destroying the menu MUST release it. */
    void **allocation;
    /** First menu entry. @behavior Callbacks MUST index it within the entry count. */
    struct MenuBuildEntry *entries;
    /** Number of entries. @behavior Entry loops MUST stop at it. */
    s32 count;
    /** Definition the menu was built from. @behavior Callbacks MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The menu builder MUST set it. */
    struct MenuBuildDefinition *returnDialog;
    /** Owner of the menu. @behavior MUST be stored when the menu is created. */
    union {
        /** Player the menu belongs to. @behavior MUST be checked for null where a menu can open without a player. */
        struct Player *player;
        /** The same player as the profile mode label reads it. @behavior MUST alias player. */
        struct OwnerCMenuProfileUpdateProfileModeLabel *modeOwner;
    };
} MenuPlayerContext;



#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Items_FormatPackedGameOption(struct LayeredText *field);
#endif

extern u8 *g_packedGameOptionZeroText[];
extern u8 *g_opacityOpaqueText[];
extern const char g_fmtDecPadShort[];
#endif
