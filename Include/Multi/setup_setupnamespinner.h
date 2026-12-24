#ifndef MULTI_SETUP_SETUPNAMESPINNER_H
#define MULTI_SETUP_SETUPNAMESPINNER_H
#include "Common/pak_enter_player_options.h"
#include "Common/aiprofile.h"
typedef struct NameEditMenuContext NameEditMenuContext;
typedef struct NameSpinnerEntry NameSpinnerEntry;
typedef struct StyleMultiDrawNameCursor StyleMultiDrawNameCursor;
typedef struct PlayerOptionsEntry PlayerOptionsEntry;
typedef struct NameSpinnerMenu NameSpinnerMenu;
struct NameSlotModel;
struct NameSpinnerEntry;
struct NameSpinnerMenu;
struct Player;
/**
 * Name-slot model a spinner menu points at: four 0x28-byte part records from +0x30, each with display flags at +0 (0x1800000 marks the highlighted slot).
 * @behavior The name spinner marks the highlighted part of the model with the flags of this record.
 */
typedef struct NameSlotPart {
    u32 flags;
    char pad4[0x24];
} NameSlotPart;
/**
 * Name slot model with four parts.
 * @behavior The name spinner reads the four part records that follow the model header.
 */
typedef struct NameSlotModel {
    char pad0[0x30];
    NameSlotPart part[4];
} NameSlotModel;
/**
 * Name spinner menu fields.
 * @behavior The name spinner reads the menu state, model, player id and input through this layout.
 */
struct NameSpinnerMenu {
    s16 state;
    char pad2[0xA];
    struct NameSlotModel *model;
    char pad10[0xC];
    s32 id;
    s32 input;
};
/**
 * Player options entry fields.
 * @behavior The options menu reads the state and the actor of the entry through this layout.
 */
struct PlayerOptionsEntry {
    s16 state;
    char pad2[0xA];
    struct ActorPakEnterPlayerOptions *actor;
};
/**
 * Style fields used to draw the name cursor.
 * @behavior The cursor drawing reads the player id, alpha and fade through this layout.
 */
struct StyleMultiDrawNameCursor {
    char pad0[0x1C];
    s32 id;
    char pad20[0x10];
    f32 alpha;
    f32 fade;
};
/**
 * Name entry state of one player.
 * @behavior The name entry keeps the cursor value, blink timer, character count and text of the name in this record.
 */
struct NameSpinnerEntry {
    s32 value;
    f32 timer;
    s32 count;
    u8 text[12];
};
/**
 * Name edit menu context.
 * @behavior The name editor reaches the player that owns the profile through this layout.
 */
struct NameEditMenuContext {
    char pad[0x1C];
    struct Player *profileOwner;
};
/* The eight name entry states: cursor position, blink timer, character count and the text being typed. */
extern struct NameSpinnerEntry g_multiplayerNameEntryStates[8];
extern void Setup_SetupNameSpinner(struct NameSpinnerMenu *menu);
#endif
