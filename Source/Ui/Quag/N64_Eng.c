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
#include "Frontend/widget_drawtextwidget.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Ui/ui_address_symbols.h"
#include "Data/Ui/numeric_widget_event_table.h"
#include "Data/Ui/ribbon_blend_resource_data.h"
#include "System/engine_data_source.h"
#include "N64eng/n64eng.h"
#include "Engine/Audio/T2SoundElement.h"

/**
 * Sets the clip rectangle of numeric widgets.
 * @param left left edge.
 * @param top top edge.
 * @param right right edge.
 * @param bottom bottom edge.
 * @behavior Limits where numeric widgets draw to the given rectangle until it is changed again.
 */
void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom) {
    g_numericWidgetClipLeft = left;
    g_numericWidgetClipTop = top;
    g_numericWidgetClipRight = right;
    g_numericWidgetClipBottom = bottom;
}

/**
 * Reads the clip rectangle of numeric widgets.
 * @param leftOut receives the left edge.
 * @param topOut receives the top edge.
 * @param rightOut receives the right edge.
 * @param bottomOut receives the bottom edge.
 * @behavior Reports the rectangle that numeric widgets are currently clipped to.
 */
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut) {

    *leftOut = g_numericWidgetClipLeft;
    *topOut = g_numericWidgetClipTop;
    *rightOut = g_numericWidgetClipRight;
    *bottomOut = g_numericWidgetClipBottom;
}

/**
 * Reads the engine clock in seconds.
 * @return the normalized counter value.
 * @behavior Reports the time since the engine clock started, in seconds.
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
 * Performs no operation.
 * @behavior Does nothing, so callers that expect a render hook can invoke it freely.
 */
void N64Eng_RenderNoop(void) {
}

/**
 * Resets the rectangle renderer state.
 * @behavior Returns the rectangle renderer to its initial state so the next draw starts clean.
 */
void N64Eng_ResetRenderState(void) { Rect_ResetRenderState(); }

/**
 * Copies the reference viewport width and height to the outputs.
 * @param widthOut receives the width.
 * @param heightOut receives the height.
 * @behavior Reports the width and height of the reference viewport that interface layouts are authored against.
 */
void N64Eng_GetScreenSize(int *widthOut, int *heightOut) {
    *widthOut = g_hudReferenceViewportWidth;
    *heightOut = g_hudReferenceViewportHeight;
}

/**
 * Reads the interface frame counter.
 * @return the frame count.
 * @behavior Reports how many interface frames have been counted so far.
 */
int N64Eng_GetFrameCounter(void) {
    return g_uiFrameCounter;
}

/**
 * Increments the global interface frame counter.
 * @behavior Moves the frame count read by the counter getter forward by one.
 */
void N64Eng_AdvanceFrameCounter(void) {
    g_uiFrameCounter += 1;
}

/**
 * Registers the event and draw handlers of the numeric widget class, 2917, with the screen manager.
 * @behavior Makes the screen manager route events and draws for kind 2917 widgets to the numeric widget handlers.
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
 * Calls the numeric widget handler whose event matches and whose actor kind equals the target's id or the 30000 wildcard.
 * @param eventTarget tree node the event targets.
 * @param eventId event identifier to match.
 * @param eventCode first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param repeatCount third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Finds the numeric widget handler that accepts the event for the target and runs it, returning its result or zero when none matches.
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
 * Draws the visible children of a numeric widget inside its clip rectangle and restores the previous clip.
 * @param widget numeric widget.
 * @param args draw context holding the origin, scale, flags and alpha.
 * @behavior Draws the visible children of a numeric widget only inside its clip rectangle, then restores the clip that was set before.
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
 * Steps a numeric widget's value down by one, wrapping to the maximum when wrapping is on, or stopping at the minimum.
 * @param widgetStorage numeric widget record.
 * @behavior Lowers the widget value by one. At the minimum it wraps to the maximum when wrapping is on and otherwise stays put.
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
 * Steps a numeric widget's value up by one, wrapping to the minimum when wrapping is on, or stopping at the maximum.
 * @param widgetStorage numeric widget record.
 * @behavior Raises the widget value by one. At the maximum it wraps to the minimum when wrapping is on and otherwise stays put.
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
 * Resets the controller state and progress and gives every linked entry not of kind 8 the command 100.
 * @param object command list controller.
 * @return always zero.
 * @behavior Restarts the controller and tells each linked entry except those of kind 8 to run command 100.
 */
