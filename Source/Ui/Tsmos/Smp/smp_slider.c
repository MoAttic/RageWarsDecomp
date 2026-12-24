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

/**
 * Sets the zoom phase of a fade controller and plays the sound of opening or closing.
 *
 * @behavior Stores the phase. Phase 1 plays flat sound 3703 and phase 2 flat sound 3702.
 * @param object Fade controller.
 * @param mode Phase: 1 opening, 2 closing, 3 open, 4 closed.
 */
void SmpSlider_SetTransitionMode(struct MenuFadeWidget *object, s32 mode) {
    object->phase = mode;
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
 * Reads the zoom phase of a fade controller.
 *
 * @behavior Reads only.
 * @param record Fade controller.
 * @return The phase: 1 opening, 2 closing, 3 open, 4 closed.
 */
s32 SmpSlider_GetTransitionMode(s32 *record) {
    return ((struct MenuFadeWidget *)record)->phase;
}

/**
 * Lets a fade controller animate on each tick.
 *
 * @behavior Sets the running word at offset 0x5C to 1.
 * @param object Fade controller.
 */
void SmpSlider_EnableTransition(struct Access_s32_5C *object) {
    object->field = 1;
}

/**
 * Freezes the zoom animation of a fade controller.
 *
 * @behavior Sets the running word at offset 0x5C to 0.
 * @param object Fade controller.
 */
void SmpSlider_DisableTransition(struct Access_s32_5C *object) {
    object->field = 0;
}

/**
 * Routes a widget event to the first handler in the fade event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_sliderTransitionEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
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
 * Draws nothing: the empty draw handler of the fade controller widget kind.
 *
 * @behavior Has no effect.
 * @param target Not read.
 * @param format Not read.
 */
void SmpSlider_IgnoreFormattedMessage(void *target, const char *format, ...)
{
    float enabled;

    enabled = 1.0f;
    if (enabled) {
    }
}

/**
 * Releases the memory of a fade controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Controller widget to free.
 * @return Always 0.
 */
s32 SmpSlider_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

/**
 * Registers the slider widget kind with the screen manager.
 *
 * @behavior Binds `SmpSlider_DispatchSliderEvent` as event handler and `SmpSlider_DrawSliderWidget` as draw handler of widget kind 2915, with handler flags 3.
 */
void SmpSlider_RegisterSliderClass(void) {
    SmSmngr_RegisterElementHandlers(2915, g_SmpSlider_DispatchSliderEventAddress, g_SmpSlider_DrawSliderWidgetAddress, 3);
}

/**
 * Wraps a widget in a slider controller whose value is shown by the width of a bar widget.
 *
 * @behavior Allocates and zeroes an 88-byte kind 2915 widget, copies the source's header and instance words, records the bar widget and its current width as the full length, sets value 0 and scroll mode 2, takes the source's place in the tree with the source as child, sets the source's resource id to -1 and redirects tree links. The bar width is not changed yet.
 * @param sliderWidgetId Resource id of the widget to wrap.
 * @param childWidgetId Resource id of the bar widget.
 * @param initialTransition Largest value of the slider; MUST NOT be 0.
 * @return The new slider controller.
 * @hazard The lookups and the allocation are not checked for null.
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
 * Reads the value of a slider.
 *
 * @behavior Reads only.
 * @param record Slider controller.
 * @return The current value, normally from 0 to the slider's maximum.
 */
s32 SmpSlider_GetSliderItem(s32 *record) {
    return ((Scroll *)record)->item;
}

/**
 * Sets the value of a slider and resizes its bar to match.
 *
 * @behavior Stores the value and sets the bar widget's width to the value divided by the maximum, times the full length.
 * @param scroll Slider controller; its maximum MUST NOT be 0.
 * @param item New value, 0 to the maximum. It is not clamped.
 */
void SmpSlider_SetSliderItem(struct Scroll *scroll, s32 item) {
    scroll->item = item;
    scroll->bar->itemExtent =(f32) item / (f32) scroll->count * (f32) scroll->length;
}

/**
 * Routes a widget event to the first handler in the slider event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_sliderWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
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
 * Draws the wrapped contents of a slider widget, clipped to the widget's rectangle when its clip flag is set.
 *
 * @behavior Does nothing when `Widget_ComputeWidgetBounds` reports the widget invisible. Otherwise it draws the visible widgets in the child list; with flag 0x200 it narrows the clip bounds to the widget's hit box for that draw and then restores them.
 * @param widget Slider widget to draw.
 * @param args Draw context passed by value: origin, scale, flags and alpha.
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
 * Steps a slider value down by one, stopping at 0.
 *
 * @behavior Unless the value is already at 0, stores the new value and resizes the bar widget.
 * @param scroll Slider controller.
 */
void SmpSlider_DecrementSliderItem(struct Scroll *scroll) {
    if (scroll->item > 0) {
        SmpSlider_SetSliderItem(scroll, scroll->item - 1);
    }
}

/**
 * Steps a slider value up by one, stopping at the maximum.
 *
 * @behavior Unless the value is already at the maximum, stores the new value and resizes the bar widget.
 * @param scroll Slider controller.
 */
void SmpSlider_IncrementSliderItem(struct Scroll *scroll) {
    if (scroll->item < scroll->count) {
        SmpSlider_SetSliderItem(scroll, scroll->item + 1);
    }
}

/**
 * Stops held scrolling of a slider and dims its children.
 *
 * @behavior Sets the scroll mode to 2 (idle) and the alpha of each direct child whose kind is not 8 to 100.
 * @param menu Slider controller.
 * @return Always 0.
 */
s32 SmpSlider_DimSliderItems(struct MenuSliderWidget *menu) {
    struct Widget *item;

    menu->mode = 2;
    for (item = ((struct Widget *)menu)->child;item != 0; item = item->next) {
        if (item->kind != 8) {
            item->alpha = 100;
        }
    }
    return 0;
}

/**
 * Stops held scrolling of a slider and highlights its children.
 *
 * @behavior Sets the scroll mode to 2 (idle) and the alpha of each direct child whose kind is not 8 to 200.
 * @param menu Slider controller.
 * @return Always 0.
 */
s32 SmpSlider_HighlightSliderItems(struct MenuSliderWidget *menu) {
    struct Widget *item;

    menu->mode = 2;
    for (item = ((struct Widget *)menu)->child;item != 0; item = item->next) {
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
