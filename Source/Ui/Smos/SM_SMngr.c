#include "Ui/Smos/SM_SMngr.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Ui/smsmngr_initializescreenmanager.h"
#include "Ui/smos_screen_events.h"
#include "Ui/Quag/N64_Eng.h"
#include "Math/shared_widgetide.h"
#include "Common/widget_texture_retention.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Resmgr/stream.h"
#include "Math/math_controller_events.h"
#include "Resmgr/resmgr_string_memory.h"
#include "menu.h"
#include "Frontend/node.h"

const float k_SmSmngrEncodedWords[2] = {
    4.4765625f, 0.0f,
};

/**
 * Moves focus from the focused widget along one directional link chain to the first widget that is not disabled.
 * @behavior Does nothing unless a widget is focused and has flag 0x10. Follows the chain of links in the
 *     direction, skipping widgets with flag 0x100, and focuses the first other one with Menu_SetFocusedElement.
 *     Focus stays put when the chain ends first.
 * @param direction event code 5, 6, 7 or 8, following links[0] (up), links[1] (down), links[2] (left) or links[3]
 *     (right); other values do nothing.
 */
void MoveMenuFocus(s32 direction) {
    Widget *widget;
    Widget **links;
    s32 id;

    widget = (Widget *)g_screenManager->screens[g_screenManager->current].focus;
    id = -1;
    links = widget->links;
    if (widget == 0 || !(widget->flags & 0x10)) {
        return;
    }
    switch (direction) {
    case 5:
        while (links[0] != 0) {
            widget = links[0];
            if (!(widget->flags & 0x100)) {
                goto found;
            }
            links = widget->links;
        }
        break;
    case 6:
        while (links[1] != 0) {
            widget = links[1];
            links = widget->links;
            if (!(widget->flags & 0x100)) {
                goto found;
            }
        }
        break;
    case 7:
        while (links[2] != 0) {
            widget = links[2];
            links = widget->links;
            if (!(widget->flags & 0x100)) {
                goto found;
            }
        }
        break;
    found:
        id = widget->id;
        break;
    case 8:
        while (links[3] != 0) {
            widget = links[3];
            links = widget->links;
            if (!(widget->flags & 0x100)) {
                goto found;
            }
        }
        break;
    }
    if (id >= 0) {
        Menu_SetFocusedElement(id);
    }
}

/**
 * Classifies an event code by numeric range.
 * @behavior Pure function.
 * @param event event code.
 * @return 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0 (input and element events).
 */
static inline s32 eventCategory(u32 event) {
    if (event < 3584) return 0;
    if (event - 4096 < 4096) return 1;
    if (event - 3584 < 512) return 2;
    if (event - 16384 < 16384) return 3;
    return 0;
}

/**
 * Performs the default action of an element event that no handler consumed.
 * @behavior Only category 0 events act. 5 to 8 move focus when argument is 1. 1 on an element with flag 0x10 and a
 *     linked screen marks the event handled and switches to it. 2 returns to the previous screen. 15 sets and 16
 *     clears widget flag 0x40.
 * @param element element receiving the event.
 * @param event event code.
 * @param argument second event payload word; for direction events 1 requests a focus move.
 * @return always 0.
 */
static inline s32 defaultElementEvent(Element *element, s32 event, s32 argument) {
    s32 result;
    s32 fallbackCategory;
    result = 0;
    fallbackCategory = eventCategory(event);
    switch (fallbackCategory) {
    case 0:
        switch (event) {
        case 5: case 6: case 7: case 8:
            if (argument == 1) MoveMenuFocus(event);
            break;
        case 1:
            if ((element->flags & 0x10) && element->linked_id) {
                MarkMenuEventHandled();
                SmXlate_SwitchScreen(element->linked_id);
            }
            break;
        case 2:
            if (g_screenManager->current > 0) Menu_ReturnToPreviousScreen();
            break;
        case 15:
            result = 0;
            Widget_SetWidgetFlag40(element, 1);
            break;
        case 16:
            result = 0;
            Widget_SetWidgetFlag40(element, 0);
            break;
        default:
            result = 0;
            break;
        }
        break;
    case 1: result = 0; break;
    case 2: result = 0; break;
    case 3: result = 0; break;
    }    return result;
}

