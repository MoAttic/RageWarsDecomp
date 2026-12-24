#include "menu2_symbols.h"
#include "Common/numberpadscreen.h"
#include "Menu/teammenu.h"
#include "extra_options_menu.h"

#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_DE)
/**
 * Widget resource ids of the German extra options screen.
 * @behavior German handlers MUST look widgets up by these ids.
 */
enum { menuId3ac = 934, menuId3b6 = 944 };
/**
 * Calls MarkMenuEventHandled, then Menu_ShowExtraOptionsPanel when a field of the object g_extraOptionsScreen points to is clear, or SmpSlider_SetTransitionMode on its first word with 2 and Menu_ApplyExtraOptionFlags otherwise. Returns zero.
 * @return Always 0.
 * @behavior Confirming the extra options either opens the options panel or starts the leave transition and applies the chosen flags, once the screen is ready.
 */
s32 Menu_ConfirmGermanExtraOptions(void) {
    struct NumberPadScreen *state;

    MarkMenuEventHandled();
    if (SmpSlider_GetTransitionMode(g_extraOptionsScreen->title) != 3) {
        return 0;
    }
    state = g_extraOptionsScreen;
    if (state->open == 0) {
        Menu_ShowExtraOptionsPanel();
    } else {
        SmpSlider_SetTransitionMode(state->title, 2);
        Menu_ApplyExtraOptionFlags();
    }
    return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Dispatches an event through this file's handler table. The first row with the event code and the actor's kind, or
 * the wildcard kind 0x7530, receives all five arguments.
 * @note The rows are 12 bytes long. They hold the event at g_extraOptionsEventCodes, the kind at
 * g_extraOptionsActorKinds and the handler at g_extraOptionsEventCallbacks.
 * @param object Widget that received the event.
 * @param event Event code.
 * @param eventData First event argument.
 * @param eventValue Second event argument.
 * @param eventContext Third event argument.
 * @return The handler's result, or 0 when no row matches.
 * @behavior An event reaches the first handler whose event code and actor kind match, or whose kind is the wildcard.
 */
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    /* The ROM walks the handler column by pointer and reads the event and kind columns by byte offset from their own symbols. */
    WidgetEventHandler *handler;
    s32 wildcardKind;
    s32 offset;

    if (g_extraOptionsEventCallbacks != 0) {
        wildcardKind = ANY_ACTOR_KIND;
        handler = &g_extraOptionsEventCallbacks;
        offset = 0;
        do {
            if (*(s32 *)((u8 *)g_extraOptionsEventCodes + offset) == event) {
                s32 actorKind = ((struct MenuWidget *)object)->resource;
                s32 tableKind = *(s32 *)((u8 *)g_extraOptionsActorKinds + offset);

                if (tableKind == actorKind || tableKind == wildcardKind) {
                    return (*handler)(object, event, eventData, eventValue, eventContext);
                }
            }
            handler = (WidgetEventHandler *)((u8 *)handler + sizeof(ResidentEventHandlerEntry));
            offset += sizeof(ResidentEventHandlerEntry);
        } while (*handler != 0);
    }
    return 0;
}
#endif

#if defined(VERSION_DE)
/**
 * Zero initialised storage of the extra options screen pointer.
 * @behavior The pointer MUST start null.
 */
struct {
    /** The extra options screen. @behavior MUST start null. */
    void * g_extraOptionsScreen;
} k_MenuOpenoptionskeypadZeroWords __attribute__((aligned(4))) = {
    0
};
typedef char k_MenuOpenoptionskeypadZeroWordsSizeCheck[(sizeof(k_MenuOpenoptionskeypadZeroWords) == 4) ? 1 : -1];
#endif
#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_DE)
/**
 * Event handler table of the extra options screen with the word retained after it.
 * @behavior Events are matched against the rows until the null handler.
 */
struct {
    /** Event rows of the screen. @behavior A null handler MUST end the list. */
    ResidentEventHandlerEntry handlers[6];
    /** Word retained after the table. @behavior MUST stay in place. */
    u32 retainedRecordWords[1];
} g_menuOpenOptionsKeypadRecord __attribute__((aligned(4))) = {
    { { 3592, 28, (ResidentEventHandler)(void *)&Menu_UpdateExtraOptionsMenu_Address }, { 3590, 28, (ResidentEventHandler)(void *)&Menu_OpenRuleToggleScreen_Address }, { 3587, 28, (ResidentEventHandler)(void *)&Menu_DestroyExtraOptionsMenu_Address }, { 2, 28, (ResidentEventHandler)(void *)(Menu_UpdateExtraOptionsMenu_Address + 348) }, { 1, 28, (ResidentEventHandler)(void *)(Menu_UpdateExtraOptionsMenu_Address + 164) }, { 0, 0, (ResidentEventHandler)0 } },
    { 0x00421BAC }
};
#endif
#endif
