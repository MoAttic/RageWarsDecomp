#ifndef MENU_PAK_SNAPSHOT_H
#define MENU_PAK_SNAPSHOT_H
#include "Menu/built_menu.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct MenuBuildEntry;
struct MenuBuildState;

void Snapshot_MarkSaveNotes(struct MenuBuildState *menu);
extern s32 Snapshot_CloseNoteBrowser(void *entry, struct MenuBuildState *menu);
extern s32 Snapshot_SaveControllerRecord(s32 owner, struct MenuBuildState *menu, s32 unusedEvent);
extern s32 Snapshot_SaveSnapshotAndClose(void *owner, struct MenuBuildState *menu, void *event);
s32 Snapshot_CheckStatusPrompt(struct MenuBuildState *menu, s32 channel, s32 quiet);
void Snapshot_CreateSaveSnapshot(u8 *player);
void Snapshot_BeginProfileSave(MenuBuildState *menu);
void Snapshot_BeginProfileLoad(MenuBuildState *menu);
s32 Snapshot_EvaluateSaveChannel(void *menu, s32 ch, s32 *bestCh, s32 *bestScore);
void Snapshot_CheckControllerPak(MenuBuildState *menu);
void Snapshot_BeginSnapshotSave(MenuBuildState *menu);
void Snapshot_BeginBlockLoad(MenuBuildState *menu);
s32 Snapshot_SelectNote(s32 *selection, MenuBuildState *menu);
s32 Snapshot_UpdateNoteLabel(MenuBuildEntry *entry, MenuBuildState *menu);
s32 Snapshot_UpdateSpaceLabel(MenuBuildEntry *entry, MenuBuildState *menu);
s32 Snapshot_HandleMenuAction(s32 entry, MenuBuildState *menu, s32 unusedEvent);
s32 Snapshot_RestoreSaveBlock(void *menuOwner, MenuBuildState *menu);
#if defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Snapshot_UpdateScoreTitle(MenuBuildEntry *item);
#endif
#if defined(VERSION_DE)
s32 Snapshot_UpdateThresholdLabel(struct MenuBuildEntry *label);
#endif

#endif
