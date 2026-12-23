#ifndef COMMON_PLAYER_ITEM_INVENTORY_H
#define COMMON_PLAYER_ITEM_INVENTORY_H
#include "types.h"
#include "Common/aiprofile.h"
#include "Frontend/player_menu_records.h"


struct PlayerItemInventoryView;
/**
 * @behavior Overlays a player record to expose the item availability flags and the two item counters stored at offset 0x644.
 */
struct PlayerItemInventoryView {
    char pad[0x644];
    u8 flags[9];
    u8 count64D;
    u8 count64E;
};

struct HolderMultiIsPlayerItemAvailable;
struct PlayerItemInventoryView;

struct Flagged;
/**
 * @behavior Overlays an object record to expose the 32 bit flag word at offset 0x58.
 */
struct Flagged {
    u8 pad0[0x58];
    u32 flags;
};
struct Flagged;
struct MultiplayerAvailabilityItem;


struct ItemDef;
/**
 * @behavior Overlays an item definition to expose its type and index halfwords at offset 0x20.
 */
struct ItemDef {
    char pad[0x20];
    s16 type;
    s16 index;
};

struct ItemDef;
struct MultiplayerItemAvailabilityView;


struct ControllerPakDialogContext;
typedef struct ControllerPakDialogContext ControllerPakDialogContext;


struct PlayerFrontendCountOpenPlayerSlots;

struct ControllerPortView;

struct ControllerPakDialogContext;

struct MultiplayerAvailabilityItem;
typedef struct MultiplayerAvailabilityItem MultiplayerAvailabilityItem;


struct Shared_PakMenu;




extern const f32 g_playerItemAlphaScale[2];
extern const f32 g_playerItemDisabledAlphaScale;

extern const char g_debugVariableValueFormat[];
extern char g_debugVariableNamedFormat[];
extern const char g_debugVariableUnnamedFormat[];
extern char g_debugVariableValueBuffer[];
extern char g_debugVariableLabelBuffer[];
#endif
