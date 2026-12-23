#include "Ai/cteamselect.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Quag/N64_Eng.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Resmgr/resmgr_string_memory.h"
#include "menu.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/pakqueuestate.h"
#include "Common/pak_preview_selection.h"
#include "Frontend/archivedata.h"
#include "Common/game_session.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Ui/smp_overlay.h"
#include "Ui/ui_address_symbols.h"
#include "Ui/XFiles/x_stdio.h"
#include "Menu/Pak/profile.h"
#include "Frontend/frontend.h"
#include "Frontend/widget_drawtextwidget.h"
#include "Common/frontend_clock_state.h"
#include "Engine/session.h"

/* Allocates and zeroes an overlay node, copies the header of the owner's tree root into it, tags it as an overlay node, links it to its owner and the given value, inserts it under the root through Node_InsertWidgetBefore and records it as the owner's overlay. */

/* Unless slot index is locked, hides the node shown in that slot, finds node id under the context root through Node_FindWidgetByResourceId, shows it, and stores it in that slot or, in shared mode, in all four slots; then clears the slot's lock. */

/* Unless slot index is locked, hides the node in that slot and shows the given node through Widget_SetWidgetFlag40_EquipActivateequipmentpanel, storing it in that slot or, in shared mode, in all four slots. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/* Draws the child widget of the window with the arguments passed by value once Widget_ComputeWidgetBounds resolves the window rectangle; when the window clips its children it saves the current clip bounds, narrows them to the resolved rectangle for the draw and restores them afterwards. */

/**
 * Registers the event and draw handlers of the overlay class, 2005, with the screen manager.
 * @behavior Makes the screen manager route kind 2005 widgets to the overlay handlers.
 */
void SmpOverlay_RegisterOverlayClass(void) {
    SmSmngr_RegisterElementHandlers(2005, g_SmpOverlay_DispatchSlotEventAddress, g_SmpOverlay_DrawOverlayWidgetAddress, 3);
}

/**
 * Creates an overlay node of kind 2005 under an owner's root widget, copying the root's header, and stores it on the owner.
 * @param owner overlay owner whose root receives the node.
 * @param value value stored in the node.
 * @return the new overlay node.
 * @behavior Adds an overlay node under the owner's root widget and records it on the owner so slots can be shown through it.
 */
NodeMenuCreateOverlayNode *SmpOverlay_CreateOverlayNode(MenuOverlayOwnerView *owner, s32 value) {
    NodeMenuCreateOverlayNode *node;

    node = (NodeMenuCreateOverlayNode *)Cache_AllocateMemory(112);
    XPlus_FillBytes(node, 0, 112);
    *(Header44 *)node = *(Header44 *)owner->root;
    node->kind = 2005;
    node->flags = 8;
    node->value = value;
    node->owner = owner;
    node->tag = 31313;
    node->reservedWord = 0;
    Node_InsertWidgetBefore(owner->root, node);
    return owner->overlay = node;
}

/**
 * Shows the widget with the given id in a slot, sending lose focus to the old one and gain focus to the new one, and clears the slot's lock.
 * @param owner multi user owner holding the slots.
 * @param index slot index.
 * @param id resource id of the widget to show.
 * @behavior Puts the widget with the given id into a slot, moving focus from the previous widget to it and unlocking the slot.
 */
void SmpOverlay_ShowSlotById(MenuWidget *owner, s32 index, s32 id) {
    sm_dlmultiuser *context;
    NodeMenuShowSlotById *node;
    s32 i;

    context = (sm_dlmultiuser *)owner->child;
    if (context->locked[index] == 0) {
        if (context->shown[index] != 0) {
            Menu_RouteElementEvent(context->shown[index]->id, 16, 0, 0, 0);
        }
        node = (NodeMenuShowSlotById *)Node_FindWidgetByResourceId(context->root, id & 0xFFFF);
        Menu_RouteElementEvent(node->id, 15, 0, 0, 0);
        if (context->shared == 0) {
            context->shown[index] = node;
        } else {
            for (i = 3; i >= 0; i--) {
                context->shown[i] = node;
            }
        }
    }
    context->locked[index] = 0;
}

