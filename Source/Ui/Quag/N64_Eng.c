#include "Ui/Quag/N64_Eng.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/gfx.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/menu.h"
#include "Common/statepair.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Common/widget_tree.h"
#include "Frontend/text_render.h"
struct TextWidget;
#include "Frontend/widget_findwidgetatpoint.h"
#include "Ui/ui_address_symbols.h"
#include "Data/Ui/numeric_widget_event_table.h"
#include "Data/Ui/ribbon_blend_resource_data.h"
#include "System/engine_data_source.h"
#include "N64eng/n64eng.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/smos.h"

/**
 * Sets the clip rectangle used by interface drawing.
 * @behavior Writes the four g_numericWidgetClip globals.
 * @param left left edge in screen pixels.
 * @param top top edge in screen pixels.
 * @param right right edge in screen pixels.
 * @param bottom bottom edge in screen pixels.
 */
void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom) {
    g_numericWidgetClipLeft = left;
    g_numericWidgetClipTop = top;
    g_numericWidgetClipRight = right;
    g_numericWidgetClipBottom = bottom;
}

/**
 * Reads the current interface clip rectangle.
 * @behavior Copies the four clip globals to the outputs.
 * @param leftOut receives the left edge.
 * @param topOut receives the top edge.
 * @param rightOut receives the right edge.
 * @param bottomOut receives the bottom edge.
 */
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut) {

    *leftOut = g_numericWidgetClipLeft;
    *topOut = g_numericWidgetClipTop;
    *rightOut = g_numericWidgetClipRight;
    *bottomOut = g_numericWidgetClipBottom;
}

/**
 * Reads the system timer in seconds.
 * @behavior Divides osGetTime by g_systemClockFrequency; no side effects.
 * @return elapsed seconds.
 */
f64 N64Eng_GetTimeSeconds(void) {
    return
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
Gfx_GetConvertedCounterRatio
#else
Gfx_GetNormalizedCounter
#endif
() - (0.0);
}

/**
 * Empty render hook.
 * @behavior Does nothing.
 */
void N64Eng_RenderNoop(void) {
}

/**
 * Invalidates the cached rectangle render state.
 * @behavior Calls Rect_ResetRenderState, which clears the cached combine, texture and color state if it is marked active.
 */
void N64Eng_ResetRenderState(void) { Rect_ResetRenderState(); }

/**
 * Reads the size of the HUD reference viewport.
 * @behavior No side effects.
 * @param widthOut receives the width in pixels.
 * @param heightOut receives the height in pixels.
 */
void N64Eng_GetScreenSize(int *widthOut, int *heightOut) {
    *widthOut = g_hudReferenceViewportWidth;
    *heightOut = g_hudReferenceViewportHeight;
}

/**
 * Reads the interface frame counter.
 * @behavior No side effects.
 * @return g_uiFrameCounter.
 */
int N64Eng_GetFrameCounter(void) {
    return g_uiFrameCounter;
}

/**
 * Counts one interface frame.
 * @behavior Increments g_uiFrameCounter.
 */
void N64Eng_AdvanceFrameCounter(void) {
    g_uiFrameCounter += 1;
}

/**
 * Registers the handlers of the numeric widget class, id 2917.
 * @behavior Installs the numeric widget event dispatcher and child drawer in the screen manager's handler table with flags 3.
 */
void N64Eng_RegisterNumericWidgetClass(void) {
    SmSmngr_RegisterElementHandlers(2917, N64Eng_DispatchNumericWidgetEvent_Address, N64Eng_DrawNumericWidgetChildren_Address, 3);
}

#ifdef VERSION_DE
#endif
#ifdef VERSION_EU
#endif
#ifdef VERSION_EU_X
#endif
#ifdef VERSION_US
#endif
#ifdef VERSION_US_REV1
#endif

/**
 * Runs the first numeric widget handler registered for an event.
 * @behavior Walks the handler table up to its null handler and calls the first entry whose event matches and whose actor kind is the target's id or the wildcard 30000, passing all five arguments.
 * @param eventTarget widget receiving the event.
 * @param eventId event identifier.
 * @param eventCode first event argument; for controller events the source word.
 * @param eventValue second event argument; its meaning depends on the event.
 * @param repeatCount third event argument; for direction events the axis deflection.
 * @return the handler's result, or 0 when no entry matches.
 */
