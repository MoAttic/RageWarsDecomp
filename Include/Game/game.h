#ifndef GAME_GAME_H
#define GAME_GAME_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/box_contact.h"
s32 Frontend_SelectNextLanguage(void *window, s32 b, s32 c, s32 press);
s32 Frontend_SelectPreviousLanguage(void *window, s32 b, s32 c, s32 press);
struct Shared_PlayerSettingsRecord;
void Items_CopyDefaultLocalizedPlayerName(struct Shared_PlayerSettingsRecord *record);
void Items_SetDefaultPlayerName(u8 *record);

extern s32 CCollision_CopyPositionAndGetModelFlags(void *modelStorage, s32 unusedProbeContext, CVector3 t, s32 unusedModelState, s32 unusedProbeFlags, void *outputStorage);

s32 Frontend_CloseOptionsPage(void);

s32 Frontend_CloseSettingsPage(void);

s32 Frontend_CreateGameOptionsScreen(void);

s32 Menu_CreateLocalizedSettingsPage(void *node);

extern s32 ScenarioSetup_StartRandomCupStage(void);

extern s32 SoundElement_PlayFlatSound(s32);
#endif