/* Stores a value into entry i of the slot value array of an object; SmpOverlay_GetSlotValue reads
   the parallel slot node array. */

/**
 * Stores a value in a slot array.
 * @param object slot value array.
 * @param index slot index.
 * @param value value to store.
 * @behavior Records a value for one slot of the overlay.
 */
void SmpOverlay_SetSlotValue(struct sm_dlmultiuser_t *object, s32 index, s32 value) {
    object->locked[index] = value;
}

/* Counts the non-zero entries among the first n of the slot value array of an object, n being
   the object's slot count. */

/**
 * Counts the slots whose value is not zero.
 * @param object counted slot value array.
 * @return the number of used slots.
 * @behavior Counts how many slots currently hold a nonzero value.
 */
s32 SmpOverlay_CountUsedSlots(struct sm_dlmultiuser_t *object) {
    s32 used = 0;
    s32 i;

    for (i = 0; i < object->NUsers; i++) {
        if (object->locked[i] != 0) {
            used++;
        }
    }
    return used;
}

/* Returns entry i of the slot node array of an object; SmpOverlay_SetSlotValue writes the
   parallel slot value array. */

/**
 * Reads the value stored in a slot.
 * @param object slot array.
 * @param index slot index.
 * @return the slot's node.
 * @behavior Reports what a slot currently holds.
 */
struct WidgetNode *SmpOverlay_GetSlotValue(struct sm_dlmultiuser_t *object, s32 index) {
    return (struct WidgetNode *)object->shown[index];
}

/* Returns the input id of the node held in entry i of the slot node array of an object. */

/**
 * Reads the resource id of the node in a slot.
 * @param object slot array.
 * @param index slot index.
 * @return the node's resource id.
 * @behavior Reports the resource id of the widget shown in a slot.
 */
s32 SmpOverlay_GetSlotNodeId(struct sm_dlmultiuser_t *object, s32 index) {
    return object->shown[index]->id;
}

/**
 * Shows the widget with the given id in a slot, sending lose focus to the old one and gain focus to the new one, unless the slot is locked.
 * @param context multi user context holding the slots.
 * @param index slot index.
 * @param id resource id of the widget to show.
 * @behavior Puts the widget with the given id into a slot with focus handover, but leaves a locked slot untouched.
 */
void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id) {
    NodeMenuShowSlotById *node;
    s32 i;

    if (context->locked[index] == 0) {
        if (context->shown[index] != 0) {
            Menu_RouteElementEvent(context->shown[index]->id, 16, 0, 0, 0);
        }
        node = (NodeMenuShowSlotById *)Node_FindWidgetByResourceId(context->root, id & 0xFFFF);
        Menu_RouteElementEvent(node->id, 15, 0, 0, 0);
        if (context->shared == 0) {
            context->shown[index] = node;
        } else {
            for (i = 3; i >= 0; i--) {
                context->shown[i] = node;
            }
        }
    }
}

/**
 * Shows a node in a slot by setting its highlight flag and clearing the old node's, unless the slot is locked.
 * @param context multi user context holding the slots.
 * @param index slot index.
 * @param node node to show.
 * @behavior Highlights the given node in a slot in place of the previous one, but leaves a locked slot untouched.
 */
void SmpOverlay_ShowSlotNode(sm_dlmultiuser *context, s32 index, NodeMenuShowSlotById *node) {
    s32 i;

    if (context->locked[index] == 0) {
        if (context->shown[index] != 0) {
            Widget_SetWidgetFlag40(context->shown[index], 0);
        }
        Widget_SetWidgetFlag40(node, 1);
        if (context->shared == 0) {
            context->shown[index] = node;
        } else {
            for (i = 3; i >= 0; i--) {
                context->shown[i] = node;
            }
        }
    }
}

/* Stores a value into the value field of an object; Preview_SelectPreviewModel uses it to set the field
   to one on the preview object of the structure g_profileStatisticsScreen points to. */

/**
 * Stores a value on an overlay object.
 * @param object overlay object.
 * @param value value to store.
 * @behavior Records a value on an overlay object for later reads.
 */
void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value) {
    object->value = value;
}

