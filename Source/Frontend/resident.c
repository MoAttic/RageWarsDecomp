#include "Common/packed_callback_symbols.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/menu_match_globals.h"
#include "Frontend/menuimage.h"
#include "Frontend/menu_image.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Common/statepair.h"
#include "Common/game_session.h"
#include "Game/game.h"
#include "Common/frontend_clock_state.h"

/* unit FRONTEND_FREEPAGE67SCREEN.CPP */
/**
 * Frees the resident choice screen, clears its pointer and sets the menu model flag to 2.
 * @return always zero.
 * @behavior Closes the resident choice screen and releases its memory.
 */
s32 Frontend_FreePage67Screen(void) {
    Cache_FreeMemory(g_residentChoiceScreen);
    g_residentChoiceScreen = 0;
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/* unit FRONTEND_UPDATEPAGE67EXIT.CPP */
/**
 * Sets the menu model flag to 2.
 * @return always zero.
 * @behavior Returns the menu model to its idle mode flag.
 */
s32 Frontend_ClearPage67ModeFlag(void) {
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/**
 * On event 1, advances the menu image transition and, when it completes, resets the pools, loads the level resources and starts the configured match.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param event event value, only 1 acts.
 * @return always zero.
 * @behavior Runs the leaving animation each frame. When it completes, the level resources are loaded and the configured match starts.
 */
s32 Frontend_UpdatePage67Exit(s32 element, s32 eventId, s32 event) {
    s32 *pause;
    if (event == 1) {
        if (Frontend_GetMenuImageState(g_residentChoiceScreen) != 1) {
            return 0;
        }
        Frontend_DrawMenuImage(g_residentChoiceScreen);
        Frontend_AdvanceMenuImageTransition(g_residentChoiceScreen);
        if (Frontend_GetMenuImageState(g_residentChoiceScreen) != 2) {
            return 0;
        }
        MarkMenuEventHandled();
        pause = &g_playerViewRenderContext.pause;
        *pause = 0;
        Pools_ResetActorPools(&g_playerViewRenderContext.object, 0);
        Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
        Scene_LoadLevelResources(&g_world, 36, 0);
        if (Cache_GetResourceActivityState() == 0) {
            Cache_SetResourceActivityState(1);
        }
        SoundElement_DisableMusicGainOverride();
        Stage_StartConfiguredMatch();
    }
    return 0;
}

/* unit FRONTEND_HANDLEPAGE67CHOICE.CPP */
/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Does nothing and reports the event as not handled.
 */
s32 Frontend_IgnorePage67Event(void) {
    return 0;
}

/**
 * Marks the menu event as handled.
 * @return always zero.
 * @behavior Swallows the event so no other handler sees it.
 */
s32 Frontend_AcknowledgePage67Event(void) {
    MarkMenuEventHandled();
    return 0;
}

/* Handles the menu message Menu_GetFocusedElementId reports after MarkMenuEventHandled: 0x3D8 clears g_simpleObjectPauseState, calls Tsmos_DeactivateControllerState, then calls Frontend_StartMenuImageTransition on g_residentChoiceScreen when ScenarioSetup_StartRandomCupStage reports non-zero or else Frontend_RequestScreenMode_AchieveUpdateresultsscreen with zero and SmXlate_SwitchScreen with 0x14; 0x3D9 calls SmXlate_SwitchScreen with one. Returns zero. */

#if defined(VERSION_DE)
enum { MENU_PAGE67_START_RANDOM_CUP_STAGE = 978, MENU_PAGE67_SWITCH_SCREEN = 979 };
#elif defined(VERSION_EU_X)
enum { MENU_PAGE67_START_RANDOM_CUP_STAGE = 988, MENU_PAGE67_SWITCH_SCREEN = 989 };
#else
enum { MENU_PAGE67_START_RANDOM_CUP_STAGE = 984, MENU_PAGE67_SWITCH_SCREEN = 985 };
#endif

/**
 * Handles the focused element: switches to screen 1, or tries a random cup stage and falls back to screen 20 when none starts.
 * @return always zero.
 * @behavior Acts on the focused element. It returns to the first screen, or starts a random cup stage and falls back to another screen when none starts.
 */
s32 Frontend_HandlePage67Choice(void) {
    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    case MENU_PAGE67_SWITCH_SCREEN:
        SmXlate_SwitchScreen(1);
        return 0;
    case MENU_PAGE67_START_RANDOM_CUP_STAGE:
        g_gameSession.clockPaused = 0;
        Tsmos_DeactivateControllerState();
        if (ScenarioSetup_StartRandomCupStage() == 0) {
            Frontend_RequestScreenMode(0);
            SmXlate_SwitchScreen(20);
        } else {
            Frontend_StartMenuImageTransition(g_residentChoiceScreen);
        }
        return 0;
    }
    return 0;
}

#if !(defined(VERSION_US))
/* Calls the handler registered for eventKind (tables g_residentEventEntries, g_residentActorEventKinds, g_residentActorEventHandlers). A row matches when its event equals eventKind and its kind equals the actor's kind or is the any-kind wildcard 0x7530. Returns the handler's result, or zero when no row matches. */


/**
 * Calls the resident actor handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param menuActor widget the event targets.
 * @param eventKind event identifier to match.
 * @param eventDataOne first event argument passed to the handler.
 * @param eventDataTwo second event argument passed to the handler.
 * @param eventDataThree third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a resident screen event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
 */
s32 Frontend_DispatchResidentActorEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree) {
    ResidentActorEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    struct MenuWidget *actor;

    if (g_residentActorEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_residentActorEventHandlers;
        index = 0;
        do {
            if (g_residentEventEntries[index].value == eventKind) {
                actor = menuActor;
                actor_kind = actor->resource;
                table_kind = g_residentActorEventKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(menuActor, eventKind, eventDataOne, eventDataTwo, eventDataThree);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
#endif

/* unit FRONTEND_DISPATCHRESIDENTACTORTABLEEVENT.CPP */
#if defined(VERSION_US)

/**
 * Calls the resident table handler whose event matches and whose actor kind equals the actor's character or the 30000 wildcard.
 * @param actor actor the event targets.
 * @param event event identifier to match.
 * @param eventArg2 first event argument passed to the handler.
 * @param eventArg3 second event argument passed to the handler.
 * @param eventArg4 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes an event to the first handler in the resident table that matches the actor's character. Handlers that name the wildcard kind accept any actor.
 */
s32 Frontend_DispatchResidentActorTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventArg2, s32 eventArg3, s32 eventArg4) {
    s32 index;
    index = 0;
    if (g_residentEventEntries[index].handler != 0) {
        do {
            if (g_residentEventEntries[index].event == event) {
                if (g_residentEventEntries[index].actorKind == actor->character || g_residentEventEntries[index].actorKind == 30000) {
                    return g_residentEventEntries[index].handler(actor, event, eventArg2, eventArg3, eventArg4);
                }
            }
            index++;
        } while (g_residentEventEntries[index].handler != 0);
    }
    return 0;
}
#endif