s32 N64Eng_DispatchNumericWidgetEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_numericWidgetEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_numericWidgetEventHandlers;
        offset = 0;
        do {
            if (((s32 *) (((char *) (&g_numericWidgetEventIds)) + offset))[0] == eventId) {
                actor_kind = eventTarget->id;
                table_kind = ((s32 *) (((char *) (&g_numericWidgetEventActorKinds)) + offset))[0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}

/**
 * Draws the children of a numeric widget, clipped to it when widget flag 0x200 is set.
 * @behavior Does nothing when the widget bounds computation rejects the widget. Otherwise, for flag 0x200, narrows the global clip to the widget, draws the child list and restores the previous clip.
 * @param widget numeric widget.
 * @param args draw context passed by value and updated by the bounds computation before the children receive it.
 * @note The result of Node_ClampRectToClip is ignored, so a widget outside the clip still draws through a clip rectangle 1 pixel wide or high.
 */
void N64Eng_DrawNumericWidgetChildren(void *widget, Args args) {
    struct WidgetRect first;
    struct WidgetRect basis;
    struct WidgetRect value;
    struct WidgetRect transformed;
    s32 changed;

    changed = 0;
    if (Widget_ComputeWidgetBounds(&first, &basis, widget, &args) != 0) {
        if ((((Widget *)widget)->flags & 0x200) != 0) {
            N64Eng_GetClipBounds(&value.left, &value.top, &value.right, &value.bottom);
            transformed = value;
            Node_ClampRectToClip(&transformed, &basis);
            N64Eng_SetClipBounds(transformed.left, transformed.top,
                          transformed.right, transformed.bottom);
            changed = 1;
        }
        Widget_DrawVisibleSiblings(((struct Tree *)widget)->child, *(sm_dldc *)&args);
        if (changed != 0) {
            N64Eng_SetClipBounds(value.left, value.top, value.right, value.bottom);
        }
    }
}

/**
 * Lowers a numeric widget's value by one, wrapping or stopping at the minimum.
 * @behavior With wrapping off, does nothing unless the value exceeds the minimum. With wrapping on, the minimum becomes the maximum. A change also reformats the widget's text.
 * @param widgetStorage numeric widget record.
 */
void N64Eng_DecrementNumericWidget(void *widgetStorage)
{
    RecordN64EngCreateNumericWidget *object = widgetStorage;
  s32 currentValue;
  s32 wrappingValue;
  s32 nextValue;
  if ((object->wrapEnabled) == 0)
  {
    currentValue = object->value;
    if ((object->minimumValue) < currentValue)
    {
      nextValue = currentValue - 1;
      goto block_7;
    }
  }
  else
  {
    wrappingValue = object->value;
    if (wrappingValue == (object->minimumValue))
    {
      object->value = object->maximumValue;
    }
    else
    {
      object->value = wrappingValue - 1;
    }
    nextValue = object->value;
    block_7:
    N64Eng_SetNumericWidgetValue(object, nextValue);

  }
}

void N64Eng_IncrementNumericWidget(void *widgetStorage);

/**
 * Raises a numeric widget's value by one, wrapping or stopping at the maximum.
 * @behavior With wrapping off, does nothing unless the value is below the maximum. With wrapping on, the maximum becomes the minimum. A change also reformats the widget's text.
 * @param widgetStorage numeric widget record.
 */
void N64Eng_IncrementNumericWidget(void *widgetStorage)
{
    RecordN64EngCreateNumericWidget *object = widgetStorage;
  s32 currentValue;
  s32 wrappingValue;
  s32 nextValue;
  if ((object->wrapEnabled) == 0)
  {
    currentValue = object->value;
    if (currentValue < (object->maximumValue))
    {
      nextValue = currentValue + 1;
      goto block_7;
    }
  }
  else
  {
    wrappingValue = object->value;
    if (wrappingValue == (object->maximumValue))
    {
      object->value = object->minimumValue;
    }
    else
    {
      object->value = wrappingValue + 1;
    }
    nextValue = object->value;
    block_7:
    N64Eng_SetNumericWidgetValue(object, nextValue);
  }
}

/**
 * Stops any held stepping and sets the widget's children to alpha 100.
 * @behavior Sets the step state to idle (2), clears the hold counter and writes 100 to the alpha byte of every child whose kind is not 8. Bound to event 0xE07.
 * @param object numeric widget.
 * @return always 0.
 */
int N64Eng_SetLinkedCommand100(struct CommandListController *object) {
    struct Widget *record = object->widget.child;
    object->stepState = 2;
    object->repeatCount = 0;
    while (record != 0) {
        if (record->kind != 8) {
            record->alpha = 100;
        }
        record = record->next;
    }
    return 0;
}

/**
 * Stops any held stepping and sets the widget's children to alpha 200.
 * @behavior Sets the step state to idle (2), clears the hold counter and writes 200 to the alpha byte of every child whose kind is not 8. Bound to event 15.
 * @param object numeric widget.
 * @return always 0.
 */
int N64Eng_SetLinkedCommand200(struct CommandListController *object) {
    struct Widget *record = object->widget.child;
    object->stepState = 2;
    object->repeatCount = 0;
    while (record != 0) {
        if (record->kind != 8) {
            record->alpha = 200;
        }
        record = record->next;
    }
    return 0;
}

/**
 * Stops any held stepping, plays a sound and sets the widget's children to alpha 100.
 * @behavior Sets the step state to idle (2), clears the hold counter, plays flat sound 3700 and writes 100 to the alpha byte of every child whose kind is not 8. Bound to event 16.
 * @param commandListController numeric widget.
 * @return always 0.
 */
s32 N64Eng_SetLinkedCommand100WithSound(struct CommandListController *commandListController) {
    struct Widget *p;

    commandListController->stepState = 2;
    commandListController->repeatCount = 0;
    SoundElement_PlayFlatSound(3700);
    p = commandListController->widget.child;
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
 * Handles the increment direction event of a numeric widget.
 * @behavior If the deflection is below the axis threshold, idles the stepping and clears the hold counter. If eventValue is 1, selects upward stepping, raises the value once and plays flat sound 3713.
 * @param widgetStorage numeric widget record.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param eventValue 1 for a new press or threshold crossing; other values change no value.
 * @param fifth signed axis deflection; buttons send 10000.
 * @return always 0.
 */
s32 N64Eng_HandleNumericIncrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth) {
    RecordN64EngCreateNumericWidget *object = widgetStorage;
    s32 repeatMagnitude;

    repeatMagnitude = XMath_AbsoluteInteger(fifth);
    if (repeatMagnitude < Smos_GetControlRepeatLimit()) {
        object->stepState = 2;
        object->repeatCount = 0;
    }
    if (eventValue != 1) {
        return 0;
    }
    object->stepState = eventValue;
    N64Eng_IncrementNumericWidget(object);
    SoundElement_PlayFlatSound(3713);
    return 0;
}

/**
 * Handles the decrement direction event of a numeric widget.
 * @behavior If the deflection is below the axis threshold, idles the stepping and clears the hold counter. If eventValue is 1, selects downward stepping, lowers the value once and plays flat sound 3713.
 * @param widgetStorage numeric widget record.
 * @param eventId not read.
 * @param eventPayload not read.
 * @param eventValue 1 for a new press or threshold crossing; other values change no value.
 * @param fifth signed axis deflection; buttons send 10000.
 * @return always 0.
 */
s32 N64Eng_HandleNumericDecrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth) {
    RecordN64EngCreateNumericWidget *object = widgetStorage;
    s32 repeatMagnitude;

    repeatMagnitude = XMath_AbsoluteInteger(fifth);
    if (repeatMagnitude < Smos_GetControlRepeatLimit()) {
        object->stepState = 2;
        object->repeatCount = 0;
    }
    if (eventValue != 1) {
        return 0;
    }
    object->stepState = 0;
    N64Eng_DecrementNumericWidget(object);
    SoundElement_PlayFlatSound(3713);
    return 0;
}

/**
 * Stops held stepping when D-pad left or right is released.
 * @behavior When the source word's high half is 3 and the control is 6 or 7, sets the step state to idle and clears the hold counter.
 * @param object numeric widget.
 * @param eventKind not read.
 * @param event controller source word of the release event.
 * @param subcode released control number.
 * @return always 0.
 */
int N64Eng_CancelSelectionRepeat(void *object, int eventKind, unsigned int event, int subcode) {
    struct CommandListController *controller = object;
    if ((event >> 16) == 3 && subcode < 8 && subcode >= 6) {
        controller->stepState = 2;
        controller->repeatCount = 0;
    }
    return 0;
}

/**
 * Auto-repeats a held numeric widget step.
 * @behavior In step state 0 (down) or 1 (up), increments the hold counter and, once it exceeds 10, steps the value on every call without a sound. State 2 does nothing. Bound to event 0xE08.
 * @param widget numeric widget.
 * @return always 0.
 */
s32 TickSelectionRepeat(void *widget) {
    struct CommandListController *cmd = widget;

    switch (cmd->stepState) {
    case 0:
        if (++cmd->repeatCount > 10) {
            N64Eng_DecrementNumericWidget(cmd);
        }
        break;
    case 1:
        if (++cmd->repeatCount > 10) {
            N64Eng_IncrementNumericWidget(cmd);
        }
        break;
    case 2:
        break;
    }
    return 0;
}

/**
 * Frees a numeric widget when it is destroyed.
 * @behavior Calls Cache_FreeMemory. Bound to event 0xE03.
 * @param allocation numeric widget, which MUST NOT be used afterwards.
 * @return always 0.
 */
s32 N64Eng_FreeNumericWidget(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

#if defined(VERSION_DE)
/* bytes live in the preceding array */
#endif

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_EU)
NumericWidgetEventTable g_engDispatchNumericWidgetEventWords = {
    {
        { 0xe07, 30000, N64Eng_SetLinkedCommand100_EventHandlerAddress },
        { 0xf, 30000, N64Eng_SetLinkedCommand200_EventHandlerAddress },
        { 0x10, 30000, N64Eng_SetLinkedCommand100WithSound_EventHandlerAddress },
        { 0x8, 30000, N64Eng_HandleNumericIncrement_EventHandlerAddress },
        { 0x7, 30000, N64Eng_HandleNumericDecrement_EventHandlerAddress },
        { 0xe03, 30000, N64Eng_FreeNumericWidget_EventHandlerAddress },
        { 0xb, 30000, N64Eng_CancelSelectionRepeat_EventHandlerAddress },
        { 0xe08, 30000, TickSelectionRepeat_EventHandlerAddress },
        { 0x0, 0, 0 },
    },
    0x0,
};
#endif
#if defined(VERSION_EU_X)
NumericWidgetEventTable g_engDispatchNumericWidgetEventWords = {
    {
        { 0xe07, 30000, N64Eng_SetLinkedCommand100_EventHandlerAddress },
        { 0xf, 30000, N64Eng_SetLinkedCommand200_EventHandlerAddress },
        { 0x10, 30000, N64Eng_SetLinkedCommand100WithSound_EventHandlerAddress },
        { 0x8, 30000, N64Eng_HandleNumericIncrement_EventHandlerAddress },
        { 0x7, 30000, N64Eng_HandleNumericDecrement_EventHandlerAddress },
        { 0xe03, 30000, N64Eng_FreeNumericWidget_EventHandlerAddress },
        { 0xb, 30000, N64Eng_CancelSelectionRepeat_EventHandlerAddress },
        { 0xe08, 30000, TickSelectionRepeat_EventHandlerAddress },
        { 0x0, 0, 0 },
    },
    0x496e7669,
};
#endif
#if defined(VERSION_US)
NumericWidgetEventTable g_engDispatchNumericWidgetEventWords = {
    {
        { 0xe07, 30000, N64Eng_SetLinkedCommand100_EventHandlerAddress },
        { 0xf, 30000, N64Eng_SetLinkedCommand200_EventHandlerAddress },
        { 0x10, 30000, N64Eng_SetLinkedCommand100WithSound_EventHandlerAddress },
        { 0x8, 30000, N64Eng_HandleNumericIncrement_EventHandlerAddress },
        { 0x7, 30000, N64Eng_HandleNumericDecrement_EventHandlerAddress },
        { 0xe03, 30000, N64Eng_FreeNumericWidget_EventHandlerAddress },
        { 0xb, 30000, N64Eng_CancelSelectionRepeat_EventHandlerAddress },
        { 0xe08, 30000, TickSelectionRepeat_EventHandlerAddress },
        { 0x0, 0, 0 },
    },
    0x400,
};
#endif
#endif

#if !(defined(VERSION_DE))
const char k_InitfrontendmenusData[23] =
    "..\\DATA\\TScredData.exp\000";
#endif

#if defined(VERSION_EU)
s32 g_tsmosFloatWordTable[4] = { 0, 0, 0, 1 };
#endif

#if defined(VERSION_EU_X)
s32 g_tsmosUpdateFrontendWritable[4] = { 0, 0, 0, 1 };
#endif