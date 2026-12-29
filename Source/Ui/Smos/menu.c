#include "Ui/Quag/N64_Eng.h"
#include "Common/shared_menureply.h"
#include "Common/widget_texture_retention.h"
#include "Common/player_join_requests.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Ui/Smos/SM_SMngr.h"
#include "Resmgr/stream.h"
#include "Math/math_controller_events.h"
#include "Scene/cache_allocateresourceat.h"
#include "menu.h"
#include "Frontend/frontend.h"
#include "Ui/smsmngr_initializescreenmanager.h"
#include "Common/widget_tree.h"
#include "Frontend/text_render.h"
struct TextWidget;
#include "Frontend/node.h"
#include "Frontend/widget.h"

/**
 * Delivers an event to an element of the current screen; the inline counterpart of Menu_RouteElementEvent.
 * @behavior Delivers nothing when value is a valid screen number other than the current owner, equals
 *     ScreenManager.focus, or no screen is stacked. Otherwise the menu callback runs first with the handled flag
 *     cleared; unless it marks the event handled, the screen's primary id goes to
 *     SmSmngr_DispatchPrimaryScreenEvent and any other id to DispatchElementEvent. The handled flag is restored.
 * @param value id of the target element or screen.
 * @param event menu event code.
 * @param source first event payload word.
 * @param amount second event payload word.
 * @param context third event payload word.
 * @return the result of the callback or dispatcher that ran; 0 when the event is not delivered.
 */
static inline s32 send_event(s32 value, s32 event, s32 source, s32 amount, s32 context) {
    ScreenManager *manager;
    s32 locked;
    s32 index;
    s32 minusOne;
    s32 saved;
    s32 result;

    if (Node_IsValidScreenIndex(value) != 0) {
        if (value != g_screenManager->screens[g_screenManager->current].owner) {
            return 0;
        }
    }
    manager = g_screenManager;
    locked = manager->focus;
    index = manager->current;
    minusOne = -1;
    if ((value == locked) || (index == minusOne)) {
        return 0;
    }
    if (g_screenManager->callback != 0) {
        saved = g_screenManager->handled;
        g_screenManager->handled = 0;
        result = g_screenManager->callback(event, source, amount, context);
        if (g_screenManager->handled == 1) {
            g_screenManager->handled = saved;
            return result;
        }
        g_screenManager->handled = saved;
    }
    if (value == g_screenManager->screens[g_screenManager->current].primary->id) {
        result = SmSmngr_DispatchPrimaryScreenEvent(event, source, amount, context);
    } else {
        result = DispatchElementEvent(value, event, source, amount, context);
    }
    return result;
}

typedef s32 (*MenuEventCallback)(s32, s32, s32, s32);


/**
 * Removes the top screen from the screen stack and releases what it loaded.
 * @behavior When the slot holds a loaded screen, calls SmSmngr_DeactivateCurrentScreen with the owner of the slot
 *     below, frees the slot's stream buffer and releases the archive entry named by the primary element id. Clears
 *     the slot's primary, owner and focus, decrements current and lowers lowIndex to it when needed.
 * @invariant A screen MUST be stacked (current >= 0) when this is called.
 * @hazard When the last screen (current == 0) is popped with a loaded primary, the owner passed on is read from
 *     screens[-1], outside the stack.
 * @hazard A slot whose screen was already released (primary == 0) keeps its stream buffer: the storage is not
 *     freed here, and a later save into the slot appends after the old bytes.
 */
void Menu_PopScreen(void) {
    s32 index;

    if (g_screenManager->screens[g_screenManager->current].primary != 0) {
        SmSmngr_DeactivateCurrentScreen(g_screenManager->screens[g_screenManager->current - 1].owner);
        StreamBufferFree(&g_screenManager->screens[g_screenManager->current].data);
        {
            Element *element = g_screenManager->screens[g_screenManager->current].primary;
            Node_ReleaseReferencedBuffer(element->id);
        }
    }
    g_screenManager->screens[g_screenManager->current].primary = 0;
    g_screenManager->screens[g_screenManager->current].owner = 0;
    g_screenManager->screens[g_screenManager->current].focus = 0;
    index = g_screenManager->current - 1;
    g_screenManager->current = index;
    if (index < g_screenManager->lowIndex) {
        g_screenManager->lowIndex = index;
    }
}

