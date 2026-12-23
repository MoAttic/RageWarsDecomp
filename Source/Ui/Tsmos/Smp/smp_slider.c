#include "Audio/sequence_timing_records.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/smp_slider.h"
#include "Ui/Quag/N64_Eng.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Ui/ui_address_symbols.h"
#include "Frontend/widget_drawtextwidget.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Engine/Audio/T2SoundElement.h"
extern char addrLow_SmpList_DestroyController[];
extern char addrLow_SmpList_HandleDecrementInput[];
extern char addrLow_SmpList_HandleIncrementInput[];
extern char addrLow_SmpList_HandleStopEvent[];
extern char addrLow_SmpList_ResetEntryCommands[];
extern char addrLow_SmpList_UpdateSliderMotion[];
extern char addrLow_SmpSlider_HighlightSliderItems[];

/* Stores the transition mode of an object and plays sound 0xE77 for mode 1 or 0xE76 for mode 2
   through SoundElement_PlayFlatSound. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/* Calls Cache_FreeMemory with the arguments it was given and returns zero. */

/* Allocates a zeroed slider widget that copies the header of the widget found for the first resource id, links the widget found for the second as its owner, stores the third argument and registers it in place of the source widget. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/* Draws the child widget of the window with the arguments passed by value once Widget_ComputeWidgetBounds resolves the window rectangle; when the window clips its children it saves the current clip bounds, narrows them to the resolved rectangle for the draw and restores them afterwards. */

/* Scrolls up: moves a scroll bar to the previous item through SmpSlider_SetSliderItem unless it is already
   at the first. */

/**
 * Sets the transition mode of a widget and plays the sound for mode 1 or 2.
 * @param object widget with a transition mode.
 * @param mode transition mode.
 * @behavior Selects how a widget transitions in or out, and plays the matching sound for the two audible modes.
 */
void SmpSlider_SetTransitionMode(struct SliderTransitionView *object, s32 mode) {
    object->modeState = mode;
    switch (mode) {
    case 1:
        SoundElement_PlayFlatSound(3703);
        break;
    case 2:
        SoundElement_PlayFlatSound(3702);
        break;
    }
}

/**
 * Reads the transition mode of a widget.
 * @param record widget with a transition mode.
 * @return the mode.
 * @behavior Reports the transition mode a widget is using.
 */
s32 SmpSlider_GetTransitionMode(s32 *record) {
    return ((SliderTransitionView *)record)->modeState;
}

/* Sets the transition flag that SmpSlider_DisableTransition clears. */

/**
 * Turns on the transition flag of a widget.
 * @param object widget to change.
 * @behavior Lets the widget run its transition.
 */
void SmpSlider_EnableTransition(struct Access_s32_5C *object) {
    object->field = 1;
}

/* Clears the transition flag that SmpSlider_EnableTransition sets to one. Frontend_InitPlayModeMenu calls it on
   the object SmpFade_CreateFadeWidget has just returned. */

/**
 * Turns off the transition flag of a widget.
 * @param object widget to change.
 * @behavior Stops the widget from running its transition.
 */
void SmpSlider_DisableTransition(struct Access_s32_5C *object) {
    object->field = 0;
}

/**
 * Calls the transition handler whose event matches and whose actor kind equals the widget's resource or any kind.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the transition handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 SmpSlider_DispatchTransitionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; g_sliderTransitionEventIds[i].handler != 0; i++) {
        if (g_sliderTransitionEventIds[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (g_sliderTransitionEventIds[i].actorKind == actorKind || g_sliderTransitionEventIds[i].actorKind == ANY_ACTOR_KIND) {
                return g_sliderTransitionEventIds[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}

/**
 * Disabled debug print that takes a target and a format and does nothing.
 * @param target unused target.
 * @param format unused format string.
 * @behavior Accepts a debug message and discards it, because debug printing is disabled in the shipped game.
 */
void SmpSlider_IgnoreFormattedMessage(void *target, const char *format, ...)
{
    float enabled;

    enabled = 1.0f;
    if (enabled) {
    }
}

/**
 * Frees a slider controller allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the slider controller's memory to the allocator and reports zero.
 */
s32 SmpSlider_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

/**
 * Registers the event and draw handlers of the slider class, 2915, with the screen manager.
 * @behavior Makes the screen manager route kind 2915 widgets to the slider handlers.
 */
void SmpSlider_RegisterSliderClass(void) {
    SmSmngr_RegisterElementHandlers(2915, g_SmpSlider_DispatchSliderEventAddress, g_SmpSlider_DrawSliderWidgetAddress, 3);
}

/**
 * Replaces a widget with a slider controller of kind 2915 that tracks the bar widget, its length and its step count.
 * @param sliderWidgetId resource id of the widget replaced.
 * @param childWidgetId resource id of the bar widget.
 * @param initialTransition number of slider steps.
 * @return the new slider widget.
 * @behavior Turns a widget into a scroll slider that moves a bar widget along its track in discrete steps.
 */
MenuSliderWidget *SmpSlider_CreateSliderWidget(s32 sliderWidgetId, s32 childWidgetId, s32 initialTransition) {
    MenuSliderWidget *source;
    s32 context;
    MenuSliderWidget *result;
    MenuSliderWidget *child;

    source = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), sliderWidgetId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(88);
    XPlus_FillBytes(result, 0, 88);
    *(Header44 *)result = *(Header44 *)source;
    result->widgetKind = 2915;
    *(InstanceHdr *)&result->fields_2C = *(InstanceHdr *)&source->fields_2C;
    child = Node_FindWidgetByResourceId((void*)context, childWidgetId & 0xFFFF);
    result->bar = child;
    result->length = child->itemExtent;
    result->count = initialTransition;
    result->item = 0;
    result->mode = 2;
    Node_WrapNodeInParent(source, result);
    source->activeKind = -1;
    Node_ReplaceNodeRefs(context, source, result);
    return result;
}