/**
 * Calls the overlay slot handler whose event matches and whose actor kind equals the widget's resource or any kind.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the overlay handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 SmpOverlay_DispatchSlotEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    WidgetEventHandler *handler;
    s32 offset;
    s32 wildcard;
    s32 actorKind;
    s32 tableKind;

    if (g_overlaySlotEventHandlers != 0) {
        wildcard = ANY_ACTOR_KIND;
        handler = &g_overlaySlotEventHandlers;
        offset = 0;
        do {
            if (*(s32 *)((char *)&g_overlaySlotEventIds + offset) == eventId) {
                actorKind = ((struct MenuWidget *)widget)->resource;
                tableKind = *(s32 *)((char *)&g_overlaySlotEventActorKinds + offset);
                if (tableKind == actorKind || tableKind == wildcard) {
                    return (*handler)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            handler = (WidgetEventHandler *)((char *)handler + sizeof(ResidentEventHandlerEntry));
            offset += sizeof(ResidentEventHandlerEntry);
        } while (*handler != 0);
    }
    return 0;
}

/**
 * Draws the visible label children of an overlay widget inside its clip rectangle and restores the previous clip.
 * @param widget overlay widget.
 * @param args draw context holding the origin, scale, flags and alpha.
 * @behavior Draws the visible labels of the overlay only inside its clip rectangle, then restores the earlier clip.
 */
void SmpOverlay_DrawOverlayWidget(Shared_Item *widget, Args args) {
    struct WidgetRect first;
    struct WidgetRect basis;
    struct WidgetRect value;
    struct WidgetRect transformed;
    s32 changed;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&first, &basis, widget, &args) != 0) {
        if ((widget->flags & 0x200) != 0) {
            N64Eng_GetClipBounds(&value.left, &value.top, &value.right, &value.bottom);
            transformed = value;
            Node_ClampRectToClip(&transformed, &basis);
            N64Eng_SetClipBounds(transformed.left, transformed.top,
                          transformed.right, transformed.bottom);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(widget->label, *(sm_dldc *)&args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.left, value.top, value.right, value.bottom);
        }
    }
}

/**
 * Event handler placeholder that ignores the event.
 * @return always zero.
 * @behavior Declines every event, so the event travels on to other handlers.
 */
s32 SmpOverlay_ReturnUnhandledEvent(void) {
    return 0;
}

/* Calls MarkMenuEventHandled and, for an event of kind one on a slot with no pending popup whose child is marked as showing and which has a target, passes the owner, the slot and the target to SmpOverlay_ShowSlotNode, returning zero. */

/* After MarkMenuEventHandled, forwards an event for a channel to Menu_RouteElementEvent with the channel's handler id
   (the handler's id) when the channel is not muted and has a handler;
   returns 0. */

/* Calls Cache_FreeMemory with the arguments it was given and returns zero. */

/**
 * On a press, shows the target of the child shown in an unlocked slot when the child can be followed.
 * @param owner multi user owner holding the slots.
 * @param eventId unused event identifier.
 * @param slot slot index.
 * @param kind event value, only 1 acts.
 * @return always zero.
 * @behavior Follows the link of the child shown in a slot when the player presses select, unless the slot is locked.
 */
s32 SmpOverlay_FollowChildSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind) {
    struct Child *child;

    MarkMenuEventHandled();
    if (kind != 1) {
        return 0;
    }
    if (owner->locked[(u16)slot] != 0) {
        return 0;
    }
    child = owner->shown[(u16)slot];
    if (child == 0) {
        return 0;
    }
    if (!(child->flags & 0x10)) {
        return 0;
    }
    if (child->target == 0) {
        return 0;
    }
    SmpOverlay_ShowSlotNode(owner, (u16)slot, child->target);
    return 0;
}

/**
 * On a press, shows the target of the list shown in an unlocked slot when it can be followed.
 * @param owner multi user owner holding the slots.
 * @param eventId unused event identifier.
 * @param slot slot index.
 * @param kind event value, only 1 acts.
 * @return always zero.
 * @behavior Follows the link of the list shown in a slot when the player presses select, unless the slot is locked.
 */
