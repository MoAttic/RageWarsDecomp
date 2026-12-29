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
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/**
 * Allocates the image transition that leads from the options menu into a match.
 * @return Always 0.
 * @behavior Allocates 36 bytes into g_optionsImageTransition (not freed here), clears the words at indices 7 and 8
 * (index 8 is the start request) and initialises the menu image with resource 103 and zero tints.
 */
s32 Menu_CreateOptionsImageTransition(void) {
    s32 *record = Cache_AllocateMemory(36);
    g_optionsImageTransition = record;
    record[7] = 0;
    record[8] = 0;
    Frontend_InitMenuImage(record, 103, 0, 0, 0);
    return 0;
}

/**
 * Releases the options image transition.
 * @return Always 0.
 * @behavior Frees g_optionsImageTransition and sets it to null.
 */
s32 Menu_DestroyOptionsImageTransition(void) {
    Cache_FreeMemory(g_optionsImageTransition);
    g_optionsImageTransition = 0;
    return 0;
}

/**
 * Draws the running transition image and starts the match when it completes.
 * @param element Not used.
 * @param eventId Not used.
 * @param event Draw event code; only 1 has an effect.
 * @return Always 0.
 * @behavior While the image state is 1, draws the image and advances it one frame. When that completes the
 * animation (state 2), releases the options scene, starts the configured match and sets controller mode 1.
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
 * Per-frame handler that starts the image transition once it has been requested.
 * @return Always 0.
 * @behavior Does nothing while the image is running. Otherwise activates controller handling, and if the request
 * word is 1, deactivates it again, releases the cinema sequence and resets the scenario selection indicators when
 * g_gameSettings.controllerMode is 0, then starts the image animation, which plays a sound.
 * @note The request word is not cleared here.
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
 * Requests the transition when the reply value 11 arrives.
 * @param first Not used.
 * @param second Not used.
 * @param event Packed event word; its high 16 bits MUST be 3 to take effect.
 * @param value Reply value; only 11 takes effect.
 * @return Always 0.
 * @behavior On a match, marks the event handled and sets the start request word; otherwise does nothing.
 */
s32 Menu_HandleOptionsTransitionRequest(void *first, void *second, u32 event, s32 value) {
    if ((event >> 16) == 3 && value == 11) {
        MarkMenuEventHandled();
        g_optionsImageTransition[8] = 1;
    }
    return 0;
}

/**
 * Requests that the image transition start on the next update.
 * @return Always 0.
 * @behavior Sets the start request word of g_optionsImageTransition, which MUST be allocated.
 */
s32 Menu_RequestOptionsImageTransition(void) {
    g_optionsImageTransition[8] = 1;
    return 0;
}

/**
 * Swallows an event so that nothing else reacts to it.
 * @return Always 0.
 * @behavior Marks the current menu event handled.
 */
s32 Menu_ConsumeOptionsTransitionEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Routes a widget event to the options transition handler table.
 * @param object Widget that received the event; its resource id is the actor kind.
 * @param event Event code.
 * @param eventData First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventContext Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals event and whose actor kind equals the widget's resource id
 * or the wildcard 30000, passing all five arguments.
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