int N64Eng_SetLinkedCommand100(struct CommandListController *object) {
    struct LinkedCommandEntry *record = object->entries;
    object->state = 2;
    object->progress = 0;
    while (record != 0) {
        if (record->kind != 8) {
            record->command = 100;
        }
        record = record->next;
    }
    return 0;
}

/**
 * Resets the controller state and progress and gives every linked entry not of kind 8 the command 200.
 * @param object command list controller.
 * @return always zero.
 * @behavior Restarts the controller and tells each linked entry except those of kind 8 to run command 200.
 */
int N64Eng_SetLinkedCommand200(struct CommandListController *object) {
    struct LinkedCommandEntry *record = object->entries;
    object->state = 2;
    object->progress = 0;
    while (record != 0) {
        if (record->kind != 8) {
            record->command = 200;
        }
        record = record->next;
    }
    return 0;
}

/**
 * Resets the controller state and progress, plays a sound and gives every linked entry not of kind 8 the command 100.
 * @param commandListController command list controller.
 * @return always zero.
 * @behavior Behaves like the plain command 100 reset and also plays the interface sound so the change is audible.
 */
s32 N64Eng_SetLinkedCommand100WithSound(struct CommandListController *commandListController) {
    struct LinkedCommandEntry *p;

    commandListController->state = 2;
    commandListController->progress = 0;
    SoundElement_PlayFlatSound(3700);
    p = commandListController->entries;
    if (p != 0) {
        do {
            if (p->kind != 8) {
                p->command = 100;
            }
            p = p->next;
        } while (p != 0);
    }
    return 0;
}

/**
 * Handles an increment event: resets the repeat state on a small repeat value and, on a press, steps the value up and plays a sound.
 * @param widgetStorage numeric widget record.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param eventValue event value, only 1 acts.
 * @param fifth repeat amount compared with the control repeat limit.
 * @return always zero.
 * @behavior Raises a numeric widget with a sound on each press, and restarts the hold repeat when the repeat count is small.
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
 * Handles a decrement event: resets the repeat state on a small repeat value and, on a press, steps the value down and plays a sound.
 * @param widgetStorage numeric widget record.
 * @param eventId unused event identifier.
 * @param eventPayload unused event data.
 * @param eventValue event value, only 1 acts.
 * @param fifth repeat amount compared with the control repeat limit.
 * @return always zero.
 * @behavior Lowers a numeric widget with a sound on each press, and restarts the hold repeat when the repeat count is small.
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
 * For an event of kind 3 with a subcode of 6 or 7, sets the controller state to 2 and clears its progress.
 * @param object command list controller.
 * @param eventKind unused event identifier.
 * @param event event word whose high 16 bits give the event kind.
 * @param subcode event subcode.
 * @return always zero.
 * @behavior Stops the hold repeat of a selection control when its release or cancel event arrives.
 */
int N64Eng_CancelSelectionRepeat(void *object, int eventKind, unsigned int event, int subcode) {
    struct CommandListController *controller = object;
    if ((event >> 16) == 3 && subcode < 8 && subcode >= 6) {
        controller->state = 2;
        controller->progress = 0;
    }
    return 0;
}

/**
 * Counts ticks while the controller state is 0 or 1 and, after ten, steps the value down in state 0 or up in state 1.
 * @param widget command list controller.
 * @return always zero.
 * @behavior Waits ten ticks of a held selection control, then steps the widget one value in the held direction.
 */
s32 TickSelectionRepeat(void *widget) {
    struct CommandListController *cmd = widget;

    switch (cmd->state) {
    case 0:
        if (++cmd->progress > 10) {
            N64Eng_DecrementNumericWidget(cmd);
        }
        break;
    case 1:
        if (++cmd->progress > 10) {
            N64Eng_IncrementNumericWidget(cmd);
        }
        break;
    case 2:
        break;
    }
    return 0;
}

/**
 * Frees a numeric widget allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the numeric widget's memory to the allocator, after which the widget must not be used.
 */
s32 N64Eng_FreeNumericWidget(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

#if defined(VERSION_DE)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_DE)
extern char g_N64engData[12];
#endif

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE)
extern NumericWidgetEventTable g_engDispatchNumericWidgetEventWords;
#endif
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

#if defined(VERSION_US_REV1)
extern EventHandlerRecord g_numericWidgetEventIds_StorageWords[9];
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

#if defined(VERSION_US_REV1)
extern char g_N64engEncodedTextWords[12];
#endif

#if defined(VERSION_US_REV1)
extern char s_petrText[4];
#endif
