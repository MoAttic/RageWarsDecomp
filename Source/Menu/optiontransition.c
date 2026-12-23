#include "Common/aiprofile.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/menuimage.h"
#include "Menu/menu.h"
#include "Data/Ovltbl/menu_drawoptionsimagetransition_data.h"
#include "Frontend/menu_image.h"
#include "Common/statepair.h"
#include "Menu/event.h"
#include "Frontend/frontend.h"
#include "types.h"
struct MenuWidget;
#include "SmpOverlay/smp_overlay.h"
#include "Menu/Optiontransition/optiontransition_symbols.h"
#include "Menu/optiontransition.h"
#include "Control/control_cycleactorsnapshotmode.h"

/**
 * Creates the image transition of the options menu.
 * @return zero.
 * @behavior Allocates the transition record and loads the menu image in its starting state.
 */
s32 Menu_CreateOptionsImageTransition(void) {
    s32 *record = Cache_AllocateMemory(36);
    g_optionsImageTransition = record;
    record[7] = 0;
    record[8] = 0;
    Frontend_InitMenuImage(record, 103, 0, 0, 0);
    return 0;
}

/* Dispatches event event through this file's 12-byte handler table, whose rows hold an event at g_optionsTransitionEventCodes, an actor kind at g_optionsTransitionActorKinds and a handler at g_optionsTransitionEventCallbacks: the first row whose event equals event and whose kind equals the actor's input kind, or is the wildcard 0x7530, receives all five arguments and its result is returned; with no such row, or an empty table, the result is zero. */
/**
 * Destroys the image transition of the options menu.
 * @return zero.
 * @behavior Frees the transition record so no record remains.
 */
s32 Menu_DestroyOptionsImageTransition(void) {
    Cache_FreeMemory(g_optionsImageTransition);
    g_optionsImageTransition = 0;
    return 0;
}

/**
 * Draws the image transition of the options menu.
 * @param element menu element, not used.
 * @param eventId event id, not used.
 * @param event draw event code.
 * @return zero.
 * @behavior Draws and advances the image only on event 1 while the transition runs.
 */
s32 Menu_DrawOptionsImageTransition(s32 element, s32 eventId, s32 event) {
    if (event == 1) {
        if (Frontend_GetMenuImageState(g_optionsImageTransition) != 1) {
            return 0;
        }
        Frontend_DrawMenuImage(g_optionsImageTransition);
        Frontend_AdvanceMenuImageTransition(g_optionsImageTransition);
        if (Frontend_GetMenuImageState(g_optionsImageTransition) != 2) {
            return 0;
        }
#if defined(VERSION_DE)
        Menu_ReleaseOptionsScene();
#else

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Menu_ReleaseOptionsScene
#else
Menu_ReleaseOptionsScene_Optiontransition
#endif
();
#endif
        Stage_StartConfiguredMatch();
        Control_SetControllerMode(1);
    }
    return 0;
}

/**
 * Starts the image transition of the options menu.
 * @return zero.
 * @behavior Does nothing while the transition already runs. Otherwise it activates the controller state and starts the transition.
 */
s32 Menu_StartOptionsImageTransition(void) {
    s32 one = 1;

    if (Frontend_GetMenuImageState(g_optionsImageTransition) == one) {
        return 0;
    }
    Tsmos_ActivateControllerState();
    if (g_optionsImageTransition[8] != one) {
        return 0;
    }
    Tsmos_DeactivateControllerState();
    if (g_gameSettings.controllerMode == 0) {
        Cinema_ReleaseSequenceContext();
        ScenarioSetup_ResetSelectionIndicators();
    }
    Frontend_StartMenuImageTransition(g_optionsImageTransition);
    return 0;
}

/**
 * Handles a request to start the options transition.
 * @param first not used.
 * @param second not used.
 * @param event event word.
 * @param value event value.
 * @return zero.
 * @behavior Marks the event handled and requests the transition for event type 3 with value 11.
 */
s32 Menu_HandleOptionsTransitionRequest(void *first, void *second, u32 event, s32 value) {
    if ((event >> 16) == 3 && value == 11) {
        MarkMenuEventHandled();
        g_optionsImageTransition[8] = 1;
    }
    return 0;
}