/**
 * Draws the stacked screens from lowIndex up to the current one, with a draw event before and after.
 * @behavior Builds the draw arguments from the stored origin and screen size with alpha 255, resets
 *     g_menuEventCount, and updates s_menuLastDrawTick. Sends event 3594 with value 0 and the arguments, draws
 *     each screen's primary widget tree, resets the text clip and render state, then sends event 3594 with value
 *     1. Both events carry the elapsed ticks as context (0 on the first call). Resets g_menuElementLoadCount.
 */
void Menu_DrawScreenStack(void) {
    MenuDrawEventArgs args;
    struct WidgetRect first;
    struct WidgetRect basis;
    s32 delta;
    s32 index;
    s32 now;

    args.x = g_screenManager->eventArgument0;
    args.y = g_screenManager->eventArgument1;
    args.alpha = 0xFF;
    args.flags = 0;
    args.xScale = g_menuDefaultEventWord;
    args.yScale = g_menuDefaultEventWord;
    args.clipLeft = g_screenManager->eventArgument0;
    g_menuEventCount = 0;
    args.clipTop = g_screenManager->eventArgument1;
    args.clipRight = g_screenDrawWidth - 1;
    args.clipBottom = g_screenDrawHeight - 1;

    now = (s32)(N64Eng_GetTimeSeconds() * g_menuTimeTickScale);
    if (s_menuLastDrawTick == 0) {
        s_menuLastDrawTick = now;
    }
    delta = now - s_menuLastDrawTick;
    s_menuLastDrawTick = now;
    DispatchScreenRangeEvent(0, 3594, 0, &args, delta);

    /* Each screen from the lowest to the current one is drawn; the screen table is read again
       for every use, since a draw may move it. */
    index = g_screenManager->lowIndex;
    if (g_screenManager->current >= index) {
        s32 offset = index * sizeof(ScreenEntry);

        do {
            index++;
            N64Eng_RenderNoop();
            Widget_DrawVisibleWidgetClipped(((ScreenEntry *)(offset + (s32)g_screenManager->screens))->primary,
                                            *(sm_dldc *)&args);
            Widget_ResetTextClipBounds();
            N64Eng_ResetRenderState();
            Widget_ComputeWidgetBounds(&first, &basis,
                                       ((ScreenEntry *)(offset + (s32)g_screenManager->screens))->primary, &args);
            offset += sizeof(ScreenEntry);
        } while (g_screenManager->current >= index);
    }
    DispatchScreenRangeEvent(0, 3594, 1, 0, delta);
    g_menuElementLoadCount = 0;
}

/**
 * Moves the current screen's focus to an element and notifies the old and new elements.
 * @behavior Does nothing when the element's widget kind has no registered handler. Otherwise sends event 16 (focus
 *     lost) to the previously focused element, stores the new element as the screen's focus and sends it event 15
 *     (focus gained).
 * @param id resource id of the element to focus; it MUST exist on the current screen.
 * @hazard The result of FindMenuElement is dereferenced without a null check.
 */
void Menu_SetFocusedElement(s32 id) {
    Element *previous;

    if (FindKindHandler(FindMenuElement(id)->kind) == 0) {
        return;
    }
    previous = g_screenManager->screens[g_screenManager->current].focus;
    if (previous != 0) {
        send_event(previous->id, 16,0,0,0);
    }
    g_screenManager->screens[g_screenManager->current].focus = FindMenuElement(id);
    send_event(id, 15,0,0,0);
}

/**
 * Pops the drawn screens, then frees the screen manager and the controller event state.
 * @behavior Pops every screen from current down to the lowIndex held on entry, with a deactivate pending for each.
 *     Sends event 3589 to the menu callback, frees the element cache, screen stack and manager, clears
 *     g_screenManager, frees the controller event state and clears the resource initialization flag.
 * @hazard Slots below lowIndex are not popped, so any stream buffer still held by them is lost when the screen
 *     stack is freed.
 */
