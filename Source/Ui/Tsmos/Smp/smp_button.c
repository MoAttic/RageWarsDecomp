#include "Menu/scroll.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Quag/N64_Eng.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ui/ui_address_symbols.h"
#include "Ui/XFiles/x_plus.h"
#include "Frontend/widget_drawtextwidget.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Ui/Tsmos/Smp/smp_button.h"

/**
 * Button controller widget that wraps another widget of a screen.
 *
 * @behavior The button code allocates one of these, puts it in the wrapped widget's place in the tree and lets it handle the focus events.
 * @invariant The block is 68 bytes: the widget head, the linked screen id and the event handler.
 */
struct SmpButtonWrapper {
    struct Widget widget; /* 0x00: tree links, id, kind, geometry and navigation links */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
};

typedef struct SmpButtonWrapper SmpButtonWrapper;

/**
 * Wraps a widget of the current menu screen in a list controller that shows one of up to 10 text entries in a separate item widget.
 *
 * @behavior Allocates and zeroes a 280-byte kind 2916 widget, copies the header and instance words of the source widget into it, starts it with no entries and index 0, puts it in the source's place in the tree with the source as its child, sets the source's resource id to -1 and redirects tree links that pointed at the source.
 * @param listWidgetId Resource id of the widget to wrap; MUST exist on the current menu screen.
 * @param itemWidgetId Resource id of the widget that displays the selected entry; MUST exist on the same screen.
 * @return The new list widget.
 * @hazard The lookups and the allocation are not checked for null.
 */
MenuListWidget *SmpButton_CreateListWidget(s32 listWidgetId, s32 itemWidgetId) {
    MenuListWidget *source;
    void *context;
    MenuListWidget *result;
    void *child;

    source = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), listWidgetId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(280);
    XPlus_FillBytes(result, 0, 280);
    *(Header44 *)result = *(Header44 *)source;
    result->widgetKind = 2916;
    *(InstanceHdr *)&result->fields_2C = *(InstanceHdr *)&source->fields_2C;
    child = Node_FindWidgetByResourceId(context, itemWidgetId & 0xFFFF);
    result->owner = child;
    result->index = 0;
    result->count = 0;
    Node_WrapNodeInParent(source, result);
    source->activeKind = -1;
    Node_ReplaceNodeRefs(context, source, result);
    return result;
}

/**
 * Reads the selected entry index of a list widget.
 *
 * @behavior Reads only.
 * @param record List widget, a `MenuListWidget`.
 * @return The selected entry index, counted from 0.
 */
s32 SmpButton_GetListSelection(s32 *record) {
    return ((MenuListWidget *)record)->index;
}

/**
 * Selects a list entry by index and shows its text in the item widget.
 *
 * @behavior Stores the index in the list and points the item widget's text at that entry.
 * @param menu List widget.
 * @param index Entry index; MUST be from 0 to the entry count minus 1.
 * @hazard The index is not range checked against the 10 entry slots.
 */
void SmpButton_SelectListEntry(struct MenuListWidget *menu, s32 index) {
    menu->index = index;
    menu->owner->selectedKey = &menu->entries[index];
}

/**
 * Adds a copy of a text as the next entry of a list widget.
 *
 * @behavior Copies the string into the first unused entry and increments the entry count. The selection and the item widget are not changed.
 * @param menu List widget; MUST hold fewer than 10 entries.
 * @param text NUL-terminated string; MUST fit in one entry.
 * @hazard Neither the entry count nor the string length is checked.
 */
void SmpButton_AppendListText(struct MenuListWidget *menu, u8 *text) {
    XPlus_CopyString(menu->entries[menu->count].text, text);
    menu->count++;
}

/**
 * Routes a widget event to the first handler in the list event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_listButtonEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
 */