/**
 * Delivers an event to one element of the current screen through the screen, element and kind handlers.
 * @behavior Counts every event except 3593 in g_menuEventCount. For an element whose kind has no handler only the
 *     default action runs. Otherwise, stopping as soon as one marks the event handled: the screen handler with the
 *     element, the screen handler with the screen element (not for events 3584..4095), the element's own handler,
 *     the kind handler, then the default action. With id -1 only the screen handler and the default action run, on
 *     the screen element. The handled flag is restored.
 * @param id element resource id, or -1 to target the screen element.
 * @param event event code.
 * @param value first event payload word.
 * @param argument second event payload word.
 * @param context third event payload word.
 * @return the result of the handler that marked the event handled; 0 otherwise, or when the element is not found.
 * @note The screen handler is called twice for most events that it does not consume.
 */
s32 DispatchElementEvent(s32 id, s32 event, s32 value, s32 argument, s32 context)
{
    Element *element, *owner, *current;
    MenuElementHandler kindHandler, handler;
    s32 result, category, previous;
    s32 direct;
    s32 *handled;

    result = 0;
    element = 0;
    kindHandler = 0;
    direct = 0;
    if (event != 3593) g_menuEventCount++;
    handled = &g_screenManager->handled;
    category = eventCategory(event);
    owner = Node_GetScreenData(GetMenuScreenOwner());
    if (id == -1) {
        direct = 1;
        element = owner;
    }
    if (!direct) {
        element = FindMenuElement(id);
        if (!element) return 0;
        kindHandler = FindKindHandler(element->kind);
        if (!kindHandler) {
            switch (eventCategory(event)) {
            case 0:
                switch (event) {
                case 5: case 6: case 7: case 8:
                    if (argument == 1) MoveMenuFocus(event);
                    break;
                case 1:
                    if ((element->flags & 0x10) && element->linked_id) {
                        MarkMenuEventHandled();
                        SmXlate_SwitchScreen(element->linked_id);
                    }
                    break;
                case 2:
                    if (g_screenManager->current > 0) Menu_ReturnToPreviousScreen();
                    break;
                case 15:
                    Widget_SetWidgetFlag40(element, 1);
                    break;
                case 16:
                    Widget_SetWidgetFlag40(element, 0);
                    break;
                default:
                    return 0;
                }
                break;
            case 1:
                return 0;
            case 2:
                return 0;
            case 3:
                return 0;
            }
            return 0;
        }
    }

    previous = *handled;
    *handled = 0;
    if (owner->handler) result = owner->handler(element, event, value, argument, context);
    if (*handled == 1) { *handled = previous; return result; }
    if (!direct) {
        if (category != 2) {
            if (owner->handler) result = owner->handler(owner, event, value, argument, context);
            if (*handled == 1) { *handled = previous; return result; }
        }
        current = FindMenuElement(id);
        handler = 0;
        if (current) handler = current->handler;
        if (handler) result = handler(element, event, value, argument, context);
        if (*handled == 1) { *handled = previous; return result; }
        if (kindHandler) result = kindHandler(element, event, value, argument, context);
        if (*handled == 1) { *handled = previous; return result; }
    }
    result = defaultElementEvent(element, event, argument);

    *handled = previous;
    return result;
}

/**
 * Classifies an event code by numeric range.
 * @behavior Pure function.
 * @param code event code.
 * @return 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0.
 */
static inline s32 Menu_GetDispatchCategory(u32 code) {
    if (code < 3584) return 0;
    if (code - 4096 < 4096) return 1;
    if (code - 3584 < 512) return 2;
    if (code - 16384 < 16384) return 3;
    return 0;
}
/**
 * Performs the default action of a screen event that no handler consumed.
 * @behavior Only category 0 events act. 5 to 8 move focus when argument is 1. 1 on an element with flag 0x10 and a
 *     linked screen marks the event handled and switches to it. 2 returns to the previous screen. 15 sets and 16
 *     clears widget flag 0x40.
 * @param element primary element of the screen.
 * @param event event code.
 * @param argument second event payload word; for direction events 1 requests a focus move.
 * @return always 0.
 */