void Menu_DestroyScreenManager(void) {
    ScreenManager *manager;
    s32 lowIndex;
    s32 one;

    manager = g_screenManager;
    lowIndex = manager->lowIndex;
    if (manager->current >= lowIndex) {
        one = 1;
        do {
            manager->screenChangePending = one;
            Menu_PopScreen();
            manager = g_screenManager;
        } while (manager->current >= lowIndex);
    }
    if (g_screenManager->callback != 0) {
        g_screenManager->callback(3589, 0, 0, 0);
    }
    if (g_screenManager->cache != 0) {
        Cache_FreeMemory(g_screenManager->cache);
    }
    Cache_FreeMemory(g_screenManager->screens);
    Cache_FreeMemory(g_screenManager);
    g_screenManager = 0;
    Controller_FreeControllerContext();
    Node_NoOperation();
    Node_ClearResourceInitializationFlag();
}

/**
 * Installs the callback that sees menu events before the screens do.
 * @behavior Stores the callback in the screen manager and, when it is not null, calls it at once with event 3588.
 * @param callback callback to install, or 0 to remove it. It MUST call MarkMenuEventHandled to keep an event from
 *     the screens.
 */
void Menu_SetEventCallback(MenuEventCallback callback) {
    g_screenManager->callback = callback;
    if (callback != 0) {
        callback(3588, 0, 0, 0);
    }
}

/**
 * Sets or clears bit 0 of the screen manager's paging word.
 * @behavior Writes ScreenManager.paging; the other bits are kept.
 * @param enabled nonzero sets the bit, 0 clears it.
 */
void Menu_SetPagingEnabled(s32 enabled) {
    if (enabled != 0) {
        g_screenManager->paging = (s32) (g_screenManager->paging | 1);
        return;
    }
    g_screenManager->paging = (s32) (g_screenManager->paging & ~1);
}

/**
 * Stores a screen owner override value.
 * @behavior Writes g_menuScreenOwnerOverride. GetMenuScreenOwner does not read it.
 * @param screenOwner value to store.
 */
void Menu_SetScreenOwnerOverride(int screenOwner) {
    g_menuScreenOwnerOverride = screenOwner;
}

/**
 * Delivers an event to one element of the current screen, giving the menu callback first refusal.
 * @behavior Delivers nothing when value is a valid screen number other than the current owner, equals
 *     ScreenManager.focus (the owner that was current before the last screen switch), or no screen is stacked.
 *     Otherwise the menu callback runs first; unless it marks the event handled, the screen's primary id goes to
 *     SmSmngr_DispatchPrimaryScreenEvent and any other id to DispatchElementEvent. The handled flag is restored.
 * @param value id of the target element or screen.
 * @param event menu event code.
 * @param source first event payload word.
 * @param control second event payload word.
 * @param extra third event payload word.
 * @return the result of the callback or dispatcher that ran; 0 when the event is not delivered.
 */
s32 Menu_RouteElementEvent(s32 value, s32 event, s32 source, s32 control, s32 extra) {
    ScreenManager *manager;
    s32 blockedValue;
    s32 index;
    s32 minusOne;
    s32 saved;
    s32 result;
    Element *element;

    if (Node_IsValidScreenIndex(value) != 0) {
        if (value != g_screenManager->screens[g_screenManager->current].owner) {
            return 0;
        }
    }
    manager = g_screenManager;
    blockedValue = manager->focus;
    index = manager->current;
    minusOne = -1;
    if ((value == blockedValue) || (index == minusOne)) {
        return 0;
    }
    if (g_screenManager->callback != 0) {
        saved = g_screenManager->handled;
        g_screenManager->handled = 0;
        result = g_screenManager->callback(event, source, control, extra);
        if (g_screenManager->handled == 1) {
            g_screenManager->handled = saved;
            return result;
        }
        g_screenManager->handled = saved;
    }
    element = g_screenManager->screens[g_screenManager->current].primary;
    if (value == element->id) {
        result = SmSmngr_DispatchPrimaryScreenEvent(event, source, control, extra);
    } else {
        result = DispatchElementEvent(value, event, source, control, extra);
    }
    return result;
}

