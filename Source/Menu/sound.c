#include "Menu/menu_createsoundoptionsscreen.h"
#include "Ui/smp_slider.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Menu/menu_advancefademeter.h"
#include "Sound/sound.h"
#include "Menu/Sound/menu_applysoundsliders_symbols.h"
#include "Common/player_join_requests.h"
#include "Menu/Sound/menu_dispatchsoundsliderevent_symbols.h"
#include "Smp/smp_slider.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/random.h"
#include "Ui/Tsmos/Smp/smp_fade.h"

#if defined(VERSION_DE) || defined(VERSION_EU_X)

/**
 * Builds the sound options screen with its fade widget, two volume sliders, button and flicker widget.
 * @return always 0.
 * @behavior Allocates 28 bytes into g_soundOptionsScreen, creates the widgets (DE and EU-X ids), sets the music and
 * effects sliders from g_gameSettings.volume, stores state 3 and sets the target screen to -1.
 * @hazard The allocation is not checked for failure.
 */
s32 Menu_CreateSoundOptionsScreen(void) {
    s32 cue;
    void *memory;
    memory = Cache_AllocateMemory(28);
    g_soundOptionsScreen = memory;
#if defined(VERSION_DE)
    g_soundOptionsScreen->handle = SmpFade_CreateFadeWidget(106, 107);
    cue = SmpSlider_CreateSliderWidget(109, 110, 0xFF);
#elif defined(VERSION_EU_X)
    g_soundOptionsScreen->handle = SmpFade_CreateFadeWidget(112, 113);
    cue = SmpSlider_CreateSliderWidget(115, 116, 0xFF);
#else
    g_soundOptionsScreen->handle = SmpFade_CreateFadeWidget(108, 109);
    cue = SmpSlider_CreateSliderWidget(111, 112, 0xFF);
#endif
    g_soundOptionsScreen->cue0 = cue;
    SmpSlider_SetSliderItem(cue, g_gameSettings.volume[0]);
#if defined(VERSION_DE)
    cue = SmpSlider_CreateSliderWidget(111, 112, 0xFF);
#elif defined(VERSION_EU_X)
    cue = SmpSlider_CreateSliderWidget(117, 118, 0xFF);
#else
    cue = SmpSlider_CreateSliderWidget(113, 114, 0xFF);
#endif
    g_soundOptionsScreen->cue1 = cue;
    SmpSlider_SetSliderItem(cue, g_gameSettings.volume[1]);
#if defined(VERSION_DE)
    SmpButton_WrapButtonWidget(113);
    cue = SmpFlicker_CreateFlickerWidget(108, 110);
#elif defined(VERSION_EU_X)
    SmpButton_WrapButtonWidget(119);
    cue = SmpFlicker_CreateFlickerWidget(114, 110);
#else
    SmpButton_WrapButtonWidget(115);
    cue = SmpFlicker_CreateFlickerWidget(110, 110);
#endif
    g_soundOptionsScreen->state = 3;
    g_soundOptionsScreen->ambient = cue;
    g_soundOptionsScreen->resetAfterCues = -1;
    return 0;
}
#endif

#if !(defined(VERSION_DE) || defined(VERSION_EU_X))
/**
 * Builds the sound options screen with its fade widget, two volume sliders, button and flicker widget.
 * @return always 0.
 * @behavior Allocates 28 bytes into g_soundOptionsScreen, creates the widgets (ids 108 to 115 and 110), sets the
 * music and effects sliders from g_gameSettings.volume, stores state 3 and sets the target screen to -1.
 * @hazard The allocation is not checked for failure.
 */
s32 Menu_CreateSoundOptionsScreen(void) {
    s32 cue;

    /* the hub's allocation helper returns its SelectionScreenState view; this unit keeps its own HudCue view */
    g_soundOptionsScreen = (struct HudCue *) Cache_AllocateMemory(28);
    g_soundOptionsScreen->handle = SmpFade_CreateFadeWidget(108, 109);
    cue = SmpSlider_CreateSliderWidget(111, 112, 0xFF);
    g_soundOptionsScreen->cue0 = cue;
    SmpSlider_SetSliderItem(cue, g_gameSettings.volume[0]);
    cue = SmpSlider_CreateSliderWidget(113, 114, 0xFF);
    g_soundOptionsScreen->cue1 = cue;
    SmpSlider_SetSliderItem(cue, g_gameSettings.volume[1]);
    SmpButton_WrapButtonWidget(115);
    cue = SmpFlicker_CreateFlickerWidget(110, 110);
    g_soundOptionsScreen->state = 3;
    g_soundOptionsScreen->ambient = cue;
    g_soundOptionsScreen->resetAfterCues = -1;
    return 0;
}
#endif

/**
 * Frees the sound options screen state.
 * @return always 0.
 * @behavior Frees g_soundOptionsScreen with Cache_FreeMemory and sets the pointer to null.
 */
