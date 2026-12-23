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
struct Messages;
struct PlayerMessageMenuView;
/**
 * @behavior Overlays a player record to expose its message block pointer at offset 0x5DC and its menu value.
 */
struct PlayerMessageMenuView {
    char pad0[0x5DC];
    struct Messages *messages;
    char pad5E0[0xC];
    s32 menu;
};

extern s32 g_pakMenuPromptAccepted;

extern s32 g_pakSaveMenuActiveDe;


extern s32 g_pakRequestLatched;


struct PakPromptContext;
struct PlayerMessageMenuView;

struct PakPromptContext;

struct PakNoteTextEntry;

struct PakNoteBrowserContext;

extern char *g_pakSnapshotGameNameFixed;

struct PakPromptContext;

struct PakPromptContext;







extern s32 g_pakProfileLoadMode_de;

struct PakNoteBrowserContext;


extern int g_pakAlternatePromptEnabled;


struct PlayerMessageMenuView;
typedef struct PlayerMessageMenuView PlayerMessageMenuView;

extern s32 g_pakUsable;

extern s32 g_pakNoteSelectProbesNote;

extern int g_controllerPakOverwriteNoteIndex;

extern char g_pakNoteDeleteFailedDialogResource[];



extern s32 g_introSelectedItem;

struct PlayerPakTimerView;


struct PlayerPakTimerView;


extern s32 g_pakNoteTitleSelector;




struct PakNoteTextEntry;

extern char *g_pakProfileGameNameFixed;


extern s32 g_pakProbeRequested;



struct PlayerSavedProfileOwner;

struct PakStatusPakSaveMenu;
struct PakNotesMenu;
#endif
