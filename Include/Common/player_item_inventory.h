#ifndef COMMON_PLAYER_ITEM_INVENTORY_H
#define COMMON_PLAYER_ITEM_INVENTORY_H
#include "types.h"
#include "Menu/built_menu.h"
#include "Common/aiprofile.h"
#include "Frontend/player_menu_records.h"
typedef struct Flagged Flagged;

struct HolderMultiIsPlayerItemAvailable;

struct Flagged;
/**
 * The third entry of a built menu, counted from its first entry.
 * @behavior Availability updates MUST set or clear the enabled bit of that entry.
 */
struct Flagged {
    /** The two entries before the one updated. @behavior MUST NOT be changed by availability updates. */
    MenuBuildEntry previousEntries[2];
    /** Index of the entry. @behavior MUST match its place in the menu. */
    s32 index;
    /** Entry type. @behavior MUST select the entry handlers. */
    s16 type;
    /** Halfword no code reads. @behavior Readers MUST NOT depend on it. */
    u16 unusedAfterType;
    /** Entry state flags. @behavior Bit 0x01000000 MUST be clear while the choice is greyed out. */
    u32 flags;
};
struct Flagged;
struct MultiplayerAvailabilityItem;

struct ControllerPakDialogContext;

struct ControllerPakDialogContext;

struct MultiplayerAvailabilityItem;

struct Shared_PakMenu;

extern const f32 g_playerItemAlphaScale[2];
extern const f32 g_playerItemDisabledAlphaScale;

extern const char g_debugVariableValueFormat[];
extern char g_debugVariableNamedFormat[];
extern const char g_debugVariableUnnamedFormat[];
extern char g_debugVariableValueBuffer[];
extern char g_debugVariableLabelBuffer[];
#endif
