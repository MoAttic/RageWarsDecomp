#ifndef ACHIEVE_RESULTS_H
#define ACHIEVE_RESULTS_H
#include "Common/actor_definition.h"
#include "Frontend/frontend.h"
#include "Pr/ultratypes.h"
#include "types.h"

extern void Achieve_AdvanceResultModelPreview(void);
extern void Achieve_ConfigureResultModelPreview(void);
extern void Achieve_UpdatePlayerPreviewStats(void);
extern void Achieve_OpenResultsFrontend(void);
extern void CPlayerPreview_ResetSelectionMessageState(void);
extern void Achieve_SelectPostResultScreen(void);
s32 Achieve_CreateResultsScreen(MenuWidget *menu);
s32 CPlayerPreview_CloseSelectionMessageScreen(void);
s32 Achieve_ResultScreenReturnZero(void);
s32 Achieve_UpdateResultsScreen(void *window, void *callbackContext, s32 event);
s32 Achieve_UpdateResultSelectionMessage(void *window);
s32 Achieve_HandleResultsMenuChoice(void);
s32 Achieve_AcknowledgeResultsEvent(void);
s32 Achieve_DispatchResultsActorEvent(ActorDefinitionHeader *actor, s32 event, s32 itemId, s32 value, s32 context);

#endif
