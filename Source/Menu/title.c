#include "Menu/menu_advancefademeter.h"
#include "Ui/XFiles/x_plus.h"
#include "Data/g_titlebuttonscreen.h"
#include "Menu/externs.h"
#if ((defined(VERSION_EU)))
#endif
#if ((defined(VERSION_EU)))
#endif
#if ((defined(VERSION_EU)))
#endif
#if ((defined(VERSION_EU)))
#endif
#include "Menu/Title/menu_dispatchtitlebuttoncolumnevent_symbols.h"
#include "Menu/menu_address_symbols.h"
#include "Menu/title.h"

#if defined(VERSION_DE)
enum { TITLE_BUTTON_CHOICE_RESET_PLAYED_LEVELS = 970, TITLE_BUTTON_CHOICE_CLEAR_PENDING_SCREEN = 971 };
#elif defined(VERSION_EU_X)
enum { TITLE_BUTTON_CHOICE_RESET_PLAYED_LEVELS = 980, TITLE_BUTTON_CHOICE_CLEAR_PENDING_SCREEN = 981 };
#else
enum { TITLE_BUTTON_CHOICE_RESET_PLAYED_LEVELS = 976, TITLE_BUTTON_CHOICE_CLEAR_PENDING_SCREEN = 977 };
#endif

/**
 * Per-frame handler of the title button screen: scrolls its text and leaves after the fade.
 * @return Always 0.
 * @behavior In transition mode 3, every third call moves the text widget up one unit and, when it has fully left
 * the top, sets its y to the height of the fade widget's frame. In mode 4, marks the event handled and switches to
 * the chosen screen, or returns to the previous screen when none (-1) was chosen.
 */
s32 Menu_UpdateTitleButtonScreen(void) {
    s32 nextScreen;
    s32 transitionModeResult;
    s32 transitionCountdown;
    MenuWidget *listSelection;
    MenuWidget *listCursor;
    transitionModeResult = SmpSlider_GetTransitionMode(g_titleButtonScreen->slider);
    switch (transitionModeResult) {
    case 3:
        transitionCountdown = g_titleButtonScreen->transitionTimer - 1;
        g_titleButtonScreen->transitionTimer = transitionCountdown;
        if (transitionCountdown <= 0) {
            listCursor = g_titleButtonScreen->transitionCell;
            listCursor->y = (u16) (listCursor->y - 1);
            listSelection = g_titleButtonScreen->transitionCell;
            if (((s16) listSelection->y + listSelection->height) < 0) {
                listSelection->y = (u16) g_titleButtonScreen->slider->transitionCell->height;
            }
            g_titleButtonScreen->transitionTimer = transitionModeResult;
        }
        return 0;
    case 4:
        MarkMenuEventHandled();
        nextScreen = g_titleButtonScreen->nextScreen;
        if (nextScreen == -1) {
            Menu_ReturnToPreviousScreen();
            return 0;
        }
        SmXlate_SwitchScreen(nextScreen);
        return 0;
    default:
        return 0;
    }
}

/**
 * Back-button handler of the title button screen.
 * @return Always 0.
 * @behavior Marks the event handled, sets the next screen to -1 (previous screen) and starts the fade out
 * (transition mode 2).
 */
s32 Menu_CancelTitleButtonScreen(void) {
    ChoiceMenuState *state;

    MarkMenuEventHandled();
    state = g_titleButtonScreen;
    state->nextScreen = -1;
    SmpSlider_SetTransitionMode(state->slider, 2);
    return 0;
}

/**
 * Confirm-button handler of the title button screen.
 * @return Always 0.
 * @behavior Marks the event handled. Element 976 (DE 970, EU-X 980) targets screen 7 and zeroes the first 5 bytes
 * of g_profileModePlayedLevels[0]; element 977 (DE 971, EU-X 981) sets -1. Any other element leaves the target
 * unchanged. In every case starts the fade out (transition mode 2).
 */
s32 Menu_HandleTitleButtonChoice(void) {
    s32 choice;

    MarkMenuEventHandled();
    choice = Menu_GetFocusedElementId();
    switch (choice) {
    case TITLE_BUTTON_CHOICE_CLEAR_PENDING_SCREEN:
        g_titleButtonScreen->nextScreen = -1;
        break;
    case TITLE_BUTTON_CHOICE_RESET_PLAYED_LEVELS:
        g_titleButtonScreen->nextScreen = 7;
        XPlus_FillMemory(g_profileModePlayedLevels[0], 0, 5);
        break;
    }
    SmpSlider_SetTransitionMode(g_titleButtonScreen->slider, 2);
    return 0;
}

#if defined(VERSION_EU)

/**
 * Routes a widget event to the title button handler table on EU.
 * @param actor Widget that received the event; its character field is the actor kind.
 * @param event Event code.
 * @param eventData0 First handler argument, passed through.
 * @param eventData1 Second handler argument, passed through.
 * @param eventData2 Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when no row matches.
 * @behavior Walks the table up to the null handler and calls the first row whose event equals event and whose actor
 * kind matches or is the wildcard 30000.
 */
s32 Menu_DispatchTitleButtonTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 index;
    index = 0;
    if (g_titleButtonEventTable[index].handler != 0) {
        do {
            if (g_titleButtonEventTable[index].event == event) {
                if (g_titleButtonEventTable[index].actorKind == actor->character || g_titleButtonEventTable[index].actorKind == 30000) {
                    return g_titleButtonEventTable[index].handler(actor, event, eventData0, eventData1, eventData2);
                }
            }
            index++;
        } while (g_titleButtonEventTable[index].handler != 0);
    }
    return 0;
}
#endif

#if defined(VERSION_EU_X)
/**
 * Routes a widget event to the title button handler table on EU-X.
 * @param widget Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventData0 First handler argument, passed through.
 * @param eventData1 Second handler argument, passed through.
 * @param eventData2 Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchTitleButtonOffsetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_titleButtonEventHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_titleButtonEventHandlers;
        offset = 0;
        do {
            if (((struct FieldRow *) (((char *) (&g_titleButtonEventTable)) + offset))->value == eventId) {
                actor_kind = ((struct MenuWidget *)widget)->resource;
                table_kind = ((struct FieldRow *) (((char *) (&g_titleButtonEventActorKinds)) + offset))->value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}
#endif

#if defined(VERSION_DE)

/**
 * Routes a widget event to the title button handler table on DE.
 * @param widget Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventData0 First handler argument, passed through.
 * @param eventData1 Second handler argument, passed through.
 * @param eventData2 Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchTitleButtonColumnEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    TitleButtonColumnEventHandler *entry;
    MenuWidget *actor;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    s32 actorKind;
    s32 tableKind;

    if (g_titleButtonColumnEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_titleButtonColumnEventHandlers;
        index = 0;
        do {
            if (g_titleButtonColumnEventIds[index].value == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_titleButtonColumnEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#endif

#if defined(VERSION_US) || defined(VERSION_US_REV1)

/**
 * Routes a widget event to the title button handler table on the US builds.
 * @param widget Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventData0 First handler argument, passed through.
 * @param eventData1 Second handler argument, passed through.
 * @param eventData2 Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Menu_DispatchTitleButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    TitleButtonColumnEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_titleButtonEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_titleButtonEventHandlers;
        index = 0;
        do {
            if (g_titleButtonEventTable[index].event == eventId) {
                actor = widget;
                actor_kind = actor->resource;
                table_kind = g_titleButtonEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}
#endif
