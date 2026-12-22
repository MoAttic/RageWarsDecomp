#ifndef RESULTS_FRONTEND_ACTIVATERESULTSACTION_H
#define RESULTS_FRONTEND_ACTIVATERESULTSACTION_H
#include "types.h"
s32 Frontend_ConsumeResultsEvent(void);
s32 Frontend_ScrollResultsBackward(void *first, void *second, void *third, s32 fourth);
s32 Frontend_ScrollResultsForward(void *first, void *second, void *third, s32 fourth);

extern void Achieve_SelectPostResultScreen(void);

s32 Results_AnimateResultsOptionsScreen(void *element, void *eventId, s32 delta);

void Results_FillTrialPresetWeaponRows(s32 key);

s32 Results_RenderResultsOptionsPreview(void *element, void *eventId, s32 event);

extern const char g_characterAndTimeFormatText[];
#endif