/**
 * Reads the item the scroll bar currently shows.
 * @param record scroll bar.
 * @return the item index.
 * @behavior Reports which item the scroll bar is on.
 */
s32 SmpSlider_GetSliderItem(s32 *record) {
    return ((Scroll *)record)->item;
}

/* Positions a scroll bar: records the current item and moves the bar to the item's place along the track, scaling the item
   by the item count to the track length. */

/**
 * Sets the scroll bar's item and moves the bar to the matching position.
 * @param scroll scroll bar.
 * @param item item index.
 * @behavior Moves the scroll bar to the given item and slides the bar to its position.
 */
void SmpSlider_SetSliderItem(struct Scroll *scroll, s32 item) {
    scroll->item = item;
    scroll->bar->ticksPerQuarter = (f32) item / (f32) scroll->count * (f32) scroll->length;
}

/**
 * Calls the slider handler whose event matches and whose actor kind equals the widget's resource or any kind.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the slider handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 SmpSlider_DispatchSliderEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; g_sliderWidgetEventIds[i].handler != 0; i++) {
        if (g_sliderWidgetEventIds[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (g_sliderWidgetEventIds[i].actorKind == actorKind || g_sliderWidgetEventIds[i].actorKind == ANY_ACTOR_KIND) {
                return g_sliderWidgetEventIds[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}

/**
 * Draws the visible children of a slider widget inside its clip rectangle and restores the previous clip.
 * @param widget slider widget.
 * @param args draw context holding the origin, scale, flags and alpha.
 * @behavior Draws the visible children of the slider only inside its clip rectangle, then restores the earlier clip.
 */
void SmpSlider_DrawSliderWidget(void *widget, Args args) {
    struct WidgetRect first;
    struct WidgetRect basis;
    struct WidgetRect value;
    struct WidgetRect transformed;
    s32 changed;
    UiWidget *window = widget;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&first, &basis, widget, &args) != 0) {
        if ((window->flags & 0x200) != 0) {
            N64Eng_GetClipBounds(&value.left, &value.top, &value.right, &value.bottom);
            transformed = value;
            Node_ClampRectToClip(&transformed, &basis);
            N64Eng_SetClipBounds(transformed.left, transformed.top,
                          transformed.right, transformed.bottom);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(window->children, *(sm_dldc *)&args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.left, value.top, value.right, value.bottom);
        }
    }
}

/**
 * Steps the scroll bar's item down by one unless it is at zero.
 * @param scroll scroll bar.
 * @behavior Moves the scroll bar back one item and stops at the first.
 */
void SmpSlider_DecrementSliderItem(struct Scroll *scroll) {
    if (scroll->item > 0) {
        SmpSlider_SetSliderItem(scroll, scroll->item - 1);
    }
}

/**
 * Steps the scroll bar's item up by one unless it is at its maximum.
 * @param scroll scroll bar.
 * @behavior Moves the scroll bar forward one item and stops at the last.
 */
void SmpSlider_IncrementSliderItem(struct Scroll *scroll) {
    if (scroll->item < scroll->count) {
        SmpSlider_SetSliderItem(scroll, scroll->item + 1);
    }
}

/* Puts the menu into state 2 and dims every item whose kind is not 8 to alpha 100. Returns zero. */

/**
 * Sets the state to 2 and the alpha of every item not of kind 8 to 100.
 * @param menu slider whose items are dimmed.
 * @return always zero.
 * @behavior Puts the slider into its idle state and fades every item except kind 8 items to the dim level.
 */
s32 SmpSlider_DimSliderItems(struct SmpControlItemListView *menu) {
    struct SmpControlItemView *item;

    menu->state = 2;
    for (item = menu->items; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 100;
        }
    }
    return 0;
}

/* Puts the menu into state 2 and highlights every item whose kind is not 8 with alpha 200. Returns zero. */

/**
 * Sets the state to 2 and the alpha of every item not of kind 8 to 200.
 * @param menu slider whose items are highlighted.
 * @return always zero.
 * @behavior Puts the slider into its idle state and brightens every item except kind 8 items to the highlight level.
 */
s32 SmpSlider_HighlightSliderItems(struct SmpControlItemListView *menu) {
    struct SmpControlItemView *item;

    menu->state = 2;
    for (item = menu->items; item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 200;
        }
    }
    return 0;
}

#if defined(VERSION_US_REV1)
SmpSliderListEventRecords g_smpSliderListEventRecords = {
    3591,
    30000,
    (unsigned int)g_SmpSlider_DimSliderItemsAddress,
    15,
    30000,
    (unsigned int)addrLow_SmpSlider_HighlightSliderItems,
    16,
    30000,
    (unsigned int)addrLow_SmpList_ResetEntryCommands,
    8,
    30000,
    (unsigned int)addrLow_SmpList_HandleIncrementInput,
    7,
    30000,
    (unsigned int)addrLow_SmpList_HandleDecrementInput,
    3587,
    30000,
    (unsigned int)addrLow_SmpList_DestroyController,
    11,
    30000,
    (unsigned int)addrLow_SmpList_HandleStopEvent,
    3592,
    30000,
    (unsigned int)addrLow_SmpList_UpdateSliderMotion,
    { 0x00000000, 0x00000000, 0x00000000 },
};

/* Zero word after the list button event table; no instruction reads it. */
unsigned int g_listButtonEventTableZeroTail[1] = { 0x00000000 };
#endif