s32 Menu_FreeSoundOptionsScreen(void) {
    Cache_FreeMemory(g_soundOptionsScreen);
    g_soundOptionsScreen = 0;
    return 0;
}

/**
 * Sound options event handler that does nothing.
 * @return always 0.
 * @behavior No side effects.
 */
s32 Menu_SoundOptionsReturnZero(void) {
    return 0;
}

/**
 * Per frame update that applies the two volume sliders, or leaves the screen once its fade widget finishes.
 * @return always 0.
 * @behavior In fade phase 4 marks the event handled and switches to the stored target screen, or returns to the
 * previous one when it is -1. Otherwise stores changed slider values in g_gameSettings.volume: a new effects volume
 * plays sound 1120; a new music volume below 5 stops music, and 5 or more starts it if it is off.
 */
s32 Menu_UpdateSoundOptionsScreen(void) {
    u8 *options;
    s32 value;
    s32 track;

    switch (SmpSlider_GetTransitionMode(((struct SoundOptionsScreen *)g_soundOptionsScreen)->menu)) {
    case 3:
        break;
    case 4:
        MarkMenuEventHandled();
        if (((struct SoundOptionsScreen *)g_soundOptionsScreen)->target != -1) {
            SmXlate_SwitchScreen(((struct SoundOptionsScreen *)g_soundOptionsScreen)->target);
            return 0;
        }
        Menu_ReturnToPreviousScreen();
        return 0;
    }
    value = SmpSlider_GetSliderItem(((struct SoundOptionsScreen *)g_soundOptionsScreen)->effects);
    options = &g_gameSettings.volume[1];
    if (value != options[0]) {
        options[0] = value;
        SoundElement_PlayFlatSound(1120);
    }
    value = SmpSlider_GetSliderItem(((struct SoundOptionsScreen *)g_soundOptionsScreen)->music);
    if (value != options[-1]) {
        options[-1] = value;
        track = 0;
        if ((u8)value >= 5) {
            if (SoundElement_GetMusicPlaybackEnabled() != 0) {
                return 0;
            }
            track = 52;
        }
        SoundElement_SetMusicPlaybackEnabled(track);
    }
    return 0;
}

/**
 * Leaves the sound options screen when its confirm button is selected.
 * @return always 0.
 * @behavior Marks the event handled. When the focused element is the confirm button (113 in DE, 119 in EU-X, 115
 * otherwise), sets the target screen to -1 and starts fade phase 2.
 */