s32 SmpOverlay_FollowListSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind) {
    struct MenuWidget *child;

    MarkMenuEventHandled();
    if (kind != 1) {
        return 0;
    }
    if (owner->locked[(u16)slot] != 0) {
        return 0;
    }
    child = (struct MenuWidget *)owner->shown[(u16)slot];
    if (child == 0) {
        return 0;
    }
    if (!(child->flags & 0x10)) {
        return 0;
    }
    if (child->value == 0) {
        return 0;
    }
    SmpOverlay_ShowSlotNode(owner, (u16)slot, (struct NodeMenuShowSlotById *)child->value);
    return 0;
}

/**
 * On a press, shows the target of the overlay shown in an unlocked slot when it can be followed.
 * @param owner multi user owner holding the slots.
 * @param eventId unused event identifier.
 * @param slot slot index.
 * @param kind event value, only 1 acts.
 * @return always zero.
 * @behavior Follows the link of the overlay shown in a slot when the player presses select, unless the slot is locked.
 */
s32 SmpOverlay_FollowOverlaySlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind) {
    struct MenuWidget *child;

    MarkMenuEventHandled();
    if (kind != 1) {
        return 0;
    }
    if (owner->locked[(u16)slot] != 0) {
        return 0;
    }
    child = owner->shown[(u16)slot];
    if (child == 0) {
        return 0;
    }
    if (!(child->flags & 0x10)) {
        return 0;
    }
    if (child->text == 0) {
        return 0;
    }
    SmpOverlay_ShowSlotNode(owner, (u16)slot, child->text);
    return 0;
}

/**
 * On a press, shows the target of the text widget shown in an unlocked slot when it can be followed.
 * @param owner multi user owner holding the slots.
 * @param eventId unused event identifier.
 * @param slot slot index.
 * @param kind event value, only 1 acts.
 * @return always zero.
 * @behavior Follows the link of the text widget shown in a slot when the player presses select, unless the slot is locked.
 */
s32 SmpOverlay_FollowTextSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind) {
    struct MenuWidget *child;

    MarkMenuEventHandled();
    if (kind != 1) {
        return 0;
    }
    if (owner->locked[(u16)slot] != 0) {
        return 0;
    }
    child = owner->shown[(u16)slot];
    if (child == 0) {
        return 0;
    }
    if (!(child->flags & 0x10)) {
        return 0;
    }
    if (child->next == 0) {
        return 0;
    }
    SmpOverlay_ShowSlotNode(owner, (u16)slot, child->next);
    return 0;
}

/**
 * Marks the event handled and, unless the slot is muted, routes a click event to the widget shown in it.
 * @param mixer slot table holding the muted flags and widgets.
 * @param eventId unused event identifier.
 * @param channel slot index.
 * @param value event value passed on.
 * @param extra event argument passed on.
 * @return always zero.
 * @behavior Consumes a click for a slot and passes it on to the widget shown there, unless the slot is muted.
 */
int SmpOverlay_ForwardSlotEvent(Mixer *mixer, int eventId, int channel, int value, int extra) {
    MenuWidget *h;

    MarkMenuEventHandled();
    if (mixer->muted[(unsigned short)channel] != 0) {
        return 0;
    }
    h = mixer->handlers[(unsigned short)channel];
    if (h == 0) {
        return 0;
    }
    Menu_RouteElementEvent(h->resource, 1, channel, value, extra);
    return 0;
}

/**
 * Frees an overlay event object allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the overlay event object's memory to the allocator and reports zero.
 */
s32 SmpOverlay_FreeEventObject(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}


/* Calls Widget_SetWidgetFlag40_EquipActivateequipmentpanel with flag 1 on each of the list's items (the item count and item array of the list) and
   returns 0. */

/* Updates the slot-selection dialog after availability and capacity probes, choosing unavailable, empty and confirmation states or entering the requested transition. The negative probe statuses -4, -3 and -1 trigger the error transition. */

