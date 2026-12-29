#include "Common/runtime_declarations.h"
#include "Ui/XFiles/x_stdio.h"
#include "Smp/smp_slider.h"
#include "Common/pakqueuestate.h"
#include "Frontend/frontend_dispatchplayercountevent.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Menu/menu_advancefademeter.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/playercount.h"
#include "Frontend/node.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit FRONTEND_INCREASEPLAYERCOUNT_DATA.CPP */
const unsigned char s_playerCountFormatStorage[] = {
    0x25, 0x64, 0x00,
#if defined(VERSION_EU_X)
    /* Retained suffix at 800E9373; total storage ends at 800E9380. */
    0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x0F, 0x00,
#endif
#if defined(VERSION_DE)
    /* Retained suffix at 800DDB33; total storage ends at 800DDB40. */
    0x7C, 0x00, 0x42, 0xE2, 0xC0, 0x00, 0x42, 0xE3, 0x1C, 0x00, 0x42, 0xE3, 0x74,
#endif
#if defined(VERSION_EU)
    0xD3,
#endif
#if defined(VERSION_US)
    0x00,
#endif
#if defined(VERSION_US_REV1)
    0x10,
#endif
};

/* unit FRONTEND_CREATEPLAYERCOUNTSCREENDE.CPP */
#if defined(VERSION_DE)

/**
 * Builds the German player count screen with a count that starts at 1.
 * @behavior Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 916's alpha, points widget 919 at the count text and formats 1 into it.
 * @param root root widget of the screen.
 * @return always 0.
 */
s32 Frontend_CreatePlayerCountScreenDe(s32 root) {
    MenuWidget *part;
    g_playerCountScreen = (struct PlayerCountScreenState *)Cache_AllocateMemory(36);
    Tsmos_ActivateControllerState();
    g_playerCountScreen->menu = SmpFade_CreateFadeWidget(914, 915);
    SmpSlider_EnableTransition(g_playerCountScreen->menu);
    SmpButton_WrapButtonWidget(918);
    part = (MenuWidget *)Node_FindWidgetByResourceId(root, 916);
    g_playerCountScreen->window = part;
    part->alpha = 0xF;
    g_playerCountScreen->button = SmpFlicker_CreateFlickerWidget(917, 110);
    g_playerCountScreen->delay = 3;
    part = (MenuWidget *)Node_FindWidgetByResourceId(root, 919);
    part->text = g_playerCountScreen->text;
    g_playerCountScreen->value = 1;
    XStdio_FormatBuffer(g_playerCountScreen->text, s_playerCountFormat, 1);
    return 0;
}
#endif

/* unit FRONTEND_CREATEPLAYERCOUNTSCREENEU.CPP */
#if defined(VERSION_EU)

/**
 * Builds the European player count screen with a count that starts at 1.
 * @behavior Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 922's alpha, points widget 925 at the count text and formats 1 into it.
 * @param window root widget of the screen.
 * @return always 0.
 */
s32 Frontend_CreatePlayerCountScreenEu(void *window) {
    MenuWidget *item;
    void *title;

    g_playerCountScreen = Cache_AllocateMemory(36);
    Tsmos_ActivateControllerState();
    title = SmpFade_CreateFadeWidget(920, 921);
    g_playerCountScreen->menu = title;
    SmpSlider_EnableTransition(title);
    SmpButton_WrapButtonWidget(924);
    item = Node_FindWidgetByResourceId(window, 922);
    g_playerCountScreen->window = item;
    item->alpha = 15;
    g_playerCountScreen->button = SmpFlicker_CreateFlickerWidget(923, 110);
    g_playerCountScreen->delay = 3;
    item = Node_FindWidgetByResourceId(window, 925);
    item->text = g_playerCountScreen->text;
    g_playerCountScreen->value = 1;
    XStdio_FormatBuffer(g_playerCountScreen->text, s_playerCountFormat, 1);
    return 0;
}
#endif

/* unit FRONTEND_CREATECOURSEOPTIONSMENU.CPP */
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_EU_X)

/**
 * Builds the EU-X player count screen with a count that starts at 1.
 * @behavior Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 926's alpha, points widget 929 at the count text and formats 1 into it.
 * @param window root widget of the screen.
 * @return always 0.
 */
