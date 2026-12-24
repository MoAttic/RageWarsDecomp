#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Common/shared_menureply.h"
#include "Frontend/menuimage.h"
#include "Common/game_session.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Menu/menu.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/menu_image.h"
#include "Common/packed_callback_symbols.h"
#include "Common/frontend_clock_state.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"

/* unit TIMED.CPP */
#if defined(VERSION_EU_X)
unsigned int k_TimedEncodedWords[3] = {
    0x00000015, 0x00000001, 0x00000004,
};
#endif

#if defined(VERSION_EU)
unsigned int k_timedSubtractInstructionWords[3] = {
    0x01785822, 0x19600002, 0x01735822,
};
#endif

/* unit FRONTEND_RESUMEMATCHONINPUT.CPP */
/**
 * On event type 3 with value 13, unpauses the game clock, requests the frontend shutdown and releases the music gain override.
 * @param first unused.
 * @param second unused.
 * @param event event word whose high 16 bits give the event kind.
 * @param value event value, only 13 acts.
 * @return always zero.
 * @behavior Resumes the paused match when the confirm control is pressed. The game clock restarts and the menu closes.
 */
s32 Frontend_ResumeMatchOnInput(void *first, void *second, u32 event, s32 value) {
    if ((event >> 16) == 3) {
        if (value != 13) {
            return 0;
        }
        g_gameSession.clockPaused = 0;
        Tsmos_RequestFrontendShutdown();
        SoundElement_DisableMusicGainOverride();
    }
    return 0;
}

/**
 * Marks the menu event as handled.
 * @return always zero.
 * @behavior Swallows the event so no other handler sees it.
 */
s32 Frontend_ConsumePauseMenuEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/* unit FRONTEND_ACTIVATEPAUSEMENUACTION.CPP */
#if defined(VERSION_EU_X)
enum { START_MATCH = 67, RETURN_MENU = 62, WAIT_SHORT = 66, WAIT_LONG = 64 };
#else
enum { START_MATCH = 64, RETURN_MENU = 60, WAIT_SHORT = 65, WAIT_LONG = 62 };
#endif

/**
 * Handles the focused pause menu element: resumes the match, returns to the options screen, or switches to screen 31 or 32.
 * @return always zero.
 * @behavior Acts on the focused pause menu element. It resumes the match, returns to the options screen or opens one of the two confirmation screens.
 */
s32 Frontend_ActivatePauseMenuAction(void) {
    s32 time;

    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    case START_MATCH:
        g_gameSession.clockPaused = 0;
        Tsmos_RequestFrontendShutdown();
        SoundElement_DisableMusicGainOverride();
        return 0;
    case RETURN_MENU:
        g_gameSession.clockPaused = 0;
        Menu_SwitchToOptionsScreen();
        return 0;
    case WAIT_SHORT:
        time = 31;
        SmXlate_SwitchScreen(time);
        return 0;
    case WAIT_LONG:
        time = 32;
        SmXlate_SwitchScreen(time);
        return 0;
    }
    return 0;
}

/* Calls the handler registered for eventId (tables g_pauseMenuEventIds, g_pauseMenuEventActorKinds, g_pauseMenuEventHandlers). A row matches when its event equals eventId and its kind equals the actor's kind or is the any-kind wildcard 0x7530. Returns the handler's result, or zero when no row matches. */


/**
 * Calls the pause menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventTarget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventCode first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param repeatCount third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a pause menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
 */
