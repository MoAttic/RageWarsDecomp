#include "Common/playerprofiles.h"
#include "Common/menu_model_preview.h"
struct MenuWidget;
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/stream.h"
#include "Common/frontend_clock_state.h"
#include "Frontend/profilereset.h"
#include "Frontend/node.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

#if defined(VERSION_EU_X)
#include "Ai/playerprofile.h"
/**
 * Builds the EU-X profile reset screen, which clears all match and local profile state.
 * @behavior Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.
 * @param tree root widget of the screen; MUST contain widget 923.
 * @return always 0.
 */
s32 Frontend_CreateProfileResetScreenExtended(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    PlayerSettings *record;
    Shared_MenuObject *object;

    g_profileResetScreen = Cache_AllocateMemory(sizeof(*g_profileResetScreen));
    object = &g_playerViewRenderContext.object;
    Pools_ResetActorPools(object, 0);
    Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
    Scene_LoadLevelResources(&g_world, 0, 0);
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    Frontend_RequestScreenMode(0);
    i = 7;
    Tsmos_DeactivateControllerState();
    record = &object->playerSettings[7];
    do {
        record->enabled = 0;
        i--;
        record--;
    } while (i >= 0);
    g_profileResetScreen->widget = Node_FindWidgetByResourceId(tree, 923);
    g_profileResetScreen->phase = 0;
    settings = &g_gameSettings;
    settings->laps = 10;
    settings->players = 10;
    for (i = 0; i < 4; i++) {
        Player_InitializeProfile(&g_localPlayerProfiles[i]);
    }
    Tsmos_SetIdleTimer(0.0f);
    return 0;
}
#endif

/* unit FRONTEND_CREATEPROFILERESETSCREEN.CPP */
#if defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Builds the US profile reset screen, which clears all match and local profile state.
 * @behavior Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.
 * @param tree root widget of the screen; MUST contain widget 919.
 * @return always 0.
 */
s32 Frontend_CreateProfileResetScreen(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    PlayerSettings *record;
    Shared_MenuObject *object;

    g_profileResetScreen = Cache_AllocateMemory(sizeof(*g_profileResetScreen));
    object = &g_playerViewRenderContext.object;
    Pools_ResetActorPools(object, 0);
    Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
    Scene_LoadLevelResources(&g_world, 0, 0);
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    Frontend_RequestScreenMode(0);
    i = 7;
    Tsmos_DeactivateControllerState();
    record = &object->playerSettings[7];
    do {
        record->enabled = 0;
        i--;
        record--;
    } while (i >= 0);
    g_profileResetScreen->widget = Node_FindWidgetByResourceId(tree, 919);
    g_profileResetScreen->phase = 0;
    settings = &g_gameSettings;
    settings->laps = 10;
    settings->players = 10;
    for (i = 0; i < 4; i++) {
        Player_InitializeProfile(&g_localPlayerProfiles[i]);
    }
    Tsmos_SetIdleTimer(0.0f);
    return 0;
}
#endif

/* unit FRONTEND_CREATEPROFILERESETSCREENGERMAN.CPP */
#if defined(VERSION_DE)
#include "Ai/playerprofile.h"

/**
 * Builds the German profile reset screen, which clears all match and local profile state.
 * @behavior Allocates g_profileResetScreen, resets the actor and player pools, loads level 0, requests screen mode 0, deactivates controller input, disables all eight player slots, sets laps and players to 10, clears the four local profiles and the idle timer.
 * @param tree root widget of the screen; MUST contain widget 913.
 * @return always 0.
 */
s32 Frontend_CreateProfileResetScreenGerman(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    PlayerSettings *record;
    Shared_MenuObject *object;

    g_profileResetScreen = Cache_AllocateMemory(sizeof(*g_profileResetScreen));
    object = &g_playerViewRenderContext.object;
    Pools_ResetActorPools(object, 0);
    Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
    Scene_LoadLevelResources(&g_world, 0, 0);
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    Frontend_RequestScreenMode(0);
    i = 7;
    Tsmos_DeactivateControllerState();
    record = &object->playerSettings[7];
    do {
        record->enabled = 0;
        i--;
        record--;
    } while (i >= 0);
    g_profileResetScreen->widget = Node_FindWidgetByResourceId(tree, 913);
    g_profileResetScreen->phase = 0;
    settings = &g_gameSettings;
    settings->laps = 10;
    settings->players = 10;
    for (i = 0; i < 4; i++) {
        Player_InitializeProfile(&g_localPlayerProfiles[i]);
    }
    Tsmos_SetIdleTimer(0.0f);
    return 0;
}
#endif