s32 Frontend_CreatePlayerCountScreenEux(void *window) {
    MenuWidget *item;
    void *title;

    g_playerCountScreen = Cache_AllocateMemory(36);
    Tsmos_ActivateControllerState();
    title = SmpFade_CreateFadeWidget(924, 925);
    g_playerCountScreen->menu = title;
    SmpSlider_EnableTransition(title);
    SmpButton_WrapButtonWidget(928);
    item = Node_FindWidgetByResourceId(window, 926);
    g_playerCountScreen->window = item;
    item->alpha = 15;
    g_playerCountScreen->button = SmpFlicker_CreateFlickerWidget(927, 110);
    g_playerCountScreen->delay = 3;
    item = Node_FindWidgetByResourceId(window, 929);
    item->text = g_playerCountScreen->text;
    g_playerCountScreen->value = 1;
    XStdio_FormatBuffer(g_playerCountScreen->text, s_playerCountFormat, 1);
    return 0;
}
#endif

/* unit FRONTEND_CREATEPLAYERCOUNTSCREEN.CPP */
#if defined(VERSION_US) || defined(VERSION_US_REV1)
/* Builds screen state g_playerCountScreen: allocates 0x24 bytes, sets up the handle for resources
   0x398/0x399, loads resource 0x39C, wires up windows 0x39A and 0x39D, the 0x39B button and
   the delay, and formats s_playerCountFormat into the state's text buffer through XStdio_FormatBuffer. */

#define PLAYERCOUNT_VIEW_US ((struct PlayerCountScreenState *)g_playerCountScreen)

/**
 * Builds the US player count screen with a count that starts at 1.
 * @behavior Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 922's alpha, points widget 925 at the count text and formats 1 into it.
 * @param screenData root widget of the screen, passed as an integer address.
 * @return always 0.
 */
s32 Frontend_CreatePlayerCountScreen(s32 screenData) {
    struct PlayerCountScreenState *state;
    s32 handle;
    struct MenuWidget *node;
    void *text;

    g_playerCountScreen = (SettingsScreenState *)Cache_AllocateMemory(36);
    Tsmos_ActivateControllerState();
    handle = SmpFade_CreateFadeWidget(920, 921);
    state = PLAYERCOUNT_VIEW_US;
    state->menu = handle;
    SmpSlider_EnableTransition(handle);
    SmpButton_WrapButtonWidget(924);
    node = (struct MenuWidget *) Node_FindWidgetByResourceId((void *) screenData, 922);
    state = PLAYERCOUNT_VIEW_US;
    state->window = node;
    node->alpha = 15;
    handle = SmpFlicker_CreateFlickerWidget(923, 110);
    state = PLAYERCOUNT_VIEW_US;
    state->button = handle;
    state->delay = 3;
    node = (struct MenuWidget *) Node_FindWidgetByResourceId((void *) screenData, 925);
    state = PLAYERCOUNT_VIEW_US;
    text = &state->text;
    node->text = text;
    state->value = 1;
    XStdio_FormatBuffer(text, s_playerCountFormat, 1);
    return 0;
}
#endif

/* unit FRONTEND_UPDATEPLAYERCOUNTSCREEN.CPP */
/**
 * Releases the player count screen.
 * @behavior Frees g_playerCountScreen and clears the pointer.
 * @return always 0.
 */
s32 Frontend_DestroyPlayerCountScreen(void) {
    Cache_FreeMemory(g_playerCountScreen);
    g_playerCountScreen = 0;
    return 0;
}

/**
 * Runs the player count screen for one frame and leaves it when its exit transition ends.
 * @behavior While a screen mode change is pending it only deactivates controller input. Otherwise transition mode 3 scrolls the list up one pixel every third call, wrapping at the bottom, and mode 4 switches to the stored target screen, or returns to the previous screen for -1.
 * @return always 0.
 */
s32 Frontend_UpdatePlayerCountScreen(void) {
    s32 result;

    if (g_selectionMessageStage >= 2) {
        Tsmos_DeactivateControllerState();
        return 0;
    }
    Tsmos_ActivateControllerState();
    switch (result = SmpSlider_GetTransitionMode(((SettingsScreenState *)g_playerCountScreen)->head.menu)) {
    case 3:
        if (--((SettingsScreenState *)g_playerCountScreen)->head.delay <= 0) {
            ((SettingsScreenState *)g_playerCountScreen)->head.list->y--;
            if (((SettingsScreenState *)g_playerCountScreen)->head.list->y + ((SettingsScreenState *)g_playerCountScreen)->head.list->height < 0) {
                ((SettingsScreenState *)g_playerCountScreen)->head.list->y = ((SettingsScreenState *)g_playerCountScreen)->head.menu->list->height;
            }
            ((SettingsScreenState *)g_playerCountScreen)->head.delay = result;
        }
        break;
    case 4:
        MarkMenuEventHandled();
        if (((SettingsScreenState *)g_playerCountScreen)->head.target != -1) {
            SmXlate_SwitchScreen(((SettingsScreenState *)g_playerCountScreen)->head.target);
            return 0;
        }
        Menu_ReturnToPreviousScreen();
        break;
    default:
        return 0;
    }
    return 0;
}