s32 SmpButton_DispatchListEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; g_listButtonEventIds[i].handler != 0; i++) {
        if (g_listButtonEventIds[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (g_listButtonEventIds[i].actorKind == actorKind || g_listButtonEventIds[i].actorKind == ANY_ACTOR_KIND) {
                return g_listButtonEventIds[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}

/**
 * Draws the wrapped contents of a list widget, clipped to the widget's rectangle when its clip flag is set.
 *
 * @behavior Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.
 * @param widget List widget to draw.
 * @param args Draw context passed by value: origin, scale, flags and alpha.
 */
void SmpButton_DrawListWidget(Shared_Item *widget, Args args) {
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
 * Dims the contents of a list widget.
 *
 * @behavior Sets the alpha of each direct child whose kind is not 8 to 100.
 * @param menu List widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_DimListItems(struct Widget *menu) {
    struct Widget *item;

    for (item = menu->child; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 100;
        }
    }
    return 0;
}

/**
 * Highlights the contents of a list widget.
 *
 * @behavior Sets the alpha of each direct child whose kind is not 8 to 200.
 * @param menu List widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_HighlightListItems(struct Widget *menu) {
    struct Widget *item;

    for (item = menu->child; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 200;
        }
    }
    return 0;
}

/**
 * Dims the contents of a list widget and plays a sound.
 *
 * @behavior Plays flat sound 3700. Sets the alpha of each direct child whose kind is not 8 to 100.
 * @param list List widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_DimListItemsWithSound(struct Widget *list) {
    struct Widget *p;

    SoundElement_PlayFlatSound(3700);
    p = list->child;
    if (p != 0) {
        do {
            if (p->kind != 8) {
                p->alpha = 100;
            }
            p = p->next;
        } while (p != 0);
    }
    return 0;
}

/**
 * Moves a list selection one entry forward with wrap-around when the input is active.
 *
 * @behavior When `active` is 1, steps the index forward, wrapping from the last entry to the first, points the item widget's text at the selected entry and plays flat sound 3713. Otherwise it does nothing.
 * @param menu List widget.
 * @param second Not read.
 * @param third Not read.
 * @param active Input value of the event; only 1 moves the selection.
 * @return Always 0.
 */
s32 SmpButton_SelectNextListEntry(struct MenuListWidget *menu, void *second, void *third, s32 active) {
    struct MenuWidget *owner;

    if (active == 1) {
        owner = menu->owner;
        if (++menu->index >= menu->count) {
            menu->index = 0;
        }
        owner->selectedKey =&menu->entries[menu->index];
        SoundElement_PlayFlatSound(3713);
        return 0;
    }
    return 0;
}

/**
 * Moves a list selection one entry back with wrap-around when the input is active.
 *
 * @behavior When `active` is 1, steps the index back, wrapping from the first entry to the last, points the item widget's text at the selected entry and plays flat sound 3713. Otherwise it does nothing.
 * @param menu List widget.
 * @param second Not read.
 * @param third Not read.
 * @param active Input value of the event; only 1 moves the selection.
 * @return Always 0.
 * @hazard With no entries the index becomes -1 and the item widget points before the entry array.
 */
s32 SmpButton_SelectPreviousListEntry(struct MenuListWidget *menu, void *second, void *third, s32 active) {
    struct MenuWidget *owner;

    if (active == 1) {
        owner = menu->owner;
        if (--menu->index < 0) {
            menu->index = menu->count - 1;
        }
        owner->selectedKey =&menu->entries[menu->index];
        SoundElement_PlayFlatSound(3713);
        return 0;
    }
    return 0;
}

/**
 * Releases the memory of a list controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Controller widget to free.
 * @return Always 0.
 */
s32 SmpButton_DestroyListController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

/**
 * Registers the button wrapper widget kind with the screen manager.
 *
 * @behavior Binds `SmpButton_DispatchButtonEvent` and `SmpButton_DrawButtonWidget` to widget kind 2913 with handler flags 3.
 */
void SmpButton_RegisterButtonClass(void) {
    SmSmngr_RegisterElementHandlers(2913, g_SmpButton_DispatchButtonEventAddress, g_SmpButton_DrawButtonWidgetAddress, 3);
}

/**
 * Wraps a widget of the current menu screen in a button controller that handles its focus events.
 *
 * @behavior Allocates and zeroes a 68-byte kind 2913 widget, copies the header and instance words of the source into it, puts it in the source's place in the tree with the source as its child, sets the source's resource id to -1 and redirects tree links that pointed at the source.
 * @param widgetResourceId Resource id of the widget to wrap; MUST exist on the current menu screen.
 * @hazard The lookup and the allocation are not checked for null.
 */
void SmpButton_WrapButtonWidget(s32 widgetResourceId) {
    SmpButtonWrapper *source;
    void *context;
    SmpButtonWrapper *result;

    source = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), widgetResourceId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(68);
    XPlus_FillBytes(result, 0, 68);
    *(Header44 *)result = *(Header44 *)source;
    result->widget.kind = 2913;
    *(InstanceHdr *)&result->widget.links = *(InstanceHdr *)&source->widget.links;
    Node_WrapNodeInParent(source, result);
    source->widget.id = -1;
    Node_ReplaceNodeRefs(context, source, result);
}

/**
 * Wraps a widget in a button controller unless the widget is itself a button controller.
 *
 * @behavior Returns at once for a kind 2913 widget. Otherwise it wraps the widget as `SmpButton_WrapButtonWidget` does: allocates the controller, takes over the widget's place and resource id and redirects tree links.
 * @param source Widget on the current menu screen.
 * @hazard The allocation is not checked for null.
 */
void SmpButton_EnsureButtonWrapper(SmpButtonWrapper *source) {
    void *context;
    SmpButtonWrapper *result;

    if (source->widget.kind == 2913) {
        return;
    }
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(68);
    XPlus_FillBytes(result, 0, 68);
    *(Header44 *)result = *(Header44 *)source;
    result->widget.kind = 2913;
    *(InstanceHdr *)&result->widget.links = *(InstanceHdr *)&source->widget.links;
    Node_WrapNodeInParent(source, result);
    source->widget.id = -1;
    Node_ReplaceNodeRefs(context, source, result);
}

/**
 * Routes a widget event to the first handler in the button event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_buttonWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
 */
s32 SmpButton_DispatchButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; g_buttonWidgetEventIds[i].handler != 0; i++) {
        if (g_buttonWidgetEventIds[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (g_buttonWidgetEventIds[i].actorKind == actorKind || g_buttonWidgetEventIds[i].actorKind == ANY_ACTOR_KIND) {
                return g_buttonWidgetEventIds[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}

/**
 * Draws the wrapped contents of a button widget, clipped to the widget's rectangle when its clip flag is set.
 *
 * @behavior Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.
 * @param widget Button widget to draw.
 * @param args Draw context passed by value: origin, scale, flags and alpha.
 */
void SmpButton_DrawButtonWidget(Shared_Item *widget, Args args) {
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
 * Dims the contents of a button widget.
 *
 * @behavior Sets the alpha of each direct child whose kind is not 8 to 100.
 * @param menu Button widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_DimButtonItems(struct Widget *menu) {
    struct Widget *item;

    for (item = menu->child; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 100;
        }
    }
    return 0;
}

/**
 * Highlights the contents of a button widget.
 *
 * @behavior Sets the alpha of each direct child whose kind is not 8 to 200.
 * @param menu Button widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_HighlightButtonItems(struct Widget *menu) {
    struct Widget *item;

    for (item = menu->child; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 200;
        }
    }
    return 0;
}

/**
 * Dims the contents of a button widget and plays a sound.
 *
 * @behavior Plays flat sound 3700. Sets the alpha of each direct child whose kind is not 8 to 100.
 * @param button Button widget whose children are updated.
 * @return Always 0.
 */
s32 SmpButton_DimButtonItemsWithSound(struct MenuWidget *button) {
    void *node;

    SoundElement_PlayFlatSound(3700);
    node = button->child;
    if (node != 0) {
        do {
            if (((struct MenuWidget *)node)->kind != 8) {
                ((struct MenuWidget *)node)->alpha = 100;
            }
            node = ((struct MenuWidget *)node)->sibling;
        } while (node != 0);
    }
    return 0;
}

/**
 * Releases the memory of a button controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param object Controller widget to free.
 * @return Always 0.
 */
int SmpButton_DestroyButtonController(void *object)
{
    Cache_FreeMemory(object);
    return 0;
}

#if defined(VERSION_US_REV1)
ListButtonEventHandlerRecords g_listButtonEventHandlerRecords = {
    3591,
    30000,
    (unsigned int)g_SmpButton_DimListItemsAddress,
    15,
    30000,
    (unsigned int)g_SmpButton_HighlightListItemsAddress,
    16,
    30000,
    (unsigned int)g_SmpButton_DimListItemsWithSoundAddress,
    8,
    30000,
    (unsigned int)g_SmpButton_SelectNextListEntryAddress,
    7,
    30000,
    (unsigned int)g_SmpButton_SelectPreviousListEntryAddress,
    3587,
    30000,
    (unsigned int)g_SmpButton_DestroyListControllerAddress,
    { 0x00000000, 0x00000000, 0x00000000 },
};
#endif

#if defined(VERSION_US_REV1)
PakActionMenuUpdateEventRecord g_pakActionMenuUpdateEventRecord = {
    3592,
    27,
    (unsigned int)addrLow_Menu_UpdatePakActionMenu,
};

RestButtonEventHandlerRecordsUsRev1Record g_smpButtonDimHighlightEventHandlers = {
    3591,
    30000,
    (unsigned int)g_SmpButton_DimButtonItemsAddress,
    15,
    30000,
    (unsigned int)g_SmpButton_HighlightButtonItemsAddress,
    16,
    30000,
    (unsigned int)g_SmpButton_DimButtonItemsWithSoundAddress,
    3587,
    30000,
    (unsigned int)g_SmpButton_DestroyButtonControllerAddress,
    { 0x00000000, 0x00000000, 0x00000000 },
};
#endif