/**
 * Marks the event being dispatched as consumed.
 * @behavior Sets ScreenManager.handled to 1, so the dispatcher that called the current handler runs no later
 *     handler for the event.
 */
void MarkMenuEventHandled(void) {
    ScreenManager *object = g_screenManager;
    object->handled = 1;
}

/**
 * Writes a value into the element's own event handler field.
 * @behavior Overwrites Element.handler of the element found by id.
 * @param elementId resource id of an element on the current screen.
 * @param userData value to store; DispatchElementEvent calls a nonzero value as a MenuElementHandler, so it MUST
 *     be 0 or a handler address.
 * @hazard The result of FindMenuElement is not checked for null.
 */
void Menu_SetElementUserData(s32 elementId, s32 userData) {
    FindMenuElement(elementId)->handler = (MenuElementHandler)userData;
}

/**
 * Sets the default or override event handler of a registered widget kind.
 * @behavior With mode 1 stores the handler as the kind's default and clears its override; with any other mode
 *     stores it as the override.
 * @param id widget kind; it MUST already be registered.
 * @param mode 1 for the default handler, any other value for the override.
 * @param handler handler to store.
 * @hazard For an unregistered kind the index stays -1 and the write lands before the handler table, on other
 *     screen manager fields (the screens pointer or callback2).
 */
void Menu_SetKindEventHandler(s32 id, s32 mode, MenuElementHandler handler)
{
    s32 index = -1;
    s32 i;
    struct MenuHandlerEntry *entry = &g_screenManager->handlers[0];

    for (i = 0; i < 64; i++, entry++) {
        if (entry->id == id) {
            index = i;
            break;
        }
    }
    entry = &g_screenManager->handlers[index];
    if (mode == 1) {
        entry->default_handler = handler;
        entry->override_handler = 0;
        return;
    }
    entry->override_handler = handler;
}

/**
 * Finds the event handler of a widget kind, preferring the override over the default.
 * @behavior Searches the 64 handler entries of the screen manager for the first one with the kind.
 * @param id widget kind.
 * @return the override handler if set, otherwise the default handler; 0 when the kind is not registered.
 */
MenuElementHandler FindKindHandler(s32 id)
{
    s32 i;
    s32 *key;
    struct MenuHandlerEntry *entry;

    key = &g_screenManager->handlers[0].id;
    entry = &g_screenManager->handlers[0];
    for (i = 0; i < 64; i++) {
        if (*key == id) {
            if (entry->override_handler != 0) {
                return entry->override_handler;
            }
            return entry->default_handler;
        }
        entry++;
        key += 5;
    }
    return 0;
}

/**
 * Reads the flags registered for a widget kind.
 * @behavior Searches the 64 handler entries for the first one with the kind.
 * @param kind widget kind.
 * @return the entry's flags; 0 when the kind is not registered.
 */
s32 Menu_GetElementHandlerFlags(s32 kind)
{
  s32 count;
  struct MenuHandlerEntry *ptr;
  count = 0;
  ptr = g_screenManager->handlers;
  loop:
  if ((ptr->id) != kind)
  {
    goto not_found;
  }

  return ptr->flags;
  not_found:
  count += 1;

  ptr += 1;
  if (count < 64)
  {
    if (ptr)
    {
      goto loop;
    }
    else
    {
      goto loop;
    }
  }
  return 0;
}

/**
 * Sets the flags of a registered widget kind.
 * @behavior Writes the flags into every one of the 64 handler entries with the kind; an unregistered kind changes
 *     nothing.
 * @param kind widget kind.
 * @param flags flag word to store.
 */
void Menu_SetKindHandlerFlags(s32 kind, s32 flags) {
    s32 i;
    struct MenuHandlerEntry *handler;
    i = 0;
    handler = g_screenManager->handlers;
    do {
        if (handler->id == kind) {
            handler->flags = flags;
        }
        i += 1;
        handler++;
    } while (i < 64);
}

/**
 * Switches back to the screen below the current one.
 * @behavior When more than one screen is stacked, calls SmXlate_SwitchScreen with the owner of the screen below.
 *     Otherwise does nothing.
 */
