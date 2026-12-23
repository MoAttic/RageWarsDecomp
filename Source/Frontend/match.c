#include "Frontend/match_menu_message_ids.h"
#include "Common/player_join_requests.h"
#include "Common/menulistscreen.h"



#if defined(VERSION_DE)
unsigned int g_matchPackedCodeAddresses_de[3] = {
    0x004297A8, 0x00429754, 0x004297A8,
};
#endif

#if defined(VERSION_DE)

/**
 * Wraps the two German loading hint buttons.
 * @return always zero.
 * @behavior Wraps the two German loading hint buttons so they follow the menu layout.
 */
s32 Match_ClearGermanLoadingHints(void) {
    SmpButton_WrapButtonWidget(469);
    SmpButton_WrapButtonWidget(470);
    return 0;
}
#endif

#if defined(VERSION_DE)
#include "Menu/pak_load.h"

/**
 * Handles the focused match menu element: to start a match it resets the actor pools, player pool and level resources and sends a menu choice result by controller mode, or it returns the previous owner code, then returns to the previous screen.
 * @return always zero.
 * @behavior Acts on the focused match menu element. Starting a match clears the previous game state and reports the choice for the controller mode. Any other element returns to the previous screen.
 */
s32 Match_HandleMatchMessage(void) {
    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    default:
        return 0;
    case MATCH_MENU_ELEMENT_LOAD_LEVEL_RESOURCES:
        if (Menu_GetPreviousScreenOwner(0) == 22) {
            Pools_ResetActorPools(&g_playerViewRenderContext.object, 0);
            Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
            Scene_LoadLevelResources(&g_world, 0, 0);
            if (Cache_GetResourceActivityState() == 0) {
                Cache_SetResourceActivityState(1);
            }
            g_playerViewRenderContext.stage = 8;
            switch (g_playerViewRenderContext.game.controllerMode) {
            case 0:
                Random_SetMenuChoiceResult(20);
                break;
            case 1:
                Random_SetMenuChoiceResult(10);
                break;
            case 2:
                Random_SetMenuChoiceResult(15);
                break;
            case 3:
            case 4:
                Random_SetMenuChoiceResult(10);
                break;
            default:
                Random_SetMenuChoiceResult(3);
                break;
            }
        } else {
            Random_SetMenuChoiceResult(3);
        }
        break;
    case MATCH_MENU_ELEMENT_RETURN_PREVIOUS_OWNER:
        if (Menu_GetPreviousScreenOwner(0) == 11) {
            Random_SetMenuChoiceResult(11);
        } else {
            Random_SetMenuChoiceResult(-1);
        }
        break;
    }
    Menu_ReturnToPreviousScreen();
    return 0;
}
#endif

/* unit FRONTEND_HANDLEMATCHMENUMESSAGE.CPP */
#if !defined(VERSION_DE)

/* Handles the menu message Menu_GetFocusedElementId reports after MarkMenuEventHandled. 0x1D9: when
   Menu_GetPreviousScreenOwner(0) reports 0x16 it stops the menu object and the menu data g_playerViewRenderContext, releases
   g_world_AchieveUpdateresultsscreen, restarts Cache_SetResourceActivityState when Cache_GetResourceActivityState reports it idle, sets the menu stage to 8
   and sends Random_SetMenuChoiceResult 20, 10, 15 or 10 by the controller mode (3 for any other mode); otherwise
   it sends 3. 0x1DA sends 11 when Menu_GetPreviousScreenOwner(0) reports 11 and -1 otherwise. Either then calls
   Menu_ReturnToPreviousScreen. Returns zero. */
#include "Menu/pak_load.h"

/**
 * Handles the focused match menu element: to start a match it resets the actor pools, player pool and level resources and sends a menu choice result by controller mode, or it returns the previous owner code, then returns to the previous screen.
 * @return always zero.
 * @behavior Acts on the focused match menu element. Starting a match clears the previous game state and reports the choice for the controller mode. Any other element returns to the previous screen.
 */