static inline s32 Menu_DispatchDefaultEvent(Element *element, s32 event, s32 argument) {
    s32 result = 0;
    switch (Menu_GetDispatchCategory(event)) {
    case 0:
        switch (event) {
        case 5: case 6: case 7: case 8:
            if (argument == 1) MoveMenuFocus(event);
            break;

        case 1:
            if ((element->flags & 0x10) && element->linked_id != 0) {
                MarkMenuEventHandled();
                SmXlate_SwitchScreen(element->linked_id);
            }
            break;
        case 2:
            if (g_screenManager->current > 0) Menu_ReturnToPreviousScreen();
            break;
        case 15: result = 0; Widget_SetWidgetFlag40(element, 1); break;
        case 16: result = 0; Widget_SetWidgetFlag40(element, 0); break;
        default: result = 0; break;
        }
        break;
    case 1:
        result = 0;
        break;
    case 2:
        result = 0;
        break;
    case 3:
        result = 0;
        break;
    }
    return result;
}
/**
 * Sends an event to the left and then the right child tree of a screen element.
 * @behavior Clears the handled flag, walks the left tree and, if the flag is still clear, the right tree with
 *     Smos_DispatchDescendantScreenEvent, then restores the flag. Does nothing for a null element.
 * @param element element whose child trees receive the event, or 0.
 * @param event event code.
 * @param value first event payload word.
 * @param argument second event payload word.
 * @param context third event payload word.
 */
static inline void Menu_DispatchChildEvents(Element *element, s32 event, s32 value, s32 argument, s32 context) {
    ScreenManager *tree;
    s32 treeSaved;
    s32 *treeHandled;
    if (element != 0) {
        tree = g_screenManager;
        treeHandled = &tree->handled;
        treeSaved = tree->handled;
        tree->handled = 0;
        if (element->left != 0) Smos_DispatchDescendantScreenEvent(element->left, event, value, argument, context, 1);
        if (tree->handled == 0 && element->right != 0) Smos_DispatchDescendantScreenEvent(element->right, event, value, argument, context, 1);
        *treeHandled = treeSaved;
    }
}
/**
 * Sends an event to the current screen: menu callback, screen handler, optional child trees, then the default
 * action.
 * @behavior Stops after the callback or screen handler when it marks the event handled. The handled flag is
 *     restored around each stage. A screen MUST be stacked.
 * @param recurse nonzero also sends the event to the child trees.
 * @param event event code.
 * @param value first event payload word.
 * @param argument second event payload word.
 * @param context third event payload word.
 * @return the result of the callback or screen handler that marked the event handled; 0 otherwise.
 * @note The child dispatch restores the handled flag before returning, so the test that follows it never succeeds
 *     and the default action runs even when a child consumed the event.
 */
s32 DispatchCurrentScreenEvent(s32 recurse, s32 event, s32 value, s32 argument, s32 context)
{
    ScreenManager *table = g_screenManager;
    s32 *handledFlag = &table->handled;
    Element *element = table->screens[table->current].primary;
    MenuElementHandler handler;
    s32 result = 0;
    s32 saved, handled;
    if (table->callback != 0) {
        saved = table->handled;
        table->handled = 0;
        result = table->callback(event, value, argument, context);
        handled = table->handled;
        table->handled = saved;
        if (handled == 1) return result;
    }
    handler = g_screenManager->screens[g_screenManager->current].primary->handler;
    if (handler != 0) {
        saved = *handledFlag;
        *handledFlag = 0;
        result = handler(element, event, value, argument, context);
        if (*handledFlag == 1) {
            *handledFlag = saved;
            return result;
        }
        *handledFlag = saved;
    }
    if (recurse != 0) {
        saved = *handledFlag;
        *handledFlag = 0;
        Menu_DispatchChildEvents(element, event, value, argument, context);
        if (*handledFlag == 1) {
            *handledFlag = saved;
            return result;
        }
        *handledFlag = saved;
    }
    result = Menu_DispatchDefaultEvent(element, event, argument);
    return result;
}