s32 Frontend_DispatchPauseMenuEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    PauseMenuEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_pauseMenuEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_pauseMenuEventHandlers;
        index = 0;
        do {
            if (g_pauseMenuEventIds[index].value == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_pauseMenuEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Builds the pause confirmation state: allocates it, reactivates the controller state, opens its menu image and positions the window for the current screen mode.
 * @param window window position pair to adjust.
 * @return always zero.
 * @behavior Opens the pause confirmation screen with its menu image and places the window for the current screen mode.
 */
s32 Frontend_CreatePauseConfirmation(struct Pair14 *window) {
    g_pauseTimedMenu = Cache_AllocateMemory(32);
    Tsmos_ActivateControllerState();
    g_pauseTimedMenu->locked = -1;
    Frontend_InitMenuImage(g_pauseTimedMenu, 103, 0, 0, 0);
    if (Frontend_GetScreenMode() == 1) {
        window->first = 98;
        window->second = 69;
    } else if (Frontend_GetScreenMode() == 2) {
        window->first = 105;
    }
    return 0;
}

/* unit TIMED_DESTROYPAUSECONFIRMATION.CPP */
/**
 * Frees the pause confirmation state, clears its pointer and sets the menu model flag to 2.
 * @return always zero.
 * @behavior Closes the pause confirmation screen and releases its memory.
 */
s32 Timed_DestroyPauseConfirmation(void) {
    Cache_FreeMemory(g_pauseTimedMenu);
    g_pauseTimedMenu = 0;
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/* unit TIMED_SETCONFIRMATIONINPUTMODE.CPP */
/**
 * Sets the menu model flag to 2.
 * @return always zero.
 * @behavior Returns the menu model to its idle mode flag.
 */
s32 Timed_SetConfirmationInputMode(void) {
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/* unit TIMED_FINISHPAUSECONFIRMATIONTRANSITION.CPP */
/**
 * On event 1, advances the confirmation image transition and, when it completes, resets the pools, loads the level resources and switches to the stored screen.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Runs the confirmation image animation each frame. When it completes, the level resources are loaded and the stored screen opens.
 */
s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event) {
    s32 *pause;
    if (event == 1) {
        if (Frontend_GetMenuImageState(g_pauseTimedMenu) != 1) {
            return 0;
        }
        Frontend_DrawMenuImage(g_pauseTimedMenu);
        Frontend_AdvanceMenuImageTransition(g_pauseTimedMenu);
        if (Frontend_GetMenuImageState(g_pauseTimedMenu) != 2) {
            return 0;
        }
        Frontend_RequestScreenMode(0);
        MarkMenuEventHandled();
        pause = &g_frontendScreenStatus.status[7];
        *pause = 0;
        Pools_ResetActorPools((char *)pause - (((char *)&((Shared_MenuData *)0)->pause - (char *)0) - ((char *)&((Shared_MenuData *)0)->object - (char *)0)), 0);
        Player_InitializePlayerPool((char *)pause - ((char *)&((Shared_MenuData *)0)->pause - (char *)0), 0, 0);
        Scene_LoadLevelResources(&g_world, 36, 0);
        if (Cache_GetResourceActivityState() == 0) {
            Cache_SetResourceActivityState(1);
        }
        pause[-7] = 8;
        SmXlate_SwitchScreen((void *)g_pauseTimedMenu->locked);
        SoundElement_DisableMusicGainOverride();
    }
    return 0;
}

/* unit FRONTEND_CONSUMECONFIRMATIONEVENT.CPP */
/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Does nothing and reports the event as not handled.
 */
s32 Frontend_ReturnConfirmationEventZero(void) {
    return 0;
}

/**
 * Marks the menu event as handled.
 * @return always zero.
 * @behavior Swallows the event so no other handler sees it.
 */
s32 Frontend_ConsumeConfirmationEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/* Handles the menu message Menu_GetFocusedElementId reports after MarkMenuEventHandled: 0x3D5 waits 1 through
   SmXlate_SwitchScreen; 0x3D3 plays cue 0x34 through SoundElement_SetMusicPlaybackEnabled when SoundElement_GetMusicPlaybackEnabled reports sound on,
   resets through Tsmos_DeactivateControllerState, sets the timer at 0x1C of screen g_pauseTimedMenu by setting
   g_gameControllerMode through k_timedControllerModeLockedJumpTable (10, 15 or 10, and 20 for any other setting) and shows the
   screen through Frontend_StartMenuImageTransition. Returns zero. */

#if defined(VERSION_DE)
enum { TIMED_MENU_ELEMENT_START_TRANSITION = 973, TIMED_MENU_ELEMENT_SWITCH_SCREEN = 975 };
#elif defined(VERSION_EU_X)
enum { TIMED_MENU_ELEMENT_START_TRANSITION = 983, TIMED_MENU_ELEMENT_SWITCH_SCREEN = 985 };
#else
enum { TIMED_MENU_ELEMENT_START_TRANSITION = 979, TIMED_MENU_ELEMENT_SWITCH_SCREEN = 981 };
#endif

/**
 * Handles the focused timed menu element: switches to screen 1, or sets the transition delay by controller mode and starts the menu image transition.
 * @return always zero.
 * @behavior Acts on the focused timed menu element. It returns to the first screen or starts the menu image animation with a delay that fits the controller mode.
 */
s32 Timed_UpdateTimedScreen(void) {
    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    case TIMED_MENU_ELEMENT_SWITCH_SCREEN:
        SmXlate_SwitchScreen(1);
        return 0;
    case TIMED_MENU_ELEMENT_START_TRANSITION:
        if (SoundElement_GetMusicPlaybackEnabled() != 0) {
            SoundElement_SetMusicPlaybackEnabled(52);
        }
        Tsmos_DeactivateControllerState();
        switch (g_gameSettings.controllerMode) {
        case 1:
            g_pauseTimedMenu->locked = 10;
            break;
        case 2:
            g_pauseTimedMenu->locked = 15;
            break;
        case 3:
        case 4:
            g_pauseTimedMenu->locked = 10;
            break;
        case 0:
        default:
            g_pauseTimedMenu->locked = 20;
            break;
        }
        Frontend_StartMenuImageTransition(g_pauseTimedMenu);
        return 0;
    }
    return 0;
}

/* unit FRONTEND_CREATETIMEDMENU.CPP */
/* Calls the handler registered for eventId (tables g_confirmationMenuEventIds, g_confirmationMenuEventActorKinds, g_confirmationMenuEventHandlers). A row matches when its event equals eventId and its kind equals the actor's kind or is the any-kind wildcard 0x7530. Returns the handler's result, or zero when no row matches. */


/**
 * Calls the confirmation menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventTarget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventCode first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param repeatCount third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a confirmation menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
 */
s32 Frontend_DispatchConfirmationEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    ConfirmationMenuEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_confirmationMenuEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_confirmationMenuEventHandlers;
        index = 0;
        do {
            if (g_confirmationMenuEventIds[index].value == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_confirmationMenuEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Builds the resident choice screen state: allocates it, reactivates the controller state, opens its menu image and positions the window for the current screen mode.
 * @param window window position pair to adjust.
 * @return always zero.
 * @behavior Opens the resident choice screen with its menu image and places the window for the current screen mode.
 */
s32 Frontend_CreateTimedMenu(struct Pair14 *window) {
    g_residentChoiceScreen = Cache_AllocateMemory(28);
    Tsmos_ActivateControllerState();
    Frontend_InitMenuImage(g_residentChoiceScreen, 103, 0, 0, 0);
    if (Frontend_GetScreenMode() == 1) {
        window->first = 98;
        window->second = 69;
    } else if (Frontend_GetScreenMode() == 2) {
        window->first = 105;
    }
    return 0;
}
