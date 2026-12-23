#ifndef OPTIONS_H
#define OPTIONS_H
#include "types.h"
#include "Data/Gfxdata/audio_decodeframe_data.h"




extern s32 CTrialCatalogue_DispatchOptionsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);

struct MatchOptionsScreen;
/**
 * Match options screen state.
 * @behavior The match options screen keeps its transition state, widgets and count limits in this record.
 */
struct MatchOptionsScreen {
    s32 transition[7];
    void *selectWidget;
    void *cursorWidget;
    void *widget24;
    void *widget28;
    void *widget2C;
    void *widget30;
    void *widget34;
    s32 countCap;
    s32 countDefault;
};

extern u8*g_optionsPrimaryLocalizedLabels[1];

s32 Menu_OpenGameOptionsScreen(void *node);
#endif