#if defined(VERSION_DE)
enum { SLOT_RESOURCE_962 = 956, SLOT_RESOURCE_966 = 961, SLOT_RESOURCE_968 = 960, SLOT_RESOURCE_971 = 964 };
#elif defined(VERSION_EU)
enum { SLOT_RESOURCE_962 = 962, SLOT_RESOURCE_966 = 966, SLOT_RESOURCE_968 = 968, SLOT_RESOURCE_971 = 971 };

#elif defined(VERSION_EU_X)
enum { SLOT_RESOURCE_962 = 967, SLOT_RESOURCE_966 = 969, SLOT_RESOURCE_968 = 971, SLOT_RESOURCE_971 = 975 };

#else
enum { SLOT_RESOURCE_962 = 962, SLOT_RESOURCE_966 = 966, SLOT_RESOURCE_968 = 968, SLOT_RESOURCE_971 = 971 };

#endif

/* Calls Tsmos_DeactivateControllerState and MarkMenuEventHandled, then SmXlate_SwitchScreen with 2, sets g_pakRecheckRequested and returns
   one. */

/* Refreshes each of the four ports through Note_ProbeStatus and sets the pak-present flag of g_pakDialog as soon as one reports status 0, -1, -3 or -4 through Note_GetStatus, clearing it otherwise. */

/* Advances the slot-dialog retry counter. Before the fourth attempt it updates
 * the dialog; later attempts start the transition and mark it active. */

/* Builds the pak dialog state g_pakDialog under a parent window: allocates it, keeps the parent, opens the dialog windows
   (the first shown, the other three hidden), clears the dialog's counters, resets the frontend screen mode through
   Frontend_RequestScreenMode(0) and Tsmos_DeactivateControllerState, sets g_introSelectedItem to -1 and
   g_introSelectionState to 0, resets the session player pools and loads the level resources of g_gameSession,
   clears the dialog's ready flag and returns zero. */

/* Releases the object g_pakDialog holds through Cache_FreeMemory, clears g_pakDialog and returns zero. */

/* In one- or no-player mode, counts a tick on the state g_pakDialog and, while it is not paused, once
   more than five ticks have passed runs Tsmos_ActivateControllerState and SmpOverlay_AdvancePakDialogPort; always returns 0. */

/* The slot-error scalar is real external storage in every ROM version: the de cart writes
   800DF4C4, eu writes 800EFB34, eu-x writes 800EACF4, us writes 800DE174, us-rev1 800E3514. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/**
 * Sets the highlight flag of every widget in a list.
 * @param list widget list.
 * @return always zero.
 * @behavior Highlights every widget of a list at once.
 */
int SmpOverlay_SelectListWidgets(struct sm_dlmultiuser_t *list) {
    int i;

    for (i = 0; i < list->NUsers; i++) {
        Widget_SetWidgetFlag40(list->shown[i], 1);
    }
    return 0;
}

/**
 * Refreshes the pak dialog from the controller and pak status, showing the main, absent, unavailable or prompt widgets and focusing the matching button.
 * @behavior Redraws the pak dialog to match the controller and pak in use, showing the right message and focusing its button.
 */