void Menu_ReturnToPreviousScreen(void) {
    if (g_screenManager->current > 0) {
        SmXlate_SwitchScreen(Menu_GetPreviousScreenOwner(0));
    }
}

/**
 * Runs the handler registered for an element's widget kind.
 * @behavior Looks the handler up with FindKindHandler and calls it. The handled flag is not touched here.
 * @param elementStorage element receiving the event.
 * @param event menu event code.
 * @param source first event payload word.
 * @param parameter second event payload word.
 * @param value third event payload word.
 * @return the handler's result; 0 when the kind has no handler.
 */
s32 Menu_InvokeKindEventHandler(void *elementStorage, s32 event, s32 source, s32 parameter, s32 value)
{
    Element *element = elementStorage;
    MenuElementHandler handler;

    handler = FindKindHandler(element->kind);
    if (handler != 0) {
        return handler(elementStorage, event, source, parameter, value);
    }
    return 0;
}

/**
 * Returns the owner of the screen being dispatched to, or of the current screen.
 * @behavior Returns g_dispatchingScreenOwner while it is not negative, otherwise the owner of the current stack
 *     entry.
 * @return the screen number; -1 when no screen is stacked and none is being dispatched to.
 */
s32 GetMenuScreenOwner(void) {
    s32 result;
    s32 screenIndex;
    result = g_dispatchingScreenOwner;
    if (result < 0) {
        screenIndex = g_screenManager->current;
        if (screenIndex < 0) {
            return -1;
        }
        result = g_screenManager->screens[screenIndex].owner;
    }
    return result;
}

/**
 * Returns the owner of a screen below the current one.
 * @behavior Reads the stack entry at current - 1 - screenOwner.
 * @param screenOwner depth below the current screen: 0 is the screen directly beneath it. MUST NOT be negative.
 * @return that entry's screen number; -1 when the index falls below the bottom of the stack.
 */
s32 Menu_GetPreviousScreenOwner(s32 screenOwner) {
    s32 idx;
    s32 countMinus1;
    countMinus1 = g_screenManager->current - 1;
    idx = countMinus1 - screenOwner;
    if (idx >= 0) {
        return g_screenManager->screens[idx].owner;
    }
    return -1;
}

/**
 * Returns the number of screens on the screen stack.
 * @behavior Reads ScreenManager.current.
 * @return current + 1; 0 when no screen is stacked.
 */
unsigned int Menu_GetScreenStackDepth(void) {
    return g_screenManager->current + 1;
}

/**
 * Returns the screen number whose events are currently dropped.
 * @behavior Reads ScreenManager.focus, which SmXlate_SwitchScreen sets to the owner that was current before the
 *     switch.
 * @return that screen number; -1 when no switch has set it.
 */
unsigned int Menu_GetBlockedScreenOwner(void) {
    return g_screenManager->focus;
}

/**
 * Returns the id of the element focused on the current screen.
 * @behavior Reads the focus of the current stack entry. A screen MUST be stacked.
 * @return the element id; -1 when nothing is focused.
 */
s32 Menu_GetFocusedElementId(void) {
    Element *ptr;
    ptr = g_screenManager->screens[g_screenManager->current].focus;
    if (ptr != 0) {
        return ptr->id;
    }
    return -1;
}

/**
 * Stores the origin at which the screen stack is drawn.
 * @behavior Writes ScreenManager.eventArgument0 and eventArgument1, used by Menu_DrawScreenStack.
 * @param x origin x.
 * @param y origin y.
 */
void Menu_SetScreenDrawOrigin(int x, int y) {
    g_screenManager->eventArgument0 = x;
    g_screenManager->eventArgument1 = y;
}

/**
 * Reads the origin at which the screen stack is drawn.
 * @behavior Copies ScreenManager.eventArgument0 and eventArgument1 to the outputs.
 * @param xOut receives the origin x.
 * @param yOut receives the origin y.
 */
void Menu_GetScreenDrawOrigin(s32 *xOut, s32 *yOut) {
    *xOut = g_screenManager->eventArgument0;
    *yOut = g_screenManager->eventArgument1;
}
