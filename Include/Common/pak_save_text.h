#ifndef COMMON_PAK_SAVE_TEXT_H
#define COMMON_PAK_SAVE_TEXT_H
#include "Menu/built_menu.h"
#include "Common/player_message_menu.h"
#include "Common/note_state.h"
#include "Common/runtime_declarations.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Common/shared_gameslot.h"
struct PakNoteHeader;
struct Shared_Game;
/* Localized Controller Pak note metadata and result dialog resources. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern char *g_pakProfileGameNames[], *g_pakSnapshotGameNames[], *g_pakLegacySnapshotGameNames[];
extern struct MenuBuildDefinition g_pakNoSpaceDialogEu[], g_pakSaveSuccessDialogEu[], g_pakSaveErrorDialogEu[];
/**
 * Returns the game name of the profile note, per language in the PAL builds.
 * @return The note game name.
 */
static __inline__ char *rw_pak_save_name(void) { return g_pakProfileGameNames[g_gameSettings.language]; }
/**
 * Returns the game settings record used to index the note titles.
 * @return Pointer to the global game settings.
 */
static __inline__ struct Shared_Game *rw_pak_settings(void) { return &g_gameSettings; }
#define RW_PAK_RECORD_TITLE (g_pakProfileGameNames[rw_pak_settings()->language])
#define RW_PAK_SNAPSHOT_TITLE (g_pakSnapshotGameNames[rw_pak_settings()->language])
#define RW_PAK_GAME_CODE (g_pakLegacySnapshotGameNames[g_gameSettings.language])
/**
 * Returns the dialog text shown when the Controller Pak has no space.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_no_space_dialog(void) { return g_pakNoSpaceDialogEu; }
/**
 * Returns the dialog text shown after a successful save.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_save_success_dialog(void) { return g_pakSaveSuccessDialogEu; }
/**
 * Returns the dialog text shown after a failed save.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_save_error_dialog(void) { return g_pakSaveErrorDialogEu; }
#else
extern struct MenuBuildDefinition g_pakNoSpaceDialog[], g_pakSaveSuccessDialog[], g_pakSaveErrorDialog[];
/**
 * Returns the game name of the profile note, per language in the PAL builds.
 * @return The note game name.
 */
static __inline__ char *rw_pak_save_name(void) { return g_pakProfileGameNameFixed; }
/**
 * @behavior Holds the Controller Pak note header strings as four pointers in a row: record title, snapshot title, company code and game code.
 * The titles are read as members of this view so each read is a plain register plus offset load.
 */
typedef struct PakNoteHeader {
    char *recordTitle;   /* g_pakProfileGameNameFixed */
    char *snapshotTitle; /* g_pakSnapshotGameNameFixed */
    char *companyCode;   /* g_pakCompanyCodeFixed */
    char *gameCode;      /* g_pakLegacySnapshotGameNameFixed */
} PakNoteHeader;
/**
 * Views the note header strings as one record of four pointers: record title, snapshot title, company code and game code.
 * @return Pointer to the note header view.
 */
static __inline__ struct PakNoteHeader *rw_pak_note_header(void) { return (struct PakNoteHeader *)&g_pakProfileGameNameFixed; }
#define RW_PAK_RECORD_TITLE (rw_pak_note_header()->recordTitle)
#define RW_PAK_SNAPSHOT_TITLE (rw_pak_note_header()->snapshotTitle)
#define RW_PAK_GAME_CODE (g_pakLegacySnapshotGameNameFixed)
/**
 * Returns the dialog text shown when the Controller Pak has no space.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_no_space_dialog(void) { return g_pakNoSpaceDialog; }
/**
 * Returns the dialog text shown after a successful save.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_save_success_dialog(void) { return g_pakSaveSuccessDialog; }
/**
 * Returns the dialog text shown after a failed save.
 * @return The dialog text.
 */
static __inline__ struct MenuBuildDefinition *rw_pak_save_error_dialog(void) { return g_pakSaveErrorDialog; }
#endif
#endif
