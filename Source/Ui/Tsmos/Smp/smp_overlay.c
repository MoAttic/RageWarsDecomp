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
#include "Common/widget_tree.h"
#include "Frontend/text_render.h"
struct TextWidget;
#include "Common/frontend_clock_state.h"
#include "Engine/session.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/**
 * Widget record of a multi user overlay.
 *
 * @behavior Multi user overlay seen by the click forwarder: one widget and one muted flag for each of the four user slots.
 */
struct Mixer {
    struct Widget widget; /* 0x00: tree links, id, kind and geometry */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
    void *root; /* 0x44: root of the overlay's widgets */
    s32 userCount; /* 0x48: number of users */
    struct MenuWidget *handlers[4]; /* 0x4C: widget shown in each slot */
    int muted[4]; /* 0x5C: non-zero blocks events for the slot */
};

/**
 * Widget that a user slot of a multi user overlay shows.
 *
 * @behavior A slot keeps a pointer to the widget it shows, so focus events can be routed by the widget's resource id.
 */
struct NodeMenuShowSlotById {
    struct Widget widget; /* 0x00: the shown widget, looked up by its resource id */
};

/**
 * Overlay node of a multi user screen.
 *
 * @behavior Tracks the widget each of up to four user slots shows and whether the slot's input is locked.
 * @invariant The node is 112 bytes, widget kind 2005, resource id 31313 and the first child of the screen root.
 */
struct sm_dlmultiuser_t {
    struct Widget widget; /* 0x00: tree links, id, kind, geometry and navigation links */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
    void *root; /* 0x44: root of the overlay's widgets */
    s32 NUsers; /* 0x48: number of users */
    struct NodeMenuShowSlotById *shown[4]; /* 0x4C: widget shown in each slot */
    s32 locked[4]; /* 0x5C: non-zero blocks input for the slot */
    s32 shared; /* 0x6C: non-zero when users share one view */
};

/**
 * Registers the multi-user overlay widget kind with the screen manager.
 *
 * @behavior Binds `SmpOverlay_DispatchSlotEvent` as event handler and `SmpOverlay_DrawOverlayWidget` as draw handler of widget kind 2005, with handler flags 3.
 */
void SmpOverlay_RegisterOverlayClass(void) {
    SmSmngr_RegisterElementHandlers(2005, g_SmpOverlay_DispatchSlotEventAddress, g_SmpOverlay_DrawOverlayWidgetAddress, 3);
}

/**
 * Adds the multi-user overlay node that tracks which widget each user slot shows under a screen's root.
 *
 * @behavior Allocates and zeroes a 112-byte kind 2005 widget, copies the header of the root's first child, sets it visible with resource id 31313, records the root and the user count, leaves shared mode off, inserts it as the root's first child and stores it on the root.
 * @param owner Root widget; MUST have at least one child.
 * @param value Number of user slots, at most 4.
 * @return The new overlay node.
 * @invariant `ShowSlotById` reads this node back as the root's first child.
 * @hazard The allocation is not checked for null.
 */
NodeMenuCreateOverlayNode *SmpOverlay_CreateOverlayNode(struct MenuWidget *owner, s32 value) {
    sm_dlmultiuser *node;

    node = (sm_dlmultiuser *)Cache_AllocateMemory(112);
    XPlus_FillBytes(node, 0, 112);
    *(Header44 *)node = *(Header44 *)owner->child;
    node->widget.kind = 2005;
    node->widget.flags = 8;
    node->NUsers = value;
    node->root = owner;
    node->widget.id = 31313;
    node->shared = 0;
    Node_InsertWidgetBefore(owner->child, node);
    return owner->overlay = (NodeMenuCreateOverlayNode *)node;
}

/**
 * Moves a user slot's focus to the widget with a resource id, then releases the slot's lock.
 *
 * @behavior For an unlocked slot it sends event 16 (focus lost) to the slot's current widget and event 15 (focus gained) to the new one, and stores it in the slot, or in all four in shared mode. It always clears the slot's lock, so a locked slot keeps its widget and becomes unlocked.
 * @param owner Root widget whose first child is the overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @param id Resource id of the widget to show; MUST exist under the root.
 * @hazard The lookup result is not checked for null.
 */
