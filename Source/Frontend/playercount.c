#include "Common/runtime_declarations.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Ui/XFiles/x_stdio.h"
#include "Smp/smp_slider.h"
#include "Common/pakqueuestate.h"
#include "Frontend/frontend_dispatchplayercountevent.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Menu/menu_advancefademeter.h"
#include "Engine/Audio/T2SoundElement.h"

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
 * Builds the German player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.
 * @param root root widget of the screen.
 * @return always zero.
 * @behavior Builds the German player count screen with a count readout that starts at 1.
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
 * Builds the European player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.
 * @param window root widget of the screen.
 * @return always zero.
 * @behavior Builds the European player count screen with a count readout that starts at 1.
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
 * Builds the EU-X player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.
 * @param window root widget of the screen.
 * @return always zero.
 * @behavior Builds the EU-X player count screen with a count readout that starts at 1.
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
 * Builds the player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.
 * @param screenData root widget of the screen.
 * @return always zero.
 * @behavior Builds the player count screen with a count readout that starts at 1.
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
 * Frees the player count screen state and clears the pointer to it.
 * @return always zero.
 * @behavior Closes the player count screen and releases its memory.
 */
s32 Frontend_DestroyPlayerCountScreen(void) {
    Cache_FreeMemory(g_playerCountScreen);
    g_playerCountScreen = 0;
    return 0;
}

/**
 * Runs the player count screen each frame: scrolls its list while shown and, when the exit transition ends, switches to the stored screen or returns to the previous one.
 * @return always zero.
 * @behavior Steps the player count screen once per frame. When the exit transition ends the game goes to the stored screen or back to the previous one.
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
 * Confirms the chosen player count: targets screen 7, starts the exit transition and enables the requested player slots, creating missing profiles.
 * @return always zero.
 * @behavior Accepts the shown player count. It enables that many player slots, creating profiles for any that lack one, and starts leaving the screen.
 */
int Frontend_ConfirmPlayerCount(void) {
    int i;
    Shared_PlayerSettingsRecord *slot;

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
 * Marks the event handled, flags the screen as cancelled and starts its exit transition.
 * @return always zero.
 * @behavior Cancels the player count choice, consumes the event and starts leaving the screen.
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
 * On a press, raises the player count while the next controller is connected and below the connected total, then updates the readout and plays a sound.
 * @param menuObject unused menu object.
 * @param unusedEvent unused event identifier.
 * @param unusedContext unused event data.
 * @param press press state, only 1 acts.
 * @return always zero.
 * @behavior Raises the shown player count by one when a controller is connected for the next player. The readout updates and a sound plays.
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
 * On a press, lowers the player count by one while it is at least 2, then updates the readout and plays a sound.
 * @param first unused.
 * @param second unused.
 * @param third unused.
 * @param fourth press state, only 1 acts.
 * @return always zero.
 * @behavior Lowers the shown player count by one, never below two. The readout updates and a sound plays.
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
 * Calls the player count handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a player count event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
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
            if (g_playerCountEventIds[index].value == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_playerCountEventActorKinds[index].value;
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
