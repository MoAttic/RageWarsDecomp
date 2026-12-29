#ifndef FRONTEND_RANDOM_H
#define FRONTEND_RANDOM_H
#include "Pr/ultratypes.h"
#include "types.h"

extern void Random_StartCaptureTheFlagMatch(void);
extern void Random_StartTeamMatch(void);
extern void Random_StartFragTagMatch(void);
extern void Random_StartIndividualMatch(void);
extern void Random_ReplaceTextOccurrences(char *, char *, char *);
extern void Random_SetMenuChoiceResult(s32);
extern void Random_SetSelectedStage(s32, s32);
extern s32 Random_GetStageTransitionResource(void);
extern s32 Random_ChooseRandomCharacter(void);
extern void Random_SetupRandomTeams(void);
extern s32 Random_AddStageOpponent(u8 *);
extern void Random_InitGameStatus(f32,s32,s32,s32,s32,s32,s32);

#endif