s32 Menu_ConfirmSoundOptionsScreen(void) {
    struct SoundOptionsScreen *state;
    MarkMenuEventHandled();
#if defined(VERSION_DE)
    if (Menu_GetFocusedElementId() == 113) {
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    if (Menu_GetFocusedElementId() == 115) {
#elif defined(VERSION_EU_X)
    if (Menu_GetFocusedElementId() == 119) {
#endif
        state = g_soundOptionsScreen;
        state->target = -1;
        SmpSlider_SetTransitionMode((s32)state->menu, 2);
    }
    return 0;
}


/**
 * Leaves the sound options screen on the cancel event.
 * @return always 0.
 * @behavior Marks the event handled, sets the target screen to -1 and starts fade phase 2. Slider changes already
 * applied are kept.
 */
s32 Menu_CancelSoundOptionsScreen(void) {
    struct SoundOptionsScreen *state;

    MarkMenuEventHandled();
    state = g_soundOptionsScreen;
    state->target = -1;
    SmpSlider_SetTransitionMode(state->menu, 2);
    return 0;
}

/**
 * Routes a menu event to the first matching row of the sound options handler table.
 * @param eventTarget widget receiving the event; its resource id is matched against the row's kind.
 * @param event event id to match.
 * @param itemId passed to the handler.
 * @param value passed to the handler.
 * @param context passed to the handler.
 * @return the handler's result, or 0 when the table is empty or no row matches.
 * @behavior Scans rows until a null handler; a row matches when its event equals event and its kind equals the
 * widget's resource id or the wildcard 30000. Side effects are those of the handler called.
 */
s32 Menu_DispatchSoundOptionsEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context) {
    SoundOptionsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_soundOptionsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_soundOptionsEventHandlers;
        index = 0;
        do {
            if (g_soundOptionsEventIds[index][0] == event) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_soundOptionsEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, event, itemId, value, context);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Builds the sound slider popup with its two volume sliders and button.
 * @return always 0.
 * @behavior Allocates two slider pointers into g_soundOptionSliders, creates the music (index 0) and effects (index
 * 1) sliders set from g_gameSettings.volume, and wraps the button widget. Widget ids differ by build.
 * @hazard The allocation is not checked for failure.
 */
s32 Menu_CreateSoundSliders(void) {
    u8 *options;
    void *slider;
    g_soundOptionSliders = Cache_AllocateMemory(8);
#if defined(VERSION_DE)
    slider = SmpSlider_CreateSliderWidget(465, 465 + 1, 0xFF);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    slider = SmpSlider_CreateSliderWidget(469, 469 + 1, 0xFF);
#elif defined(VERSION_EU_X)
    slider = SmpSlider_CreateSliderWidget(472, 472 + 1, 0xFF);
#endif
    options = g_gameSettings.volume;
    g_soundOptionSliders[0] = slider;
    SmpSlider_SetSliderItem(slider, options[0]);
#if defined(VERSION_DE)
    slider = SmpSlider_CreateSliderWidget(465 + 2, 465 + 3, 0xFF);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    slider = SmpSlider_CreateSliderWidget(469 + 2, 469 + 3, 0xFF);
#elif defined(VERSION_EU_X)
    slider = SmpSlider_CreateSliderWidget(472 + 2, 472 + 3, 0xFF);
#endif
    g_soundOptionSliders[1] = slider;
    SmpSlider_SetSliderItem(slider, options[1]);
#if defined(VERSION_DE)
    SmpButton_WrapButtonWidget(463);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    SmpButton_WrapButtonWidget(467);
#elif defined(VERSION_EU_X)
    SmpButton_WrapButtonWidget(476);
#endif
    return 0;
}

/**
 * Frees the sound slider popup state.
 * @return always 0.
 * @behavior Frees g_soundOptionSliders with Cache_FreeMemory and sets the pointer to null.
 */
s32 Menu_FreeSoundSliders(void) {
    Cache_FreeMemory(g_soundOptionSliders);
    g_soundOptionSliders = 0;
    return 0;
}

/**
 * Sound slider popup event handler that does nothing.
 * @return always 0.
 * @behavior No side effects.
 */
s32 Menu_SoundSliderReturnZero(void) {
    return 0;
}

/**
 * Applies the two popup slider values to the volume settings.
 * @return always 0.
 * @behavior Stores changed values in g_gameSettings.volume. A new effects volume plays sound 1120. A new music
 * volume below 5 stops music playback; 5 or more starts it (track 52) if it is not already on.
 */
int Menu_ApplySoundSliders(void) {
    int value;
    unsigned char *options;
    int sound;

    value = SmpSlider_GetSliderItem(g_soundOptionSliders[1]);
    options = &g_gameSettings.volume[1];
    if (value != options[0]) {
        options[0] = value;
        SoundElement_PlayFlatSound(1120);
    }
    value = SmpSlider_GetSliderItem(g_soundOptionSliders[0]);
    if (value != options[-1]) {
        options[-1] = value;
        if ((unsigned char)value < 5) {
            sound = 0;
        } else {
            if (SoundElement_GetMusicPlaybackEnabled() != 0) goto done;
            sound = 52;
        }
        SoundElement_SetMusicPlaybackEnabled(sound);
    }
done:
    return 0;
}

/**
 * Closes the sound slider popup when its button is selected.
 * @return always 0.
 * @behavior Marks the event handled. When the focused element is the button (463 in DE, 476 in EU-X, 467
 * otherwise), sets the menu choice result to -1 if Menu_GetPreviousScreenOwner(0) is 22, else 11, and returns to
 * the previous screen.
 */
s32 Menu_ConfirmSoundSliderPopup(void) {
    MarkMenuEventHandled();
#if defined(VERSION_DE)
    if (Menu_GetFocusedElementId() == 463) {
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    if (Menu_GetFocusedElementId() == 467) {
#elif defined(VERSION_EU_X)
    if (Menu_GetFocusedElementId() == 476) {
#endif
        Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 11);
        Menu_ReturnToPreviousScreen();
    }
    return 0;
}

/**
 * Closes the sound slider popup on the cancel event.
 * @return always 0.
 * @behavior Marks the event handled, sets the menu choice result to -1 if Menu_GetPreviousScreenOwner(0) is 22,
 * else 11, and returns to the previous screen. Applied slider values are kept.
 */
s32 Menu_CancelSoundSliderPopup(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 11);
    Menu_ReturnToPreviousScreen();
    return 0;
}


/**
 * Routes a menu event to the first matching row of the sound slider handler table.
 * @param eventTarget widget receiving the event; its resource id is matched against the row's kind.
 * @param event event id to match.
 * @param itemId passed to the handler.
 * @param value passed to the handler.
 * @param context passed to the handler.
 * @return the handler's result, or 0 when the table is empty or no row matches.
 * @behavior Scans rows until a null handler; a row matches when its event equals event and its kind equals the
 * widget's resource id or the wildcard 30000. Side effects are those of the handler called.
 */
s32 Menu_DispatchSoundSliderEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context) {
    SoundSliderEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_soundSliderEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_soundSliderEventHandlers;
        index = 0;
        do {
            if (g_soundSliderEventIds[index][0] == event) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_soundSliderEventKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, event, itemId, value, context);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