/**
 * Accepts the chosen player count, enables that many player slots and starts leaving for screen 7.
 * @behavior Consumes the menu event, stores target screen 7, starts exit transition 2, and for each of the first count players sets enabled and slot, creating a profile with Player_InitializeProfileSlot where the player has none.
 * @return always 0.
 */
int Frontend_ConfirmPlayerCount(void) {
    int i;
    PlayerSettings *slot;

    MarkMenuEventHandled();
    ((SettingsScreenState *)g_playerCountScreen)->head.target = 7;
    SmpSlider_SetTransitionMode(((SettingsScreenState *)g_playerCountScreen)->head.menu, 2);
    for (i = 0; i < ((SettingsScreenState *)g_playerCountScreen)->count; i++) {
        slot = &g_playerSettings[i];
        slot->enabled = 1;
        slot->slot = i;
        if (g_profileSlotIndices[i][0] < 0) {
            Player_InitializeProfileSlot(i);
        }
    }
    return 0;
}

/**
 * Leaves the player count screen without accepting a count.
 * @behavior Consumes the menu event, stores target -1 so the screen returns to the previous one, and starts exit transition 2.
 * @return always 0.
 */
s32 Frontend_CancelPlayerCount(void) {
    SettingsScreenState *state;

    MarkMenuEventHandled();
    state = g_playerCountScreen;
    state->head.target = -1;
    SmpSlider_SetTransitionMode(state->head.menu, 2);
    return 0;
}

/**
 * Raises the player count by one when another connected controller can take the new seat.
 * @behavior On a press, consumes the event and increments the count if the controller at index count is connected and count is below the connected total. It then reformats the count text and plays sound 3713, whether or not the count changed.
 * @param menuObject unused.
 * @param unusedEvent unused.
 * @param unusedContext unused.
 * @param press press state; only 1 acts.
 * @return always 0.
 */
s32 Frontend_IncreasePlayerCount(void *menuObject, void *unusedEvent, void *unusedContext, s32 press) {
    SettingsScreenState *object;

    if (press != 1) {
        return 0;
    }
    MarkMenuEventHandled();
    if (Control_IsControllerConnected(((SettingsScreenState *)g_playerCountScreen)->count) == press) {
        object = g_playerCountScreen;
        if (object->count < Control_CountConnectedControllers()) {
            ((SettingsScreenState *)g_playerCountScreen)->count++;
        }
    }
    XStdio_FormatBuffer(g_playerCountScreen->text, s_playerCountFormat, ((SettingsScreenState *)g_playerCountScreen)->count);
    SoundElement_PlayFlatSound(3713);
    return 0;
}

/**
 * Lowers the player count by one, stopping at 1.
 * @behavior On a press, consumes the event, decrements a count of 2 or more, reformats the count text and plays sound 3713, whether or not the count changed.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth press state; only 1 acts.
 * @return always 0.
 */
s32 Frontend_DecreasePlayerCount(void *first, void *second, void *third, s32 fourth) {
    s32 value;

    if (fourth != 1) {
        return 0;
    }
    MarkMenuEventHandled();
    value = ((SettingsScreenState *)g_playerCountScreen)->count;
    if (value >= 2) {
        ((SettingsScreenState *)g_playerCountScreen)->count = value - 1;
    }
    XStdio_FormatBuffer(g_playerCountScreen->text, s_playerCountFormat, ((SettingsScreenState *)g_playerCountScreen)->count);
    SoundElement_PlayFlatSound(3713);
    return 0;
}

/**
 * Routes a player count screen event to the first table handler that matches it.
 * @behavior Walks the parallel tables g_playerCountEventIds, g_playerCountEventActorKinds and g_playerCountEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.
 * @param widget menu widget the event targets; MUST NOT be null.
 * @param eventId event identifier to match.
 * @param eventData0 first argument forwarded to the handler.
 * @param eventData1 second argument forwarded to the handler.
 * @param eventData2 third argument forwarded to the handler.
 * @return the handler's result, or 0 when no row matches.
 */
s32 Frontend_DispatchPlayerCountEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    PlayerCountEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_playerCountEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_playerCountEventHandlers;
        index = 0;
        do {
            if (g_playerCountEventIds[index][0] == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_playerCountEventActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
