#ifndef COMMON_PLAYER_MESSAGE_MENU_H
#define COMMON_PLAYER_MESSAGE_MENU_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Menu/pak_profile_prompt_views.h"
extern s32 g_pakScanActive;

extern char g_pakNoteDeleteSucceededDialogResource[];

extern char *g_pakRankScoreTitles[12];


struct PakPromptContext;


extern s32 g_pakProfileLoadActive;


struct Messages;
/**
 * @behavior Overlays a message block to expose the text buffer that begins at offset 0x554.
 */
struct Messages {
    char pad0[0x554];
    char text[1];
};
typedef struct Messages Messages;
extern s32 g_pakMenuPromptAccepted;

extern s32 g_pakSaveMenuActiveDe;


extern s32 g_pakRequestLatched;


struct PakPromptContext;

struct PakPromptContext;

struct PakNoteTextEntry;

struct PakNoteBrowserContext;

extern char *g_pakSnapshotGameNameFixed;

struct PakPromptContext;

struct PakPromptContext;







extern s32 g_pakProfileLoadMode_de;

struct PakNoteBrowserContext;


extern int g_pakAlternatePromptEnabled;


extern s32 g_pakUsable;

extern s32 g_pakNoteSelectProbesNote;

extern int g_controllerPakOverwriteNoteIndex;

extern char g_pakNoteDeleteFailedDialogResource[];



extern s32 g_introSelectedItem;

extern s32 g_pakNoteTitleSelector;




struct PakNoteTextEntry;

extern char *g_pakProfileGameNameFixed;


extern s32 g_pakProbeRequested;



struct PlayerSavedProfileOwner;

struct PakStatusPakSaveMenu;
struct PakNotesMenu;
#endif
