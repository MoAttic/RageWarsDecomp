#include "Frontend/match_menu_message_ids.h"
#include "Common/player_join_requests.h"
#include "Common/menulistscreen.h"
#include "Frontend/match.h"
#include "Frontend/random.h"



#if defined(VERSION_DE)
unsigned int g_matchPackedCodeAddresses_de[3] = {
    0x004297A8, 0x00429754, 0x004297A8,
};
#endif

#if defined(VERSION_DE)

/**
 * Turns the German match menu's two choice widgets into buttons.
 * @behavior Wraps widgets 469 and 470 of the current menu screen in button widgets, allocating one for each.
 * @return always 0.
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
 * Applies the focused German match menu choice and leaves the menu.
 * @behavior Marks the event handled. The first element, when the screen below is owner 22, resets the actor and player pools, reloads level resources, activates the resource cache if idle, sets stage 8 and replies 20, 10, 15, 10 or 3 for controller modes 0, 1, 2, 3-4 or other; under any other owner it replies 3. The second replies 11 under owner 11, else -1. Both then return to the previous screen.
 * @return always 0.
 * @note Any other focused element does nothing further.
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

#include "Menu/pak_load.h"

/**
 * Applies the focused match menu choice and leaves the menu.
 * @behavior Marks the event handled. The first element, when the screen below is owner 22, resets the actor and player pools, reloads level resources, activates the resource cache if idle, sets stage 8 and replies 20, 10, 15, 10 or 3 for controller modes 0, 1, 2, 3-4 or other; under any other owner it replies 3. The second replies 11 under owner 11, else -1. Both then return to the previous screen.
 * @return always 0.
 * @note Any other focused element does nothing further.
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
 * Cancels the match menu and returns to the screen below.
 * @behavior Marks the event handled, replies 11 when the previous screen owner is 11 and -1 otherwise, then returns to the previous screen.
 * @return always 0.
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
 * Routes a match menu event to its handler from the match menu table.
 * @behavior Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param eventObject widget the event targets; MUST NOT be null when a row matches the event.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param eventExtra third event argument, passed through.
 * @return the handler's result, or 0 when no row matches.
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
 * Routes a match menu event to its handler from the match menu table.
 * @behavior Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param eventObject widget the event targets; MUST NOT be null when a row matches the event.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param eventExtra third event argument, passed through.
 * @return the handler's result, or 0 when no row matches.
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
 * Routes a match menu event to its handler from the German match menu table.
 * @behavior Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param eventObject widget the event targets; MUST NOT be null when a row matches the event.
 * @param eventId event identifier to match.
 * @param eventPayload first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param eventExtra third event argument, passed through.
 * @return the handler's result, or 0 when no row matches.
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
 * Routes a match menu event to its handler from the match menu table.
 * @behavior Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param pThis widget the event targets; MUST NOT be null when a row matches the event.
 * @param event event identifier to match.
 * @param eventPayload first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param eventExtra third event argument, passed through.
 * @return the handler's result, or 0 when no row matches.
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
