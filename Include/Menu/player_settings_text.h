#ifndef MENU_PLAYER_SETTINGS_TEXT_H
#define MENU_PLAYER_SETTINGS_TEXT_H
#include "types.h"
#include "Common/textlayermetrics.h"
/**
 * A player's option record: the record an owner holds at 0x5D8, or the defaults g_playerPartnerNameFallback.
 * @behavior Holds the name text and option bytes of a player, which the settings screens show when they list the player.
 */
typedef struct PlayerOptions {
    char text[121]; /* +0x00: shown as the name when there is no owner */
    u8 option79;
    u8 option7A;
    s8 option7B;
    u8 option7C;
    u8 option7D;
    u8 option7E;
    char pad7F[0x82 - 0x7F];
    u8 flag82;
} PlayerOptions;
extern struct PlayerOptions g_playerPartnerNameFallback;
struct PlayerSettingsOwnerView;
/**
 * Partial view of a settings text holder whose owner pointer sits at offset 0x1C.
 * @behavior Lets the settings text code reach the owner whose option record it prints.
 */
typedef struct PlayerSettingsTextHolder {
    char pad[0x1C];
    struct PlayerSettingsOwnerView *owner;
} PlayerSettingsTextHolder;
struct SceneMaskLabelItem;
/**
 * Partial view of a scene mask label item with its flag word at offset 8 and its text table at 0x14.
 * @behavior Gives the scene mask label the flags that choose its text and the table it picks from.
 */
struct SceneMaskLabelItem {
    char pad0[8];
    u32 flags;
    char padC[8];
    void *table;
};

struct SceneMaskLabelItem;
typedef struct SceneMaskLabelItem SceneMaskLabelItem;

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Items_FormatPackedGameOption(struct LayeredText *field);
#endif

extern u8 *g_packedGameOptionZeroText[];
extern u8 *g_opacityOpaqueText[];
extern const char g_fmtDecPadShort[];
#endif
