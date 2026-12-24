#ifndef MENU_PAK_LOAD_H
#define MENU_PAK_LOAD_H
#include "Common/player_message_menu.h"
#include "Common/ballisticparams.h"
#include "Common/pak_profile_load.h"
#include "Common/packed_callback_symbols.h"
#include "Common/pak_menu.h"
#include "Common/shared_optionsscreen.h"
#include "Menu/built_menu.h"
struct Shared_Game;
extern struct Saved g_pakControllerRecord;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern struct Saved g_pakLoadedProfileEuropean;
extern char *g_pakProfileGameNames[], *g_pakSnapshotGameNames[], *g_pakCompanyCodes[], *g_pakLegacySnapshotGameNames[], *g_pakDefaultNoteNamesLocalized[];
extern u8 *g_localizedPakStatusHeading[];
extern struct Dialog g_pakLoadedBlockDialogEuropean, g_pakSelectedBlockDialogEuropean, g_pakLoadedProfileDialogEuropean, g_pakSelectedProfileDialogEuropean, g_pakOtherNoteDialogEuropean, g_pakLoadErrorDialogEuropean;
/**
 * Returns the game name of the profile note, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The profile note game name.
 */
static __inline__ char *rw_pak_profile_name(struct Shared_Game *settings) { return g_pakProfileGameNames[settings->language]; }
/**
 * Returns the game name of the snapshot block note, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The block note game name.
 */
static __inline__ char *rw_pak_block_name(struct Shared_Game *settings) { return g_pakSnapshotGameNames[settings->language]; }
/**
 * Returns the company code of the note, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The company code.
 */
static __inline__ char *rw_pak_company(struct Shared_Game *settings) { return g_pakCompanyCodes[settings->language]; }
/**
 * Returns the game code of the note, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The game code.
 */
static __inline__ char *rw_pak_game_code(struct Shared_Game *settings) { return g_pakLegacySnapshotGameNames[settings->language]; }
/**
 * Returns the default note name used for an invalid note, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The default note name.
 */
static __inline__ char *rw_pak_invalid_name(struct Shared_Game *settings) { return g_pakDefaultNoteNamesLocalized[settings->language]; }
/**
 * Returns the note status heading text, per language in the PAL builds.
 * @param settings Game settings record whose language index picks the text.
 * @return The note status text.
 */
static __inline__ u8 *rw_pak_note_text(struct Shared_Game *settings) { return g_localizedPakStatusHeading[settings->language]; }
/**
 * Returns the dialog shown when a block was loaded.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_loaded_block_dialog(void) { return &g_pakLoadedBlockDialogEuropean; }
/**
 * Returns the dialog shown when a block was selected.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_selected_block_dialog(void) { return &g_pakSelectedBlockDialogEuropean; }
/**
 * Returns the dialog shown when a profile was loaded.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_loaded_profile_dialog(void) { return &g_pakLoadedProfileDialogEuropean; }
/**
 * Returns the dialog shown when a profile was selected.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_selected_profile_dialog(void) { return &g_pakSelectedProfileDialogEuropean; }
/**
 * Returns the dialog shown for a note of another game.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_other_note_dialog(void) { return &g_pakOtherNoteDialogEuropean; }
/**
 * Returns the dialog shown when loading failed.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_load_error_dialog(void) { return &g_pakLoadErrorDialogEuropean; }
/**
 * Returns the loaded profile record.
 * @return Pointer to the loaded profile.
 */
static __inline__ struct Saved *rw_pak_loaded_profile(void) { return &g_pakLoadedProfileEuropean; }
#else
extern struct Saved g_pakLoadedProfile;
extern u8 *g_pakCompanyCodeFixed;
extern char *g_pakDefaultNoteNameFixed; /* default Controller Pak note name */
extern struct Dialog g_pakLoadedBlockDialog, g_pakSelectedBlockDialog, g_pakLoadedProfileDialog, g_pakSelectedProfileDialog, g_pakOtherNoteDialog, g_pakLoadErrorDialog;
/**
 * Returns the fixed game name of the profile note.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The profile note game name.
 */
static __inline__ char *rw_pak_profile_name(struct Shared_Game *settings) { return g_pakProfileGameNameFixed; }
/**
 * Returns the fixed game name of the snapshot block note.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The block note game name.
 */
static __inline__ char *rw_pak_block_name(struct Shared_Game *settings) { return g_pakSnapshotGameNameFixed; }
/**
 * Returns the fixed company code of the note.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The company code.
 */
static __inline__ char *rw_pak_company(struct Shared_Game *settings) { return (char *)g_pakCompanyCodeFixed; }
/**
 * Returns the fixed game code of the note.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The game code.
 */
static __inline__ char *rw_pak_game_code(struct Shared_Game *settings) { return g_pakLegacySnapshotGameNameFixed; }
/**
 * Returns the fixed default note name used for an invalid note.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The default note name.
 */
static __inline__ char *rw_pak_invalid_name(struct Shared_Game *settings) { return g_pakDefaultNoteNameFixed; }
/**
 * Returns the default preview type label used as note text.
 * @param settings Game settings record, unused because this version has a single fixed text.
 * @return The note text.
 */
static __inline__ u8 *rw_pak_note_text(struct Shared_Game *settings) { return g_pakDefaultPreviewTypeLabel; }
/**
 * Returns the dialog shown when a block was loaded.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_loaded_block_dialog(void) { return &g_pakLoadedBlockDialog; }
/**
 * Returns the dialog shown when a block was selected.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_selected_block_dialog(void) { return &g_pakSelectedBlockDialog; }
/**
 * Returns the dialog shown when a profile was loaded.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_loaded_profile_dialog(void) { return &g_pakLoadedProfileDialog; }
/**
 * Returns the dialog shown when a profile was selected.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_selected_profile_dialog(void) { return &g_pakSelectedProfileDialog; }
/**
 * Returns the dialog shown for a note of another game.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_other_note_dialog(void) { return &g_pakOtherNoteDialog; }
/**
 * Returns the dialog shown when loading failed.
 * @return Pointer to the dialog.
 */
static __inline__ struct Dialog *rw_pak_load_error_dialog(void) { return &g_pakLoadErrorDialog; }
/**
 * Returns the loaded profile record.
 * @return Pointer to the loaded profile.
 */
static __inline__ struct Saved *rw_pak_loaded_profile(void) { return &g_pakLoadedProfile; }
#endif
/**
 * A pak dialog with its entry table, callbacks, position and value: the definition a menu is built from.
 * @behavior The menu builder MUST create count entries from the table.
 */
typedef struct Dialog {
    /** Entry table. @behavior MUST hold count items. */
    struct EntryPakCreateMenuFromParameters *entries;
    /** Number of entries. @behavior MUST match the table. */
    s16 count;
    /** Setup callback. @behavior MAY be null. */
    void (*initialize)(struct MenuBuildState *, struct MessageList *);
    /** Teardown callback. @behavior MAY be null. */
    void (*finalize)(struct MenuBuildState *, struct MessageList *);
    /** Encoded draw callback. @behavior List dispatch MUST call it. */
    u32 drawCallback;
    /** Hold callback that may request closing. @behavior MAY be null. */
    s32 (*hold)(struct MenuBuildState *, void *);
    /** Horizontal position. @behavior The menu MUST be placed with it. */
    s16 x;
    /** Vertical position. @behavior The menu MUST be placed with it. */
    s16 y;
    /** Menu kind. @behavior MUST be copied into the menu. */
    s16 kind;
    /** Value given to the menu. @behavior MUST be copied into the menu. */
    signed int value;
} Dialog;

#endif