/**
 * Sends an event to every screen from lowIndex up to the current one.
 * @behavior The menu callback runs first. Then for each screen: its handler, its child trees when recurse is set
 *     (with g_dispatchingScreenOwner naming that screen, reset to -1 after), and the default action. A callback or
 *     screen handler that marks the event handled ends the whole dispatch. For events 3585 and 3586 each screen
 *     receives the address of its own stream buffer as value. The stack bounds are read once, before the loop.
 * @param recurse nonzero also sends the event to the child trees.
 * @param event event code.
 * @param value first event payload word; replaced per screen for events 3585 and 3586.
 * @param argument second event payload word.
 * @param context third event payload word.
 * @return the result of the handler that marked the event handled; otherwise 0, or the callback's result when the
 *     range is empty.
 * @note A handled mark made inside the child trees is restored before it is tested and does not end the dispatch.
 */
s32 DispatchScreenRangeEvent(s32 recurse, s32 event, s32 value, void *argument, s32 context) {
    ScreenManager *table = g_screenManager;
    s32 *handledFlag = &table->handled;
    Element *element;
    MenuElementHandler handler;
    s32 result = 0;
    s32 saved;
    s32 first, last;
    if (table->callback != 0) {
        saved = table->handled;
        table->handled = 0;
        result = table->callback(event, value, (s32)argument, context);
        if (table->handled == 1) {
            table->handled = saved;
            return result;
        }
        table->handled = saved;
    }
    first = g_screenManager->lowIndex;
    last = g_screenManager->current;
    for (; first <= last; first++) {
        switch (event) {
        case 3585:
        case 3586:
            value = (intptr_t)&g_screenManager->screens[first].data;
            break;
        }
        element = g_screenManager->screens[first].primary;
        handler = element->handler;
        if (handler != 0) {
            saved = *handledFlag;
            *handledFlag = 0;
            result = handler(element, event, value, (s32)argument, context);
            if (*handledFlag == 1) {
                *handledFlag = saved;
                return result;
            }
            *handledFlag = saved;
        }
        if (recurse != 0) {
            g_dispatchingScreenOwner = g_screenManager->screens[first].owner;
            saved = *handledFlag;
            *handledFlag = 0;
            Menu_DispatchChildEvents(element, event, value, (s32)argument, context);
            g_dispatchingScreenOwner = -1;
            if (*handledFlag == 1) {
                *handledFlag = saved;
                return result;
            }
            *handledFlag = saved;
        }
        result = Menu_DispatchDefaultEvent(element, event, (s32)argument);
    }
    return result;
}

/**
 * Classifies an event code by numeric range.
 * @behavior Pure function.
 * @param event event code, compared as unsigned.
 * @return 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0.
 */
static inline s32 menuCategory(s32 event) {
    s32 category;
    if ((u32)event < 3584) category=0;
    else if ((u32)(event-4096)<4096) category=1;
    else if ((u32)(event-3584)<512) category=2;
    else if ((u32)(event-16384)<16384) category=3;
    else category=0;
    return category;
}
/**
 * Routes an event addressed to the current screen according to its category.
 * @behavior Category 0 goes to the focused element (or the screen element) through DispatchElementEvent. Category
 *     2 goes to every screen from lowIndex to current with their child trees; event 3592 first replaces value with
 *     the ticks elapsed since the last one, amount with the current tick, and stores that tick in
 *     ScreenManager.frames. Categories 1 and 3 go only to the current screen's handler, with no default action.
 *     The handled flag is restored.
 * @param event event code.
 * @param value first event payload word.
 * @param amount second event payload word.
 * @param context third event payload word.
 * @return the element dispatch result for category 0; 0 for category 2; for categories 1 and 3 the screen
 *     handler's result when it marked the event handled, otherwise 0.
 */