/* Releases the object g_profileResetScreen holds through Cache_FreeMemory, clears g_profileResetScreen and returns zero. */

/**
 * Releases the profile reset screen.
 * @behavior Frees g_profileResetScreen and clears the pointer.
 * @return always 0.
 */
s32 Frontend_FreeProfileResetScreen(void) {
    Cache_FreeMemory(g_profileResetScreen);
    g_profileResetScreen = 0;
    return 0;
}

/**
 * Fades the reset screen's highlight widget in and out.
 * @behavior Does nothing while a screen mode change is pending. Otherwise activates controller input, adds phaseStep to the pulse phase and sets the widget alpha to 150 + 100 * cos(phase * 0.005), a range of 50 to 250.
 * @param element unused.
 * @param eventId unused.
 * @param phaseStep amount added to the pulse phase.
 * @return always 0.
 */
s32 Frontend_PulseProfileResetWidget(s32 element, s32 eventId, s32 phaseStep) {
    if (g_selectionMessageStage >= 2) {
        return 0;
    }
    Tsmos_ActivateControllerState();
    g_profileResetScreen->phase += phaseStep;
    g_profileResetScreen->widget->alpha = (u32)(Math_Cosf(g_profileResetScreen->phase * 0.005f) * 100.0f + 150.0f);
    return 0;
}

/**
 * Leaves the reset screen for screen 3 when the confirm input arrives.
 * @behavior For an event of kind 3 with value 13, consumes the menu event and switches to screen 3. Every other input does nothing.
 * @param first unused.
 * @param second unused.
 * @param event event word whose high 16 bits give the event kind.
 * @param value input code; only 13 acts.
 * @return always 0.
 */
s32 Frontend_HandleProfileResetConfirm(void *first, void *second, u32 event, s32 value) {
    if ((event >> 16) == 3) {
        if (value != 13) {
            return 0;
        }
        MarkMenuEventHandled();
        SmXlate_SwitchScreen(3);
    }
    return 0;
}

/**
 * Consumes a menu event on the reset screen without acting on it.
 * @behavior Marks the current menu event as handled.
 * @return always 0.
 */
s32 Frontend_AcknowledgeProfileResetEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Fills a handler slot that takes no action.
 * @behavior Changes no state and does not mark the event as handled.
 * @return always 0.
 */
s32 ProfileReset_ReturnUnhandledEvent(void) {
    return 0;
}

/**
 * Routes a profile reset screen event to the first table handler that matches it.
 * @behavior Walks the parallel event id, actor kind and handler tables until a null handler. A row matches on equal event id and on the widget's kind or the wildcard 30000; its handler is called, with that handler's side effects.
 * @param widget widget the event targets; MUST NOT be null.
 * @param eventId event identifier to match.
 * @param eventData0 first argument forwarded to the handler.
 * @param eventData1 second argument forwarded to the handler.
 * @param eventData2 third argument forwarded to the handler.
 * @return the handler's result, or 0 when no row matches.
 * @note The EU build reads its event ids from g_profileResetEventIdsEu.
 */
s32 Frontend_DispatchProfileResetEvent(MenuWidget *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    char *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_profileResetEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_profileResetEventHandlers;
        index = 0;
        do {
#if defined(VERSION_EU)
            if (g_profileResetEventIdsEu[index][0] == eventId) {
#else
            if (g_profileResetEventIds[index][0] == eventId) {
#endif
                actor_kind = widget->resource;
                table_kind = g_profileResetEventActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(MenuEventHandler *)entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            index++;
        } while (*(MenuEventHandler *)entry != 0);
    }
    return 0;
}