/**
 * Requests the options image transition.
 * @return zero.
 * @behavior Sets the request flag that the next update acts on.
 */
s32 Menu_RequestOptionsImageTransition(void) {
    g_optionsImageTransition[8] = 1;
    return 0;
}

/**
 * Swallows an event on the options transition.
 * @return zero.
 * @behavior Marks the event as handled so nothing else reacts to it.
 */
s32 Menu_ConsumeOptionsTransitionEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Routes an event to the options transition handlers.
 * @param object actor that received the event.
 * @param event event kind.
 * @param eventData first event value.
 * @param eventValue second event value.
 * @param eventContext third event value.
 * @return the result of the handler that took the event, or zero.
 * @behavior Looks for a handler that matches the actor and event kind and passes the event to the first match.
 */
s32 Menu_DispatchOptionsTransitionEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_optionsTransitionEventCallbacks != 0) {
        wildcard = 30000;
        entry = (char *)&g_optionsTransitionEventCallbacks;
        offset = 0;
        do {
            if (((s32 *) (((char *) (&g_optionsTransitionEventCodes)) + offset))[0] == event) {
                actor_kind = ((struct MenuWidget *) ((char *) object))->resource;
                table_kind = ((s32 *) (((char *) (&g_optionsTransitionActorKinds)) + offset))[0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(object, event, eventData, eventValue, eventContext);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}

#if defined(VERSION_DE)
struct {
    void * g_optionsImageTransition;
} k_MenuDrawoptionsimagetransitionZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuDrawoptionsimagetransitionZeroWordsSizeCheck[(sizeof(k_MenuDrawoptionsimagetransitionZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_EU)
struct {
    void * g_optionsImageTransition;
} k_MenuDrawoptionsimagetransitionZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuDrawoptionsimagetransitionZeroWordsSizeCheck[(sizeof(k_MenuDrawoptionsimagetransitionZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_EU_X)
struct {
    void * g_optionsImageTransition;
} k_MenuDrawoptionsimagetransitionZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuDrawoptionsimagetransitionZeroWordsSizeCheck[(sizeof(k_MenuDrawoptionsimagetransitionZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US)
struct {
    void * g_optionsImageTransition;
} k_MenuDrawoptionsimagetransitionZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuDrawoptionsimagetransitionZeroWordsSizeCheck[(sizeof(k_MenuDrawoptionsimagetransitionZeroWords) == 4) ? 1 : -1];
#endif
#if defined(VERSION_US_REV1)
struct {
    void * g_optionsImageTransition;
} k_MenuDrawoptionsimagetransitionZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuDrawoptionsimagetransitionZeroWordsSizeCheck[(sizeof(k_MenuDrawoptionsimagetransitionZeroWords) == 4) ? 1 : -1];
#endif

#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_DE)
struct {
    ResidentEventHandlerEntry handlers[8];
    u32 retainedEventWords[3];
} g_optiontransitionRecord __attribute__((aligned(4))) = {
    { { 3590, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1120) }, { 3587, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1192) }, { 2, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1628) }, { 1, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1604) }, { 3594, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1240) }, { 3592, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1392) }, { 10, 25, (ResidentEventHandler)(void *)(addrLow_Menu_DispatchPakActionEvent + 1532) }, { 0, 0, (ResidentEventHandler)0 } },
    { 0x00000000, 0x00000000, 0x00000E08 }
};
#endif
#if defined(VERSION_EU)
struct {
    ResidentEventHandlerEntry handlers[8];
    u32 retainedInstructionWords[3];
} g_optiontransitionRecord __attribute__((aligned(4))) = {
    { { 3590, 25, (ResidentEventHandler)(void *)&addrLow_Menu_CreateOptionsImageTransition }, { 3587, 25, (ResidentEventHandler)(void *)&addrLow_Menu_DestroyOptionsImageTransition }, { 2, 25, (ResidentEventHandler)(void *)&addrLow_Menu_ConsumeOptionsTransitionEvent }, { 1, 25, (ResidentEventHandler)(void *)&addrLow_Menu_RequestOptionsImageTransition }, { 3594, 25, (ResidentEventHandler)(void *)&addrLow_Menu_DrawOptionsImageTransition }, { 3592, 25, (ResidentEventHandler)(void *)&addrLow_Menu_StartOptionsImageTransition }, { 10, 25, (ResidentEventHandler)(void *)&addrLow_Menu_HandleOptionsTransitionRequest }, { 0, 0, (ResidentEventHandler)0 } },
    { 0xA702000C, 0x001A1402, 0x30410008 }
};
#endif
#if defined(VERSION_EU_X)
ResidentEventHandlerEntry g_optiontransitionRecord[9] = {
    { 3590, 25, ResidentCodeOffset(Menu_CreateOptionsImageTransition) }, { 3587, 25, ResidentCodeOffset(Menu_DestroyOptionsImageTransition) }, { 2, 25, ResidentCodeOffset(Menu_ConsumeOptionsTransitionEvent) }, { 1, 25, ResidentCodeOffset(Menu_RequestOptionsImageTransition) }, { 3594, 25, ResidentCodeOffset(Menu_DrawOptionsImageTransition) }, { 3592, 25, ResidentCodeOffset(Menu_StartOptionsImageTransition) }, { 10, 25, ResidentCodeOffset(Menu_HandleOptionsTransitionRequest) }, { 0, 0, (ResidentEventHandler)0 },
    { 2, 19, ResidentCodeOffset(PAKInterface_HandlePlayerPanelBack) }
};
#endif
#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US)
ResidentEventHandlerEntry g_MenuDrawoptionsimagetransitionEncodedWords[8] = {
    { 3590, 25, (ResidentEventHandler)(void *)&g_menu_CreateOptionsImageTransitionEntry }, { 3587, 25, (ResidentEventHandler)(void *)&g_menu_DestroyOptionsImageTransitionEntry }, { 2, 25, (ResidentEventHandler)(void *)&g_menu_ConsumeOptionsTransitionEventEntry }, { 1, 25, (ResidentEventHandler)(void *)&g_menu_RequestOptionsImageTransitionEntry }, { 3594, 25, (ResidentEventHandler)(void *)&g_menu_DrawOptionsImageTransitionEntry }, { 3592, 25, (ResidentEventHandler)(void *)&g_menu_StartOptionsImageTransitionEntry }, { 10, 25, (ResidentEventHandler)(void *)&g_menu_HandleOptionsTransitionRequestEntry }, { 0, 0, (ResidentEventHandler)0 }
};
#endif
#if defined(VERSION_US_REV1)
ResidentEventHandlerEntry g_MenuDrawoptionsimagetransitionEncodedWords[8] = {
    { 3590, 25, (ResidentEventHandler)(void *)&g_menu_CreateOptionsImageTransitionEntry }, { 3587, 25, (ResidentEventHandler)(void *)&g_menu_DestroyOptionsImageTransitionEntry }, { 2, 25, (ResidentEventHandler)(void *)&g_menu_ConsumeOptionsTransitionEventEntry }, { 1, 25, (ResidentEventHandler)(void *)&g_menu_RequestOptionsImageTransitionEntry }, { 3594, 25, (ResidentEventHandler)(void *)&g_menu_DrawOptionsImageTransitionEntry }, { 3592, 25, (ResidentEventHandler)(void *)&g_menu_StartOptionsImageTransitionEntry }, { 10, 25, (ResidentEventHandler)(void *)&g_menu_HandleOptionsTransitionRequestEntry }, { 0, 0, (ResidentEventHandler)0 }
};
#endif
#endif

#if defined(VERSION_US_REV1)
struct {
    void * previousHandler;
    s32 event;
    s32 actorKind;
} g_pakProfileInputHandlerLink __attribute__((aligned(4))) = {
    (void *)&g_frontend_HandlePakProfileInputEntry,
    11,
    19
};
typedef char g_pakProfileInputHandlerLinkSizeCheck[(sizeof(g_pakProfileInputHandlerLink) == 12) ? 1 : -1];
#endif
