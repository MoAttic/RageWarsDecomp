#ifndef COMMON_MENUSELECTIONMESSAGE_H
#define COMMON_MENUSELECTIONMESSAGE_H
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"

/* The selection-message screen g_resultsModelPreviewScreen: its menu rules block, then its item and reply state. */
struct SelectionMessageScreen;

struct SoundOptionsScreen;
/**
 * State of the sound options screen, the record g_soundOptionsScreen points at.
 * @behavior The screen MUST apply its sliders to the game volumes and leave for the target screen.
 */
struct SoundOptionsScreen {
    /** Parent fade widget. @behavior Screen transitions MUST be set on it. */
    void *menu;
    /** Flicker widget of the screen. @behavior MUST be created with the screen. */
    void *flickerWidget;
    /** Music volume slider. @behavior Its item MUST become the music volume. */
    void *music;
    /** Sound effects volume slider. @behavior Its item MUST become the effects volume. */
    void *effects;
    char unread10[0x14 - 0x10]; /* @unread */
    /** Screen to switch to, or -1. @behavior MUST be -1 to go back. */
    s32 target;
};




struct ActorDefinitionHeader;


#endif
