#include "Common/playerprofiles.h"
#include "Frontend/frontend_dispatchprofileresetevent.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/stream.h"
#include "Common/frontend_clock_state.h"

#if defined(VERSION_EU_X)
#include "Ai/playerprofile.h"
/**
 * Builds the profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.
 * @param tree root widget of the screen.
 * @return always zero.
 * @behavior Builds the extended profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.
 */
s32 Frontend_CreateProfileResetScreenExtended(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    Shared_PlayerSettingsRecord *record;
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
 * Builds the profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.
 * @param tree root widget of the screen.
 * @return always zero.
 * @behavior Builds the profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.
 */
s32 Frontend_CreateProfileResetScreen(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    Shared_PlayerSettingsRecord *record;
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
 * Builds the German profile reset screen: resets the actor pools, player pool and level resources, disables all player slots, sets lap and player counts to 10 and clears the four local profiles.
 * @param tree root widget of the screen.
 * @return always zero.
 * @behavior Builds the German profile reset screen. Match state is cleared, every player slot is disabled and the four local profiles are wiped.
 */
s32 Frontend_CreateProfileResetScreenGerman(MenuWidget *tree) {
    s32 i;
    Shared_Game *settings;
    Shared_PlayerSettingsRecord *record;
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
 * Frees the profile reset screen state and clears the pointer to it.
 * @return always zero.
 * @behavior Closes the profile reset screen and releases its memory.
 */
s32 Frontend_FreeProfileResetScreen(void) {
    Cache_FreeMemory(g_profileResetScreen);
    g_profileResetScreen = 0;
    return 0;
}

/**
 * Advances the pulse phase and sets the highlight alpha to 150 plus 100 times the cosine of the scaled phase, unless a message screen is showing.
 * @param element unused menu element.
 * @param eventId unused event identifier.
 * @param phaseStep amount added to the pulse phase.
 * @return always zero.
 * @behavior Makes the highlight on the reset widget fade in and out each frame. The pulse pauses while a message screen is showing.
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
 * On an event of type 3 with value 13, marks the event handled and switches to screen 3.
 * @param first unused.
 * @param second unused.
 * @param event event word whose high 16 bits give the event kind.
 * @param value event value, only 13 acts.
 * @return always zero.
 * @behavior Leaves the reset screen for the main menu screen when the confirm control is pressed, and consumes the event.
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
 * Marks the menu event as handled.
 * @return always zero.
 * @behavior Swallows the event so no other handler sees it.
 */
s32 Frontend_AcknowledgeProfileResetEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Does nothing and reports the event as not handled.
 */
s32 ProfileReset_ReturnUnhandledEvent(void) {
    return 0;
}

/**
 * Calls the profile reset handler whose event matches and whose actor kind equals the widget's kind or the 30000 wildcard.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a profile reset event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
 */
s32 Frontend_DispatchProfileResetEvent(Shared_Body *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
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
            if (g_profileResetEventIdsEu[index].value == eventId) {
#else
            if (g_profileResetEventIds[index].value == eventId) {
#endif
                actor_kind = widget->kind;
                table_kind = g_profileResetEventActorKinds[index].value;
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