s32 SmSmngr_DispatchPrimaryScreenEvent(s32 event,s32 value,s32 amount,s32 context) {
    s32 *handled;
    Element *element;
    Element *focus;
    s32 result;
    s32 category;
    s32 saved;
    s32 focusId;
    s32 ticks;
    MenuElementHandler handler;
    handled=&g_screenManager->handled;
    element=g_screenManager->screens[g_screenManager->current].primary;
    result=0;
    GetMenuScreenOwner();
    category=menuCategory(event);
    switch(category) {
    case 0:
        focus=g_screenManager->screens[g_screenManager->current].focus;
        focusId=focus ? focus->id : -1;
        result=DispatchElementEvent(focusId,event,value,amount,context);
        break;
    case 2:
        if(event==3592) {
            ticks=(s32)(N64Eng_GetTimeSeconds()*g_primaryScreenEventTickScale);
            value=ticks-g_screenManager->frames;
            amount=ticks;
            g_screenManager->frames=amount;
        }
        saved=*handled;
        *handled=0;
        /* This dispatch passes a scalar event word as its fourth ABI argument. */
        ((void (*)(s32,s32,s32,s32,s32))DispatchScreenRangeEvent)(1,event,value,amount,context);
        *handled=saved;
        break;
    case 1:
    case 3:
        saved=*handled;
        *handled=0;
        handler=g_screenManager->screens[g_screenManager->current].primary->handler;
        if(handler != 0)
            result=handler(element,event,value,amount,context);
        if(*handled==0) {
            value=0;
            category=menuCategory(event);
            switch(category) {
            case 0:
                switch(event) {
                case 5: case 6: case 7: case 8:
                    if(amount==1) MoveMenuFocus(event);
                    result=value;
                    break;
                case 1:
                    result=value;
                    if(element->flags & 0x10) {
                        if(element->linked_id) {
                            MarkMenuEventHandled();
                            SmXlate_SwitchScreen(element->linked_id);
                        }
                    }
                    break;
                case 2:
                    result=value;
                    if(g_screenManager->current>0) Menu_ReturnToPreviousScreen();
                    break;
                case 15:
                    value=0;
                    Widget_SetWidgetFlag40(element,1);
                    result=value;
                    break;
                case 16:
                    value=0;
                    Widget_SetWidgetFlag40(element,value);
                    result=value;
                    break;
                case 3: case 4: case 9: case 10: case 11: case 12: case 13: case 14:
                    value=0;
                    break;
                default:
                    value=0;
                    result=value;
                    break;
                }
                break;
            case 1: value=0; break;
            case 2: value=0; break;
            case 3: value=0; break;
            default: break;
            }
            result=value;
        }
        *handled=saved;
        break;
    }
    return result;
}

void Stream_DrainResourceWork(void);


/**
 * Attaches the current screen's handler and sends its load, ready and restore events.
 * @behavior Asks callback2 (when set) for the screen's handler and stores it in the primary element. Sends events
 *     3590 and 3591, rewinds the slot's stream buffer, sends event 3586 with the buffer as value, then frees the
 *     buffer. All events include the child trees.
 */
void SmSmngr_InitializeCurrentScreen(void) {
    s32 (*callback2Value)(s32);
    s32 current;
    s32 value, param;
    current = g_screenManager->current;
    callback2Value = g_screenManager->callback2;
    param = g_screenManager->screens[current].owner;
    if (callback2Value != NULL) {
        value = callback2Value(param);
        g_screenManager->screens[current].primary->handler = (MenuElementHandler)value;
    }
    DispatchCurrentScreenEvent(1, 3590, 0, 0, 0);
    DispatchCurrentScreenEvent(1, 3591, 0, 0, 0);
    g_screenManager->screens[current].data.readPosition = 0;
    DispatchCurrentScreenEvent(1, 3586, &g_screenManager->screens[current].data, 0, 0);
    StreamBufferFree(&g_screenManager->screens[current].data);
}

