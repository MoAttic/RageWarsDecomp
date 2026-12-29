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
#include "Frontend/timed.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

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
 * Resumes the paused match when the confirm input arrives.
 * @behavior For an event of kind 3 with value 13, unpauses the game clock, requests the frontend shutdown and releases the music gain override.
 * @param first unused.
 * @param second unused.
 * @param event event word whose high 16 bits give the event kind.
 * @param value input code; only 13 acts.
 * @return always 0.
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
 * Consumes a pause menu event without acting on it.
 * @behavior Marks the current menu event as handled.
 * @return always 0.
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
 * Carries out the focused entry of the pause menu.
 * @behavior Consumes the menu event, then either unpauses and shuts the frontend down (releasing the music gain override), unpauses and switches to the options screen, or switches to screen 31 or 32.
 * @return always 0.
 * @note The EU-X build uses element ids 67, 62, 66 and 64 where the others use 64, 60, 65 and 62.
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
 * Routes a pause menu event to the first table handler that matches it.
 * @behavior Walks the parallel tables g_pauseMenuEventIds, g_pauseMenuEventActorKinds and g_pauseMenuEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.
 * @param eventTarget menu widget the event targets; MUST NOT be null.
 * @param eventId event identifier to match.
 * @param eventCode first argument forwarded to the handler.
 * @param eventValue second argument forwarded to the handler.
 * @param repeatCount third argument forwarded to the handler.
 * @return the handler's result, or 0 when no row matches.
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
            if (g_pauseMenuEventIds[index][0] == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_pauseMenuEventActorKinds[index][0];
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
 * Builds the pause confirmation screen with no destination chosen yet.
 * @behavior Allocates g_pauseTimedMenu, activates controller input, sets the destination to -1, initialises menu image 103 and moves the window to (98, 69) in screen mode 1 or to first coordinate 105 in mode 2.
 * @param window window position pair to adjust.
 * @return always 0.
 */
s32 Frontend_CreatePauseConfirmation(struct MenuWidget *window) {
    g_pauseTimedMenu = Cache_AllocateMemory(32);
    Tsmos_ActivateControllerState();
    g_pauseTimedMenu->locked = -1;
    Frontend_InitMenuImage(g_pauseTimedMenu, 103, 0, 0, 0);
    if (Frontend_GetScreenMode() == 1) {
        window->x = 98;
        window->y = 69;
    } else if (Frontend_GetScreenMode() == 2) {
        window->x = 105;
    }
    return 0;
}

/* unit TIMED_DESTROYPAUSECONFIRMATION.CPP */
/**
 * Releases the pause confirmation screen.
 * @behavior Frees g_pauseTimedMenu, clears the pointer and sets the menu model flag to 2.
 * @return always 0.
 */
s32 Timed_DestroyPauseConfirmation(void) {
    Cache_FreeMemory(g_pauseTimedMenu);
    g_pauseTimedMenu = 0;
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/* unit TIMED_SETCONFIRMATIONINPUTMODE.CPP */
/**
 * Sets the menu model flag used while the confirmation is up.
 * @behavior Sets the menu model flag to 2.
 * @return always 0.
 */
s32 Timed_SetConfirmationInputMode(void) {
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/* unit TIMED_FINISHPAUSECONFIRMATIONTRANSITION.CPP */
/**
 * Plays the confirmation screen's exit animation and then opens the chosen screen.
 * @behavior On event 1 with the menu image animating, draws and advances it. When it completes, requests screen mode 0, unpauses, resets the actor and player pools, loads level 36, switches to the stored destination screen and releases the music gain override.
 * @param element unused.
 * @param eventId unused.
 * @param event menu event; only 1 acts.
 * @return always 0.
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
 * Fills a handler slot that takes no action.
 * @behavior Changes no state and does not mark the event as handled.
 * @return always 0.
 */
s32 Frontend_ReturnConfirmationEventZero(void) {
    return 0;
}

/**
 * Consumes a confirmation screen event without acting on it.
 * @behavior Marks the current menu event as handled.
 * @return always 0.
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
 * Acts on the focused choice of the pause confirmation screen.
 * @behavior Consumes the menu event. One element switches to screen 1. The other handles music and controller input, stores a destination screen by controller mode (10 for modes 1, 3 and 4, 15 for mode 2, else 20) and starts the exit animation.
 * @return always 0.
 * @note Element ids (switch, confirm) are 981 and 979, on German 975 and 973, and on EU-X 985 and 983.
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
 * Routes a confirmation menu event to the first table handler that matches it.
 * @behavior Walks the parallel tables g_confirmationMenuEventIds, g_confirmationMenuEventActorKinds and g_confirmationMenuEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.
 * @param eventTarget menu widget the event targets; MUST NOT be null.
 * @param eventId event identifier to match.
 * @param eventCode first argument forwarded to the handler.
 * @param eventValue second argument forwarded to the handler.
 * @param repeatCount third argument forwarded to the handler.
 * @return the handler's result, or 0 when no row matches.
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
            if (g_confirmationMenuEventIds[index][0] == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_confirmationMenuEventActorKinds[index][0];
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
 * Builds the resident choice screen and its menu image.
 * @behavior Allocates g_residentChoiceScreen, activates controller input, initialises menu image 103 and moves the window to (98, 69) in screen mode 1 or to first coordinate 105 in mode 2.
 * @param window window position pair to adjust.
 * @return always 0.
 */
s32 Frontend_CreateTimedMenu(struct MenuWidget *window) {
    g_residentChoiceScreen = Cache_AllocateMemory(28);
    Tsmos_ActivateControllerState();
    Frontend_InitMenuImage(g_residentChoiceScreen, 103, 0, 0, 0);
    if (Frontend_GetScreenMode() == 1) {
        window->x = 98;
        window->y = 69;
    } else if (Frontend_GetScreenMode() == 2) {
        window->x = 105;
    }
    return 0;
}
