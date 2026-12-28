#ifndef MENU_SNAPSHOT_SAVECONTROLLERRECORD_H
#define MENU_SNAPSHOT_SAVECONTROLLERRECORD_H
#include "types.h"
struct MenuBuildState;
extern s32 Snapshot_SaveControllerRecord(s32 owner, struct MenuBuildState *menu, s32 unusedEvent);
extern s32 Snapshot_SaveSnapshotAndClose(void *owner, struct MenuBuildState *menu, void *event);
#endif