/**
 * Tells the current screen it is being left, when a deactivate is pending.
 * @behavior When a screen is stacked and screenChangePending is set: sends event 16 to the focused element, waits
 *     for resource loads, sends event 3587 to the menu callback and, unless it marks it handled, to the current
 *     screen and its child trees, then clears screenChangePending.
 * @param screenOwner screen number passed as the value of event 3587.
 * @return always 1.
 */
int SmSmngr_DeactivateCurrentScreen(int screenOwner) {
 int index,event,result; MenuWidget *item; int (*callback)(int,int,int,int);
 index=g_screenManager->current;
 if(index>=0 && g_screenManager->screenChangePending) {
 item=(MenuWidget *)g_screenManager->screens[index].focus;
 if(item) Menu_RouteElementEvent(item->resource,16,0,0,0);
 event=screenOwner;
 Stream_DrainResourceWork();
 if(g_screenManager->current != -1) {
 callback=g_screenManager->callback;
 if(callback) {
 screenOwner=g_screenManager->handled;
 g_screenManager->handled=0;
 callback(3587,event,0,0);
 result=g_screenManager->handled;
 if(result==1) { g_screenManager->handled=screenOwner; goto done; }
 g_screenManager->handled=screenOwner;
 }
 DispatchCurrentScreenEvent(1,3587,event,0,0);
 }
 done:
 g_screenManager->screenChangePending=0;
 }
 return 1;
}

/**
 * Creates an empty screen manager and registers the built in widget kinds.
 * @behavior Resets the resource state and clip bounds, allocates the controller event state, then allocates and
 *     clears the manager (1348 bytes), its element cache (900 bytes) and a screen stack of screenCount entries.
 *     Sets the control repeat limit to 4000, current and focus to -1, paging to 1, records the current tick and
 *     registers widget kinds 9 and 11.
 * @param screenCount number of screen stack entries.
 * @param value address of the function that returns the handler of a screen number, stored as callback2.
 * @hazard No allocation is checked for failure.
 */
void SmSmngr_InitializeScreenManager(s32 screenCount, s32 value) {
    s32 i;
    f64 frames;

    g_dispatchingScreenOwner = -1;
    N64Eng_GetScreenSize(&g_screenDrawWidth, &g_screenDrawHeight);
    Node_InitializeResourceState();
    Node_SetDisplayClipBounds(g_screenDrawWidth, g_screenDrawHeight);
    Controller_AllocateControllerContext();
    g_menuEventCount = 0;
    g_screenManager = Cache_AllocateMemory(1348);
    XPlus_FillBytes(g_screenManager, 0, 1348);
    g_screenManager->callback2 = (s32 (*)(s32))value;
    g_screenManager->limit = 4000;
    {
        struct MenuHandlerEntry *slot = g_screenManager->handlers;
        s32 *ids = &g_screenManager->handlers[0].id;
        for (i = 0; i < 64; slot++, i++, ids += 5) {
            slot->override_handler = 0;
            *ids = -1;
            slot->default_handler = 0;
            slot->draw_handler = 0;
        }
    }
    g_screenManager->cache = Cache_AllocateMemory(900);
    XPlus_FillBytes(g_screenManager->cache, 0, 900);
    g_screenManager->cacheCount = 0;
    frames = N64Eng_GetTimeSeconds() * g_screenManagerFrameScale;
    g_screenManager->screenCount = screenCount;
    g_screenManager->frames = frames;
    g_screenManager->screens = Cache_AllocateMemory(screenCount * 28);
    XPlus_FillBytes(g_screenManager->screens, 0, screenCount * 28);
    g_menuScreenOwnerOverride = 0;
    g_screenManager->current = -1;
    g_screenManager->focus = -1;
    g_screenManager->eventArgument0 = 0;
    g_screenManager->eventArgument1 = 0;
    g_screenManager->paging = 1;
    SmSmngr_RegisterElementHandlers(9, Menu_KindNineDrawHandlerAddress, Menu_KindNineEventHandlerAddress, 1);
    SmSmngr_RegisterElementHandlers(11, Menu_KindElevenDrawHandlerAddress, Menu_KindElevenEventHandlerAddress, 1);
}