s32 Frontend_HandleMatchMenuMessage(void) {
    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
    default:
        return 0;
    case MATCH_MENU_ELEMENT_LOAD_LEVEL_RESOURCES:
        if (Menu_GetPreviousScreenOwner(0) == 22) {
            Pools_ResetActorPools(&g_playerViewRenderContext.object, 0);
            Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
            Scene_LoadLevelResources(&g_world, 0, 0);
            if (Cache_GetResourceActivityState() == 0) {
                Cache_SetResourceActivityState(1);
            }
            g_playerViewRenderContext.stage = 8;
            switch (g_playerViewRenderContext.game.controllerMode) {
            case 0:
                Random_SetMenuChoiceResult(20);
                break;
            case 1:
                Random_SetMenuChoiceResult(10);
                break;
            case 2:
                Random_SetMenuChoiceResult(15);
                break;
            case 3:
            case 4:
                Random_SetMenuChoiceResult(10);
                break;
            default:
                Random_SetMenuChoiceResult(3);
                break;
            }
        } else {
            Random_SetMenuChoiceResult(3);
        }
        break;
    case MATCH_MENU_ELEMENT_RETURN_PREVIOUS_OWNER:
        if (Menu_GetPreviousScreenOwner(0) == 11) {
            Random_SetMenuChoiceResult(11);
        } else {
            Random_SetMenuChoiceResult(-1);
        }
        break;
    }
    Menu_ReturnToPreviousScreen();
    return 0;
}
#endif

/**
 * Sends menu choice result 11 when the previous screen owner is 11, otherwise -1, and returns to the previous screen.
 * @return always zero.
 * @behavior Closes the match menu and returns to the screen that opened it, reporting a cancel result to that screen.
 */
s32 Frontend_CloseMatchMenu(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 11 ? 11 : -1);
    Menu_ReturnToPreviousScreen();
    return 0;
}

/* unit MATCH_SPLIT.CPP */
#if defined(VERSION_EU_X)
/**
 * Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventObject widget the event targets.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param eventExtra third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.
 */
s32 Match_DispatchEuxMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 i;
    for (i = 0; g_matchMenuEventIds[i].handler != 0; i++) {
        if (g_matchMenuEventIds[i].event == eventId &&
            (g_matchMenuEventIds[i].actorKind == ((MenuWidget *)eventObject)->resource || g_matchMenuEventIds[i].actorKind == 30000)) {
            return g_matchMenuEventIds[i].handler(eventObject, eventId, eventPayload, eventValue, eventExtra);
        }
    }
    return 0;
}
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/* Dispatches event eventId through this file's 12-byte handler table, whose rows hold an event at g_matchMenuEventIds, an actor kind at g_matchMenuEventKinds and a handler at g_matchMenuEventHandlers: the first row whose event equals eventId and whose kind equals the actor's halfword kind at 0xC, or is the wildcard 0x7530, receives all five arguments and its result is returned; with no such row, or an empty table, the result is zero. Adapted from N64Eng_DispatchNumericWidgetEvent. */

typedef s32 (*MatchMenuEventHandler)(void *, s32, s32, s32, s32);



/**
 * Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventObject widget the event targets.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param eventExtra third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.
 */
s32 Frontend_DispatchMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 i;
    for (i = 0; g_matchMenuEventIds[i].handler != 0; i++) {
        if (g_matchMenuEventIds[i].event == eventId &&
            (g_matchMenuEventIds[i].actorKind == ((MenuWidget *)eventObject)->resource || g_matchMenuEventIds[i].actorKind == 30000)) {
            return g_matchMenuEventIds[i].handler(eventObject, eventId, eventPayload, eventValue, eventExtra);
        }
    }
    return 0;
}
#endif

/* unit MATCH.CPP */
#if defined(VERSION_DE)
/**
 * Calls the handler of the first German match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventObject widget the event targets.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param eventExtra third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a match menu event to the first row of the German table that handles it for this widget. Rows that name the wildcard kind accept any widget.
 */
s32 Menu_DispatchGermanMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 i;
    for (i = 0; g_germanMatchMenuEventIds[i].handler != 0; i++) {
        if (g_germanMatchMenuEventIds[i].event == eventId &&
            (g_germanMatchMenuEventIds[i].actorKind == ((MenuWidget *)eventObject)->resource || g_germanMatchMenuEventIds[i].actorKind == 30000)) {
            return g_germanMatchMenuEventIds[i].handler(eventObject, eventId, eventPayload, eventValue, eventExtra);
        }
    }
    return 0;
}
#endif

/* unit MATCH_DISPATCHEUMATCHMENUEVENT.CPP */
#if defined(VERSION_EU)

/**
 * Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param pThis widget the event targets.
 * @param event event identifier to match.
 * @param eventPayload first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param eventExtra third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.
 */
s32 Match_DispatchEuMatchMenuEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    s32 i;
    for (i = 0; g_matchMenuEventIds[i].handler != 0; i++) {
        if (g_matchMenuEventIds[i].event == event &&
            (g_matchMenuEventIds[i].actorKind == pThis->resource || g_matchMenuEventIds[i].actorKind == 30000)) {
            return g_matchMenuEventIds[i].handler(pThis, event, eventPayload, eventValue, eventExtra);
        }
    }
    return 0;
}
#endif