void SmpOverlay_RefreshPakDialog(void) {
    s32 foundNote;
    u32 hasRoom;
    s32 focusedResourceId;
    s32 controllerConnected;
    s32 pakStatus;
    s32 hasCapacity;
    s32 canContinue;
    Label *statusTextWidget;

    Menu_SetFocusedElement(SLOT_RESOURCE_962);
    Widget_SetWidgetFlag08(g_pakDialog->absent, 0);
    canContinue = 0;
    Widget_SetWidgetFlag08(g_pakDialog->unavailable, 0);
    hasCapacity = 1;
    Widget_SetWidgetFlag08(g_pakDialog->prompt, 0);
    controllerConnected = Control_IsControllerConnected(0);
    if (controllerConnected == 1) {
        SmpOverlay_ProbePakDialogPorts();
        if (g_pakDialog->ready == 1) {
            Note_ProbeStatus(g_pakProfileControllerPort);
            pakStatus = Note_GetStatus(g_pakProfileControllerPort);
            switch (pakStatus) { /* irregular */
            case 0:
#if defined(VERSION_EU) || defined(VERSION_EU_X)
                if ((Note_FindNoteByName(((g_pakProfileGameNames)[g_languageIndex]), g_pakProfileControllerPort, &foundNote) == 0) && (PAKInterface_CheckRecordsNoteCapacity(g_pakProfileControllerPort, &hasRoom) == 0)) {
#else
                if ((Note_FindNoteByName((g_pakProfileGameNameFixed), g_pakProfileControllerPort, &foundNote) == 0) && (PAKInterface_CheckRecordsNoteCapacity(g_pakProfileControllerPort, &hasRoom) == 0)) {
#endif
                    hasCapacity = hasRoom > 0U;
                }
                break;
            case -4:
            case -3:
            case -1:
                canContinue = 1;
                break;
            }
        }
    }
    if (controllerConnected == 0) {
        g_pakDialog->state = 1;
        g_pakDialog->elapsed = 0;
        Widget_SetWidgetFlag08(g_pakDialog->main, 0);
        Widget_SetWidgetFlag08(g_pakDialog->unavailable, 1);
        goto block_25;
    }
    if (g_pakDialog->ready == 0) {
        g_pakDialog->state = 2;
        g_pakDialog->elapsed = 0;
        Widget_SetWidgetFlag08(g_pakDialog->main, 0);
        Widget_SetWidgetFlag08(g_pakDialog->absent, 1);
        focusedResourceId = SLOT_RESOURCE_971;
        goto block_24;
    }
    if ((canContinue == 1) || (g_combinedControllerProfile.buttons & 0x1000)) {
        MarkMenuEventHandled();
        g_pakRequestLatched = 1;
        g_pakStartButtonLatched = 1;
        g_pakScanActive = 0;
        if (canContinue == 0) {
#if defined(VERSION_DE)
            g_pakProfileOperationPhase = 0;
#elif defined(VERSION_EU)
            g_pakDialogProbeStateEu = 0;
#elif defined(VERSION_EU_X)
            g_pakDialogProbeStateEuX = 0;
#elif defined(VERSION_US)
            g_pakDialogProbeStateUs = 0;
#else
            g_pakDialogProbeState = 0;
#endif
        } else {
#if defined(VERSION_DE)
            g_pakProfileOperationPhase = 2;
#elif defined(VERSION_EU)
            g_pakDialogProbeStateEu = 2;
#elif defined(VERSION_EU_X)
            g_pakDialogProbeStateEuX = 2;
#elif defined(VERSION_US)
            g_pakDialogProbeStateUs = 2;
#else
            g_pakDialogProbeState = 2;
#endif
        }
        PAKInterface_SetScreenPhase(6);
        SmXlate_SwitchScreen(19);
        return;
    }
    if (hasCapacity == 1) {
        SmpOverlay_AdvancePakDialogPort();
        return;
    }
    statusTextWidget = Node_FindWidgetByResourceId(g_pakDialog->root, SLOT_RESOURCE_968);
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    XStdio_FormatBuffer(g_pakDialog->text, s_pakDialogNoteCountFormatEuropean, g_pakProfileControllerPort + 1);
#else
    XStdio_FormatBuffer(g_pakDialog->text, g_noteCountIntFormat, g_pakProfileControllerPort + 1);
#endif
    statusTextWidget->text = g_pakDialog->text;
    g_pakDialog->state = 3;
    g_pakDialog->elapsed = 0;
    Widget_SetWidgetFlag08(g_pakDialog->main, 0);
    Widget_SetWidgetFlag08(g_pakDialog->prompt, 1);
    focusedResourceId = SLOT_RESOURCE_966;
block_24:
    Menu_SetFocusedElement(focusedResourceId);
block_25:
    Tsmos_ActivateControllerState();
}

s32 SmpOverlay_FinishPakDialog(void) {
    Tsmos_DeactivateControllerState();
    MarkMenuEventHandled();
    SmXlate_SwitchScreen(2);
    g_pakRecheckRequested = 1;
    return 1;
}

void SmpOverlay_ProbePakDialogPorts(void) {
    s32 port;

    g_pakDialog->ready = 0;
    for (port = 0; port < 4; port++) {
        Note_ProbeStatus(port);
        switch (Note_GetStatus(port)) {
        case 0:
            g_pakDialog->ready = 1;
            return;
        case -1:
        case -3:
        case -4:
            g_pakDialog->ready = 1;
            return;
        }
    }
}

void SmpOverlay_AdvancePakDialogPort(void) {
    g_pakProfileControllerPort++;
    if (g_pakProfileControllerPort >= 4) {
        Tsmos_DeactivateControllerState();
        MarkMenuEventHandled();
        SmXlate_SwitchScreen(2);
        g_pakRecheckRequested = 1;
    } else {
        SmpOverlay_RefreshPakDialog();
    }
}

s32 SmpOverlay_CreatePakDialog(void *parent) {
    void *window;
    g_pakDialog = Cache_AllocateMemory(44);
    g_pakDialog->root = parent;
#if defined(VERSION_DE)
    window = Node_FindWidgetByResourceId(parent, 958);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    window = Node_FindWidgetByResourceId(parent, 963);
#elif defined(VERSION_EU_X)
    window = Node_FindWidgetByResourceId(parent, 972);
#endif
    g_pakDialog->main = window;
    Widget_SetWidgetFlag08(window, 1);
#if defined(VERSION_DE)
    window = Node_FindWidgetByResourceId(parent, 963);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    window = Node_FindWidgetByResourceId(parent, 969);
#elif defined(VERSION_EU_X)
    window = Node_FindWidgetByResourceId(parent, 973);
#endif
    g_pakDialog->absent = window;
    Widget_SetWidgetFlag08(window, 0);
#if defined(VERSION_DE)
    window = Node_FindWidgetByResourceId(parent, 957);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    window = Node_FindWidgetByResourceId(parent, 964);
#elif defined(VERSION_EU_X)
    window = Node_FindWidgetByResourceId(parent, 966);
#endif
    g_pakDialog->unavailable = window;
    Widget_SetWidgetFlag08(window, 0);
#if defined(VERSION_DE)
    window = Node_FindWidgetByResourceId(parent, 959);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    window = Node_FindWidgetByResourceId(parent, 965);
#elif defined(VERSION_EU_X)
    window = Node_FindWidgetByResourceId(parent, 968);
#endif
    g_pakDialog->prompt = window;
    Widget_SetWidgetFlag08(window, 0);
    g_pakDialog->elapsed = 0;
    g_pakDialog->state = 0;
    Frontend_RequestScreenMode(0);
    Tsmos_DeactivateControllerState();
    g_introSelectedItem = -1;
    g_introSelectionState = 0;
    SetN64_ResetSessionPlayerPools(&g_gameSession, 0, 0);
    Scene_LoadLevelResources(&g_gameSession.world, 0, 0);
    g_pakDialog->ready = 0;
    return 0;
}

s32 SmpOverlay_DestroyPakDialog(void) {
    Cache_FreeMemory(g_pakDialog);
    g_pakDialog = 0;
    return 0;
}

int SmpOverlay_TickPakDialog(void) {
    if (g_selectionMessageStage < 2) {
        g_pakDialog->elapsed++;
        if (g_pakDialog->state == 0) {
            if (g_pakDialog->elapsed < 6) {
                return 0;
            }
            Tsmos_ActivateControllerState();
            SmpOverlay_AdvancePakDialogPort();
        }
    }
    return 0;
}

/* Returns zero. Nothing in the cartridge image calls it or stores its address as a word, so it is
   either reached through a pointer built at run time or never used. */
s32 SmpOverlay_ReturnUnhandledPakDialogEvent(void) {
    return 0;
}

s32 SmpOverlay_ConsumePakDialogEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/* The dialog-event codes Menu_GetFocusedElementId reports differ per cartridge family: the European
   eu-x cart numbers them 0x3C9..0x3CF, the de cart 0x3C1..0x3C5, and eu/us/us-rev1 0x3C6..0x3CB.
   Each case below carries the same work in every family, only its label changes. */
s32 SmpOverlay_HandlePakDialogChoice(void) {
    MarkMenuEventHandled();
    switch (Menu_GetFocusedElementId()) {
#if defined(VERSION_EU_X)
    case 975:
#elif defined(VERSION_DE)
    case 964:
#else
    case 971:
#endif
        Widget_SetWidgetFlag08(g_pakDialog->absent, 0);
        SmpOverlay_RefreshPakDialog();
        break;
#if defined(VERSION_EU_X)
    case 974:
#elif defined(VERSION_DE)
    case 965:
#else
    case 970:
#endif
        SmpOverlay_FinishPakDialog();
        break;
#if defined(VERSION_EU_X)
    case 970:
#elif defined(VERSION_DE)
    case 962:
#else
    case 967:
#endif
        SmpOverlay_AdvancePakDialogPort();
        break;
#if defined(VERSION_EU_X)
    case 969:
#elif defined(VERSION_DE)
    case 961:
#else
    case 966:
#endif
        g_pakRequestLatched = 1;
        g_pakStartButtonLatched = 1;
        g_pakScanActive = 0;
#if defined(VERSION_EU)
        g_pakDialogProbeStateEu = 1;
#elif defined(VERSION_EU_X)
        g_pakDialogProbeStateEuX = 1;
#elif defined(VERSION_DE)
        g_pakProfileOperationPhase = 1;
#elif defined(VERSION_US)
        g_pakDialogProbeStateUs = 1;
#else
        g_pakDialogProbeState = 1;
#endif
        PAKInterface_SetScreenPhase(6);
        SmXlate_SwitchScreen(19);
        break;
    }
    return 0;
}

s32 SmpOverlay_DispatchPakDialogEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    WidgetEventHandler *handler;
    s32 offset;
    s32 wildcard;
    s32 actorKind;
    s32 tableKind;

    if (g_pakDialogEventHandlers != 0) {
        wildcard = ANY_ACTOR_KIND;
        handler = &g_pakDialogEventHandlers;
        offset = 0;
        do {
            if (*(s32 *)((char *)&g_pakDialogEventIds + offset) == eventId) {
                actorKind = ((struct MenuWidget *)widget)->resource;
                tableKind = *(s32 *)((char *)&g_pakDialogEventActorKinds + offset);
                if (tableKind == actorKind || tableKind == wildcard) {
                    return (*handler)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            handler = (WidgetEventHandler *)((char *)handler + sizeof(ResidentEventHandlerEntry));
            offset += sizeof(ResidentEventHandlerEntry);
        } while (*handler != 0);
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU)
const unsigned char s_SmpOverlay_RefreshPakDialogNumberFormat[16] = {
    0x25, 0x64, 0x00,
    /* Retained suffix 800EDAD3..800EDAE0 in this same object. */
    0x2F, 0x01, 0x29, 0x01, 0x2C, 0x01, 0x2A, 0x01, 0x2B, 0x08, 0x00, 0xFF, 0xE5,
};
#endif
#if defined(VERSION_EU_X)
const unsigned int s_SmpOverlay_RefreshPakDialogNumberFormat[1] = {
    0x25640086,
};
#endif
#endif

#if defined(VERSION_EU_X)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
f32 g_overlayInverseScaleConstants[3] = {
    0.00450450461f, 0.00352112669f, 0.00450450461f
};
#endif
#endif

#if defined(VERSION_US_REV1)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_US_REV1)
#if defined(VERSION_US_REV1)
f32 g_overlayInverseScaleConstants[3] = {
    0.00450450461f, 0.00352112669f, 0.00450450461f
};
#endif
#endif

#if defined(VERSION_DE) || defined(VERSION_US)
const unsigned char s_pakDialogNoteCountFormat[3] = {
    0x25, 0x64, 0x00,
};
#endif

#if defined(VERSION_US)
char s_GNotecountintformatMEDALSSCREEText[13] =
    "_MEDALS_SCREE";
#endif

#if defined(VERSION_US)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_DE)
char s_GNotecountintformatMObjectIndeText[13] =
    "m object inde";
#endif

#if defined(VERSION_DE)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_US_REV1)
const unsigned char g_noteCountIntFormat[] = {
    0x25, 0x64, 0x00,
#if defined(VERSION_US_REV1)
    0x86,
#endif
};
#endif