/**
 * Finds an element of the current screen by resource id, through a cache of earlier lookups.
 * @behavior Returns a cached object when its screen tree and id match and it still carries the id. Otherwise
 *     searches the tree, updates the lookup counters g_menuElementLoadCount and g_menuElementLoadPeak, and appends
 *     the result (even a null one) while the cache holds fewer than 75 entries.
 * @param id element resource id; only the low 16 bits are used for the tree search.
 * @return the element; 0 when the screen has none with the id.
 */
Element *FindMenuElement(s32 id) {
    Element *object;
    s32 context;
    s32 i;

    context = (s32)Node_GetScreenData(GetMenuScreenOwner());
    for (i = 0; i < g_screenManager->cacheCount; i++) {
        if (g_screenManager->cache[i].context == context && g_screenManager->cache[i].id == id
            && g_screenManager->cache[i].object != 0 && g_screenManager->cache[i].object->id == id) {
            return g_screenManager->cache[i].object;
        }
    }
    object = (Element *)Node_FindWidgetByResourceId((struct Tree *)context, id & 0xFFFF);
    g_menuElementLoadCount++;
    if (g_menuElementLoadPeak < g_menuElementLoadCount) {
        g_menuElementLoadPeak = g_menuElementLoadCount;
    }
    if (g_screenManager->cacheCount < 75) {
        g_screenManager->cache[g_screenManager->cacheCount].id = id;
        g_screenManager->cache[g_screenManager->cacheCount].object = object;
        g_screenManager->cache[g_screenManager->cacheCount].context = context;
        g_screenManager->cacheCount++;
    }
    return object;
}

/**
 * Registers or removes the event and draw handlers of a widget kind.
 * @behavior Uses the entry that already holds the kind, else the first free one. With an event handler it stores
 *     the kind, both handlers and the flags and clears the override. With none it frees the entry and leaves its
 *     flags.
 * @param id widget kind.
 * @param eventHandler default event handler, or 0 to remove the kind.
 * @param draw_handler draw handler.
 * @param flags handler flags, read back by Menu_GetElementHandlerFlags.
 * @hazard When all 64 entries hold other kinds the index stays -1 and the write lands before the handler table.
 */
void SmSmngr_RegisterElementHandlers(s32 id, MenuElementHandler eventHandler, MenuDrawHandler draw_handler, s32 flags) {
    s32 slot = -1;
    s32 i;

    for (i = 0; i < 64; i++) {
        if (g_screenManager->handlers[i].id == id) {
            slot = i;
            break;
        }
        if (g_screenManager->handlers[i].id == -1 && slot == -1) {
            slot = i;
        }
    }
    if (eventHandler != 0) {
        g_screenManager->handlers[slot].id = id;
        g_screenManager->handlers[slot].default_handler = eventHandler;
        g_screenManager->handlers[slot].draw_handler = draw_handler;
        g_screenManager->handlers[slot].override_handler = 0;
        g_screenManager->handlers[slot].flags = flags;
    } else {
        g_screenManager->handlers[slot].id = -1;
        g_screenManager->handlers[slot].default_handler = 0;
        g_screenManager->handlers[slot].draw_handler = 0;
        g_screenManager->handlers[slot].override_handler = 0;
    }
}

s32 s_menuLastDrawTick = 0;
MenuDrawClockTail s_menuDrawClockTail = {
#if defined(VERSION_DE)
    { 3.1415927f, 0.0f, -3.1415927f },
#elif defined(VERSION_EU)
    0,
    { -1.0f, -0.70710677f },
#elif defined(VERSION_EU_X)
    { 'r', 'e', 0, 0, 'E', 'n', 'e', 'r', 'g', 'y', ' ', 'r' },
#elif defined(VERSION_US)
    "quR",
    { 14223616, 1048587 },
#else
    { 0, 0, 0, 0, 'S', 'm', 'a', 'c', 'k', ' ', '%', 's' },
#endif
};

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
double g_screenManagerFrameScale = 1000.0;
#endif