void SmpOverlay_ShowSlotById(MenuWidget *owner, s32 index, s32 id) {
    sm_dlmultiuser *context;
    NodeMenuShowSlotById *node;
    s32 i;

    context = (sm_dlmultiuser *)owner->child;
    if (context->locked[index] == 0) {
        if (context->shown[index] != 0) {
            Menu_RouteElementEvent(context->shown[index]->widget.id, 16, 0, 0, 0);
        }
        node = (NodeMenuShowSlotById *)Node_FindWidgetByResourceId(context->root, id & 0xFFFF);
        Menu_RouteElementEvent(node->widget.id, 15, 0, 0, 0);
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

/**
 * Sets the lock word of a user slot.
 *
 * @behavior Writes the slot's lock word; a non-zero value keeps the slot's widget from being changed by the slot input handlers.
 * @param object Overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @param value 1 to lock, 0 to unlock.
 */
void SmpOverlay_SetSlotValue(struct sm_dlmultiuser_t *object, s32 index, s32 value) {
    object->locked[index] = value;
}

/**
 * Counts the locked user slots of an overlay node.
 *
 * @behavior Reads only.
 * @param object Overlay node; its user count MUST be at most 4.
 * @return The number of slots below the user count whose lock word is non-zero.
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

/**
 * Reads the widget shown in a user slot.
 *
 * @behavior Reads only.
 * @param object Overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @return The slot's widget, or null when none was shown.
 */
struct WidgetNode *SmpOverlay_GetSlotValue(struct sm_dlmultiuser_t *object, s32 index) {
    return (struct WidgetNode *)object->shown[index];
}

/**
 * Reads the resource id of the widget shown in a user slot.
 *
 * @behavior Reads only.
 * @param object Overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @return The resource id of the slot's widget.
 * @hazard An empty slot is dereferenced as null.
 */
s32 SmpOverlay_GetSlotNodeId(struct sm_dlmultiuser_t *object, s32 index) {
    return object->shown[index]->widget.id;
}

/**
 * Moves an unlocked user slot's focus to the widget with a resource id.
 *
 * @behavior Does nothing for a locked slot. Otherwise it sends event 16 (focus lost) to the slot's current widget and event 15 (focus gained) to the new one, and stores it in the slot, or in all four in shared mode.
 * @param context Overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @param id Resource id of the widget to show; MUST exist under the overlay's root.
 * @hazard The lookup result is not checked for null.
 */
void SmpOverlay_ShowSlotNodeById(sm_dlmultiuser *context, s32 index, s32 id) {
    NodeMenuShowSlotById *node;
    s32 i;

    if (context->locked[index] == 0) {
        if (context->shown[index] != 0) {
            Menu_RouteElementEvent(context->shown[index]->widget.id, 16, 0, 0, 0);
        }
        node = (NodeMenuShowSlotById *)Node_FindWidgetByResourceId(context->root, id & 0xFFFF);
        Menu_RouteElementEvent(node->widget.id, 15, 0, 0, 0);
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
 * Moves the highlight of an unlocked user slot to another widget.
 *
 * @behavior Does nothing for a locked slot. Otherwise it clears flag 0x40 on the slot's current widget, sets it on the new one and stores the new widget in the slot, or in all four in shared mode. No focus events are sent.
 * @param context Overlay node.
 * @param index Slot index, 0 to 3; not checked.
 * @param node Widget to show; MUST NOT be null.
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

/**
 * Sets the shared mode of an overlay node.
 *
 * @behavior Writes the word at offset 0x6C. While it is non-zero, showing a widget in one slot stores it in all four.
 * @param object Overlay node.
 * @param value Non-zero for one selection shared by all slots, 0 for one per slot.
 */
void SmpOverlay_SetObjectValue(struct Object6C *object, s32 value) {
    object->value = value;
}

/**
 * Routes a widget event to the first handler in the overlay event table that matches its id and the widget's resource id.
 *
 * @behavior Walks the id, resource id and handler columns of `g_overlaySlotEventHandlers` row by row up to the first null handler and calls the first match, where `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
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
 * Draws the wrapped contents of an overlay widget, clipped to the widget's rectangle when its clip flag is set.
 *
 * @behavior Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.
 * @param widget Overlay widget to draw.
 * @param args Draw context passed by value: origin, scale, flags and alpha.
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
 * Accepts an overlay event without acting on it.
 *
 * @behavior Has no effect and does not mark the event handled.
 * @return Always 0.
 */
s32 SmpOverlay_ReturnUnhandledEvent(void) {
    return 0;
}

/**
 * Moves a user's selection left along the current widget's navigation link.
 *
 * @behavior Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null left link (the word at 0x34), it calls `SmpOverlay_ShowSlotNode` with the linked widget.
 * @param owner Overlay node.
 * @param eventId Not read.
 * @param slot Slot index; only its low 16 bits are used, and it is not range checked.
 * @param kind Input value of the event; only 1 moves the selection.
 * @return Always 0.
 */
s32 SmpOverlay_FollowChildSlotTarget(struct sm_dlmultiuser_t *owner, s32 eventId, s32 slot, s32 kind) {
    struct Widget *child;

    MarkMenuEventHandled();
    if (kind != 1) {
        return 0;
    }
    if (owner->locked[(u16)slot] != 0) {
        return 0;
    }
    child = (struct Widget *)owner->shown[(u16)slot];
    if (child == 0) {
        return 0;
    }
    if (!(child->flags & 0x10)) {
        return 0;
    }
    if (child->links[2] == 0) {
        return 0;
    }
    SmpOverlay_ShowSlotNode(owner, (u16)slot, (struct NodeMenuShowSlotById *)child->links[2]);
    return 0;
}

/**
 * Moves a user's selection up along the current widget's navigation link.
 *
 * @behavior Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null up link (the word at 0x2C), it calls `SmpOverlay_ShowSlotNode` with the linked widget.
 * @param owner Overlay node.
 * @param eventId Not read.
 * @param slot Slot index; only its low 16 bits are used, and it is not range checked.
 * @param kind Input value of the event; only 1 moves the selection.
 * @return Always 0.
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
 * Moves a user's selection right along the current widget's navigation link.
 *
 * @behavior Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null right link (the word at 0x38), it calls `SmpOverlay_ShowSlotNode` with the linked widget.
 * @param owner Overlay node.
 * @param eventId Not read.
 * @param slot Slot index; only its low 16 bits are used, and it is not range checked.
 * @param kind Input value of the event; only 1 moves the selection.
 * @return Always 0.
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
 * Moves a user's selection down along the current widget's navigation link.
 *
 * @behavior Marks the event handled. When `kind` is 1, the slot is unlocked and its widget has flag 0x10 and a non-null down link (the word at 0x30), it calls `SmpOverlay_ShowSlotNode` with the linked widget.
 * @param owner Overlay node.
 * @param eventId Not read.
 * @param slot Slot index; only its low 16 bits are used, and it is not range checked.
 * @param kind Input value of the event; only 1 moves the selection.
 * @return Always 0.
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
 * Passes a user's press on to the widget selected in that user's slot.
 *
 * @behavior Marks the event handled. Unless the slot is locked or empty, it routes event 1 to the element with the slot widget's resource id, with the slot index, `value` and `extra` as arguments.
 * @param mixer Overlay node, seen as its slot widgets and lock words.
 * @param eventId Not read.
 * @param channel Slot index; only its low 16 bits index the slot, and it is not range checked.
 * @param value Second event argument, passed on.
 * @param extra Third event argument, passed on.
 * @return Always 0.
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
 * Releases the memory of an overlay node.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Overlay node to free.
 * @return Always 0.
 */
s32 SmpOverlay_FreeEventObject(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}



/*
 * Each SLOT_RESOURCE_<n> is named for the id n of the US build and holds the id of the built version.
 */
#if defined(VERSION_DE)
enum { SLOT_RESOURCE_962 = 956, SLOT_RESOURCE_966 = 961, SLOT_RESOURCE_968 = 960, SLOT_RESOURCE_971 = 964 };
#elif defined(VERSION_EU)
enum { SLOT_RESOURCE_962 = 962, SLOT_RESOURCE_966 = 966, SLOT_RESOURCE_968 = 968, SLOT_RESOURCE_971 = 971 };

#elif defined(VERSION_EU_X)
enum { SLOT_RESOURCE_962 = 967, SLOT_RESOURCE_966 = 969, SLOT_RESOURCE_968 = 971, SLOT_RESOURCE_971 = 975 };

#else
enum { SLOT_RESOURCE_962 = 962, SLOT_RESOURCE_966 = 966, SLOT_RESOURCE_968 = 968, SLOT_RESOURCE_971 = 971 };

#endif

/**
 * Keeps the widget of every user slot highlighted.
 *
 * @behavior Sets flag 0x40 on the widget of each slot below the user count.
 * @param list Overlay node.
 * @return Always 0.
 * @hazard Every counted slot MUST hold a widget and the count MUST be at most 4.
 */
int SmpOverlay_SelectListWidgets(struct sm_dlmultiuser_t *list) {
    int i;

    for (i = 0; i < list->NUsers; i++) {
        Widget_SetWidgetFlag40(list->shown[i], 1);
    }
    return 0;
}

/**
 * Re-evaluates the Controller Pak state and either shows the matching pak dialog panel, tries the next port or leaves for the pak screen.
 *
 * @behavior Focuses the default button and hides the side panels. With no controller in port 0 it shows the unavailable panel (state 1); with no pak in any port, the absent panel (state 2). On a pak error or held START it latches a pak request, stores phase 2 or 0 and switches to screen 19. A current port that can hold the records, or already has the note, advances to the next port. Otherwise it shows the no-room prompt with the port number (state 3).
 * @note Each path that shows a panel restarts the tick counter and activates controller input.
 * @invariant `g_pakDialog` MUST be built.
 */
void SmpOverlay_RefreshPakDialog(void) {
    s32 foundNote;
    u32 hasRoom;
    s32 focusedResourceId;
    s32 controllerConnected;
    s32 pakStatus;
    s32 hasCapacity;
    s32 canContinue;
    MenuWidget *statusTextWidget;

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

/**
 * Leaves the pak dialog for screen 2 and asks for the paks to be checked again.
 *
 * @behavior Deactivates controller input, marks the event handled, switches to screen 2 and sets `g_pakRecheckRequested` to 1.
 * @return Always 1.
 */
s32 SmpOverlay_FinishPakDialog(void) {
    Tsmos_DeactivateControllerState();
    MarkMenuEventHandled();
    SmXlate_SwitchScreen(2);
    g_pakRecheckRequested = 1;
    return 1;
}

/**
 * Records whether any controller port holds a Controller Pak worth handling.
 *
 * @behavior Probes ports 0 to 3 in turn and sets the dialog's `ready` flag to 1 at the first whose status is 0, -1, -3 or -4; otherwise the flag stays 0.
 * @invariant `g_pakDialog` MUST be built.
 */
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

/**
 * Moves the pak dialog on to the next controller port, leaving the dialog after port 3.
 *
 * @behavior Increments `g_pakProfileControllerPort`. At 4 or more it deactivates controller input, marks the event handled, switches to screen 2 and sets `g_pakRecheckRequested`; otherwise it calls `SmpOverlay_RefreshPakDialog`, which can call back here.
 * @invariant The port MUST be -1 before the first call of a check.
 */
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

/**
 * Builds the pak dialog state on its screen and prepares an empty game session behind it.
 *
 * @behavior Allocates 44 bytes for `g_pakDialog`, shows the main panel and hides the absent, unavailable and prompt panels, resets the counters, requests screen mode 0, deactivates controller input, clears the intro pak selection, resets the session player pools and loads level 0.
 * @param parent Widget tree of the dialog; MUST contain the four panel ids of this version.
 * @return Always 0.
 * @hazard The allocation is not checked, and leaves only 12 bytes for the `text` buffer.
 */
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

/**
 * Releases the pak dialog state.
 *
 * @behavior Frees `g_pakDialog` and sets it to null.
 * @return Always 0.
 */
s32 SmpOverlay_DestroyPakDialog(void) {
    Cache_FreeMemory(g_pakDialog);
    g_pakDialog = 0;
    return 0;
}

/**
 * Starts the first port check of the pak dialog a few ticks after it opens.
 *
 * @behavior While `g_selectionMessageStage` is below 2 it counts `elapsed` up. In state 0, from the sixth tick, it activates controller input and calls `SmpOverlay_AdvancePakDialogPort`.
 * @return Always 0.
 * @invariant `g_pakDialog` MUST be built.
 */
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

/**
 * Accepts a pak dialog event without acting on it.
 *
 * @behavior Has no effect and does not mark the event handled.
 * @return Always 0.
 */
s32 SmpOverlay_ReturnUnhandledPakDialogEvent(void) {
    return 0;
}

/**
 * Swallows a pak dialog event.
 *
 * @behavior Marks the event handled and does nothing else.
 * @return Always 0.
 */
s32 SmpOverlay_ConsumePakDialogEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Runs the action of the focused pak dialog button.
 *
 * @behavior Marks the event handled. Retry hides the absent panel and refreshes; cancel calls `SmpOverlay_FinishPakDialog`; next port calls `SmpOverlay_AdvancePakDialogPort`; continue latches a pak request, stores phase 1 and switches to screen 19. Other ids do nothing.
 * @return Always 0.
 * @note Element ids of retry, cancel, next port and continue are 971, 970, 967, 966; on EU-X 975, 974, 970, 969; on DE 964, 965, 962, 961.
 */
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

/**
 * Routes a widget event to the first handler in the pak dialog event table that matches its id and the widget's resource id.
 *
 * @behavior Walks the id, resource id and handler columns of `g_pakDialogEventHandlers` row by row up to the first null handler and calls the first match, where `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
 */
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
