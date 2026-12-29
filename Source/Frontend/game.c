#include "Common/menulistscreen.h"
#include "Frontend/menu_commitoptionspage.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/menuimage.h"
#include "Game/game.h"
#include "Frontend/options_list_declarations.h"
#include "Common/game_session.h"
#include "Menu/localized_game_option_choices.h"
#include "Node/node_configurescrolledtablecell.h"
#include "Common/widget_texture_retention.h"
#include "Menu/menu_advancefademeter.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit OPTIONS.CPP */
#if defined(VERSION_US) || defined(VERSION_US_REV1)
#endif
#if defined(VERSION_DE)
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Smp/smp_slider.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "types.h"
#include "Common/widget_tree.h"
#include "Engine/defs.h"
/* Localized label pointers for the memory-mode list (rev1 g_optionsResolutionLoRezChoiceLabels..g_optionsResolutionLetterboxChoiceLabels). */
/**
 * Builds the German options screen over the running session and pauses the game clock.
 * @behavior Allocates the screen state, enables music and stops other audio, sets up the sliding tabs, resolution list, gamma slider and buttons, disables widgets according to the controller mode, starts the menu image transition, hides the root and aims the options camera.
 * @param node root widget of the options menu.
 * @return always zero.
 * @note In controller mode 0 one widget is disabled outside a cup and another unless a slot is enabled with controller 1. Modes 1 to 4 disable both.
 * @note The high resolution and letterbox entries are offered only when memory size is not 4 MiB.
 */
s32 Menu_OpenGameOptionsScreen(void *node) {
    Shared_Game *settings;
    MenuWidget *handle;
    MenuWidget *marker;
    MenuWidget *header;
    MenuWidget *rumble;
    MenuWidget *pak;
    MenuWidget *prompt;
    MenuListWidget *secondListHandle;
    void *slider;
    s32 i;
    s32 rem;

    g_optionsShortcutScreen = Cache_AllocateMemory(108);
    g_optionsShortcutScreen->sound = SoundElement_GetMusicPlaybackEnabled();
    SoundElement_SetMusicPlaybackEnabled(52);
    SoundElement_DisableMusicGainOverride();
    SoundElement_StopAudioExceptKey(-1);
    g_optionsShortcutScreen->page = 1;
    g_optionsShortcutScreen->pages = 4;
    g_optionsShortcutScreen->leftTab = Node_FindWidgetByResourceId(node, 891);
    g_optionsShortcutScreen->leftTab->x -= g_optionsShortcutScreen->leftTab->width;
    g_optionsShortcutScreen->leftStep = g_optionsShortcutScreen->leftTab->width / 4;
    rem = g_optionsShortcutScreen->leftTab->width - g_optionsShortcutScreen->leftStep * 4;
    g_optionsShortcutScreen->leftTab->x += rem;
    g_optionsShortcutScreen->rightTab = Node_FindWidgetByResourceId(node, 898);
    g_optionsShortcutScreen->rightTab->x += g_optionsShortcutScreen->rightTab->width;
    g_optionsShortcutScreen->rightStep = g_optionsShortcutScreen->rightTab->width / 4;
    rem = g_optionsShortcutScreen->rightTab->width - g_optionsShortcutScreen->rightStep * 4;
    g_optionsShortcutScreen->rightTab->x -= rem;
    g_optionsShortcutScreen->title = SmpFlicker_CreateFlickerWidget(879, 110);
    marker = Node_FindWidgetByResourceId(node, 878);
    g_optionsShortcutScreen->marker = marker;
    Widget_SetWidgetFlag08(marker, 0);
    (Node_FindWidgetByResourceId(node, 896))->alpha = 110;
    header = Node_FindWidgetByResourceId(node, 897);
    g_optionsShortcutScreen->header = header;
    header->alpha = 140;
    g_optionsShortcutScreen->footer = Node_FindWidgetByResourceId(node, 876);
    rumble = Node_FindWidgetByResourceId(node, 894);
    g_optionsShortcutScreen->rumbleIcon = rumble;
    Widget_SetWidgetFlag08(rumble, 1);
    (Node_FindWidgetByResourceId(node, 895))->alpha = 110;
    pak = Node_FindWidgetByResourceId(node, 880);
    g_optionsShortcutScreen->pakIcon = pak;
    Widget_SetWidgetFlag08(pak, 0);
    SmpButton_WrapButtonWidget(889);
    SmpButton_WrapButtonWidget(890);
    secondListHandle = SmpButton_CreateListWidget(887, 888);
    g_optionsShortcutScreen->secondList = secondListHandle;
    SmpButton_AppendListText(secondListHandle, g_optionsLowResolutionLabels[0]);
    if (Defs_GetMemorySize() != 0x400000) {
        SmpButton_AppendListText(g_optionsShortcutScreen->secondList, g_optionsHighResolutionLabels);
        SmpButton_AppendListText(g_optionsShortcutScreen->secondList, g_optionsLetterboxLabels);
    }
    settings = &g_gameSettings;
    SmpButton_SelectListEntry(g_optionsShortcutScreen->secondList, settings->resolution);
    slider = SmpSlider_CreateSliderWidget(881, 882, 128);
    g_optionsShortcutScreen->slider = slider;

    SmpSlider_SetSliderItem((struct Scroll *)slider, settings->lightingGamma);
    switch (settings->controllerMode) {
    case 0:
        if (ScenarioSetup_IsCupSelected() == 0) {
            Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(node, 884), 1);
        }
        handle = Node_FindWidgetByResourceId(node, 886);
        Widget_SetWidgetFlag100(handle, 1);
        for (i = 0; i < 8; i++) {
            if (settings->playerSettings[i].enabled == 1 && settings->playerSettings[i].computer == 1) {
                Widget_SetWidgetFlag100(handle, 0);
                break;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(node, 886), 1);
        Widget_SetWidgetFlag100(Node_FindWidgetByResourceId(node, 884), 1);
        break;
    }
    SmpButton_WrapButtonWidget(886);
    SmpButton_WrapButtonWidget(883);
    SmpButton_WrapButtonWidget(884);
    SmpButton_WrapButtonWidget(885);
    g_optionsShortcutScreen->state = 0;
    Tsmos_DeactivateControllerState();
    Frontend_InitMenuImage(g_optionsShortcutScreen, 103, 0, 0, 0);
    Frontend_StartMenuImageTransition(g_optionsShortcutScreen);
    g_optionsShortcutScreen->cursor = 0;
    g_optionsShortcutScreen->selection = -1;
    Widget_SetWidgetFlag08(node, 0);
    g_gameSession.clockPaused = 1;
    g_selectionMessageReply.ready = 0;
    g_selectionMessageReply.value = -1;
    Menu_ConfigureOptionsCamera();
    prompt = Node_FindWidgetByResourceId(node, 877);
    g_optionsShortcutScreen->prompt = prompt;
    Widget_SetWidgetFlag08(prompt, 1);
    return 0;
}
#endif

/* unit FRONTEND_CLOSESETTINGSPAGE.CPP */
#if defined(VERSION_DE)
/**
 * Tears down the German options page.
 * @behavior Frees the page state, clears the pointer and loads the strings of language 0 when the archive has languages.
 * @return always zero.
 */
s32 Frontend_CloseSettingsPage(void) {
    Cache_FreeMemory(g_optionsPage);
    g_optionsPage = 0;
    Node_LoadLanguageStringsIfAny(0);
    return 0;
}
#endif

/* unit FRONTEND_HANDLEOPTIONSPAGESHORTCUT.CPP */
#include "Smp/smp_slider.h"
#include "Menu/menu.h"

/* Acts on the mode of the menu held first in the block g_optionsPage points to: in mode 4 it calls
   MarkMenuEventHandled and then either SmXlate_SwitchScreen with the block's word at 0x20, when that is not -1,
   or Menu_ReturnToPreviousScreen. Returns zero. */

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
enum { SHORTCUT_RESET = 80, SHORTCUT_SIX = 87, SHORTCUT_FIVE = 88 };
#elif defined(VERSION_EU_X)
enum { SHORTCUT_RESET = 92, SHORTCUT_SIX = 82, SHORTCUT_FIVE = 85 };
#endif

/**
 * Leaves the options page once its closing transition has finished.
 * @behavior Does nothing until the page's menu reaches transition mode 4. It then marks the event handled and switches to the stored screen, or returns to the previous screen when the stored value is -1.
 * @return always zero.
 */
s32 Frontend_UpdateOptionsPageExit(void) {
    switch (SmpSlider_GetTransitionMode(g_optionsPage->menu)) {
    case 3:
        break;
    case 4:
        MarkMenuEventHandled();
        if (g_optionsPage->value != -1) {
            SmXlate_SwitchScreen(g_optionsPage->value);
        } else {
            Menu_ReturnToPreviousScreen();
        }
        break;
    }
    return 0;
}

/**
 * Turns a confirmed options button into an exit destination and starts leaving the page.
 * @behavior Marks the event handled. For one of the three exit buttons it stores -1, 6 or 5 as the destination, saves the settings from the page and starts transition mode 2. Other elements change nothing.
 * @return always zero.
 */
s32 Frontend_HandleOptionsPageShortcut(void) {
    s32 focusedElementIdResult;
    s32 shortcutHandled;
    MarkMenuEventHandled();
    shortcutHandled = 1;
    focusedElementIdResult = Menu_GetFocusedElementId();
    switch(focusedElementIdResult) {
    case SHORTCUT_RESET:g_optionsPage->value=-1;break;
    case SHORTCUT_SIX:g_optionsPage->value=6;break;
    case SHORTCUT_FIVE:g_optionsPage->value=5;break;
    default:shortcutHandled=0;break;
    }
    if (shortcutHandled == 1) {
        Menu_CommitOptionsPage();
        SmpSlider_SetTransitionMode(g_optionsPage->menu, 2);
    }
    return 0;
}

/* unit FRONTEND_CLOSEOPTIONSPAGE.CPP */
/**
 * Backs out of the options page while keeping the chosen settings.
 * @behavior Marks the event handled, stores -1 so the exit returns to the previous screen, starts transition mode 2 and saves the settings from the page.
 * @return always zero.
 */
s32 Frontend_CloseOptionsPage(void) {
    struct OptionsCommitContext *state;

    MarkMenuEventHandled();
    state = g_optionsPage;
    state->value = -1;
    SmpSlider_SetTransitionMode(state->menu, 2);
    Menu_CommitOptionsPage();
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Placeholder options event handler on the US builds.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnOptionsEventZeroA(void) {
    return 0;
}

/**
 * Second placeholder options event handler on the US builds.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnOptionsEventZeroB(void) {
    return 0;
}
#endif

/* unit FRONTEND_RETURNGERMANOPTIONSEVENTZEROA.CPP */
#if defined(VERSION_DE)
/**
 * Placeholder options event handler on the German build.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnGermanOptionsEventZeroA(void) {
    return 0;
}

/**
 * Second placeholder options event handler on the German build.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnGermanOptionsEventZeroB(void) {
    return 0;
}
#endif

/* unit FRONTEND_RETURNEUOPTIONSEVENTZEROA.CPP */
#if defined(VERSION_EU)
/**
 * Placeholder options event handler on the EU build.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnEuOptionsEventZeroA(void) {
    return 0;
}

/**
 * Second placeholder options event handler on the EU build.
 * @behavior Has no effects, so the event is left unhandled.
 * @return always zero.
 */
s32 Frontend_ReturnEuOptionsEventZeroB(void) {
    return 0;
}
#endif

/* unit FRONTEND_CREATEGAMEOPTIONSSCREEN.CPP */
/* Calls the handler registered for eventKind (tables g_gameOptionsEventKinds, g_gameOptionsActorKinds, g_gameOptionsEventHandlers). A row matches when its event equals eventKind and its kind equals the actor's kind or is the any-kind wildcard 0x7530. Returns the handler's result, or zero when no row matches. */


/**
 * Routes an options page event to the handler registered for it.
 * @behavior Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.
 * @param menuActor widget the event targets.
 * @param eventKind event identifier to match.
 * @param eventDataOne first event argument, passed through.
 * @param eventDataTwo second event argument, passed through.
 * @param eventDataThree third event argument, passed through.
 * @return the handler's result, or zero when no row matches.
 */
s32 Frontend_DispatchOptionsPageEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree) {
    GameOptionsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_gameOptionsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_gameOptionsEventHandlers;
        index = 0;
        do {
            if (g_gameOptionsEventKinds[index][0] == eventKind) {
                actor = menuActor;
                actor_kind = actor->resource;
                table_kind = g_gameOptionsActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(menuActor, eventKind, eventDataOne, eventDataTwo, eventDataThree);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#include "Frontend/game_options_labels.h"

/**
 * Builds the compact game options screen shown from within a session.
 * @behavior Allocates the screen state, creates the blood mode list where this version has one, the resolution list and the gamma slider showing the current settings, wraps the buttons and deactivates the controller state.
 * @return always zero.
 * @note The high resolution and letterbox entries are offered only when memory size is not 4 MiB.
 */
s32 Frontend_CreateGameOptionsScreen(void) {

    Shared_Game *settings;
    struct MenuListWidget *list;
    s32 slider;

    g_gameOptionsScreenState = Cache_AllocateMemory(16);
    SmpButton_WrapButtonWidget((445 - OPTIONS_RESOURCE_SHIFT));
    SmpButton_WrapButtonWidget((450 - OPTIONS_RESOURCE_SHIFT));
    if (OPTIONS_HAS_FIRST_LIST) {
    list = SmpButton_CreateListWidget(443, 444);
    g_gameOptionsScreenState->bloodModeList = list;
    SmpButton_AppendListText(g_gameOptionsScreenState->bloodModeList, gameOptionsLabel(0));
    SmpButton_AppendListText(g_gameOptionsScreenState->bloodModeList, gameOptionsLabel(1));
    SmpButton_AppendListText(g_gameOptionsScreenState->bloodModeList, gameOptionsLabel(2));
    settings = &g_gameSettings;
    SmpButton_SelectListEntry(g_gameOptionsScreenState->bloodModeList, settings->bloodMode);
    }
    list = SmpButton_CreateListWidget((446 - OPTIONS_RESOURCE_SHIFT), (447 - OPTIONS_RESOURCE_SHIFT));
    g_gameOptionsScreenState->resolutionList = list;
    SmpButton_AppendListText(g_gameOptionsScreenState->resolutionList, gameOptionsLabel(3));
    if (Defs_GetMemorySize() != 0x400000) {
        SmpButton_AppendListText(g_gameOptionsScreenState->resolutionList, gameOptionsLabel(4));
        SmpButton_AppendListText(g_gameOptionsScreenState->resolutionList, gameOptionsLabel(5));
    }
    if (!OPTIONS_HAS_FIRST_LIST) settings = &g_gameSettings;
    SmpButton_SelectListEntry(g_gameOptionsScreenState->resolutionList, settings->resolution);
    slider = SmpSlider_CreateSliderWidget((448 - OPTIONS_RESOURCE_SHIFT), (449 - OPTIONS_RESOURCE_SHIFT), 128);
    g_gameOptionsScreenState->gammaSlider = slider;

    SmpSlider_SetSliderItem((struct Scroll *)slider, settings->lightingGamma);
    SmpButton_WrapButtonWidget((451 - OPTIONS_RESOURCE_SHIFT));
    SmpButton_WrapButtonWidget((452 - OPTIONS_RESOURCE_SHIFT));
    g_gameOptionsScreenState->state = 0;
    Tsmos_DeactivateControllerState();
    return 0;
}
#endif



/* unit FRONTEND_HANDLETABOPTIONSSHORTCUT.CPP */
/* The first message this handles and how many it takes: eu-x numbers the messages 4 higher, de 4
   lower and takes only 8, as each cartridge's own bytes show; us, us-rev1 and eu share 0x377 and 10. */

/* The message screen g_gameOptionsScreenState; its handled flag marks the message handled. */


/**
 * Tears down the compact options screen and gives control back to play.
 * @behavior Frees the screen state, activates the controller state and clears the pointer.
 * @return always zero.
 */
s32 Frontend_DestroyCompactOptionsPage(void) {
    Cache_FreeMemory(g_gameOptionsScreenState);
    Tsmos_ActivateControllerState();
    g_gameOptionsScreenState = 0;
    return 0;
}

/**
 * Lets controller input through once the compact options screen is up.
 * @behavior On the first call activates the controller state and records that it did. Later calls change nothing.
 * @return always zero.
 */
s32 Frontend_ActivateCompactOptionsPage(void) {
    struct CompactOptionsCommitContext *state = g_gameOptionsScreenState;

    if (state->flagWord == 0) {
        state->flagWord = 1;
        Tsmos_ActivateControllerState();
    }
    return 0;
}

/**
 * Carries out a confirmed button of the compact options screen.
 * @behavior Marks the event handled. Four element ids, numbered per version, report menu choice -1, 13, 12 or 14, save the settings and return to the previous screen. Other elements change nothing.
 * @return always zero.
 */
s32 Frontend_HandleCompactOptionsShortcut(void) {
    s32 handled;
    MarkMenuEventHandled();
    handled = 1;
    switch (Menu_GetFocusedElementId()) {
#if defined(VERSION_DE)
    case 447:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 451:
#elif defined(VERSION_EU_X)
    case 455:
#endif
        Random_SetMenuChoiceResult(-1);
        break;
#if defined(VERSION_DE)
    case 441:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 445:
#elif defined(VERSION_EU_X)
    case 449:
#endif
        Random_SetMenuChoiceResult(13);
        break;
#if defined(VERSION_DE)
    case 446:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 450:
#elif defined(VERSION_EU_X)
    case 454:
#endif
        Random_SetMenuChoiceResult(12);
        break;
#if defined(VERSION_DE)
    case 448:
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    case 452:
#elif defined(VERSION_EU_X)
    case 456:
#endif
        Random_SetMenuChoiceResult(14);
        break;
    default:
        handled = 0;
        break;
    }
    if (handled == 1) {
        Menu_CommitCompactOptionsPage();
        Menu_ReturnToPreviousScreen();
    }
    return 0;
}

/**
 * Backs out of the compact options screen while keeping the chosen settings.
 * @behavior Marks the event handled, reports menu choice -1, saves the settings and returns to the previous screen.
 * @return always zero.
 */
s32 Frontend_CloseCompactOptionsPage(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(-1);
    Menu_CommitCompactOptionsPage();
    Menu_ReturnToPreviousScreen();
    return 0;
}

/**
 * Routes a compact options event to the handler registered for it.
 * @behavior Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.
 * @param menuActor widget the event targets.
 * @param eventKind event identifier to match.
 * @param eventDataOne first event argument, passed through.
 * @param eventDataTwo second event argument, passed through.
 * @param eventDataThree third event argument, passed through.
 * @return the handler's result, or zero when no row matches.
 */
s32 Frontend_DispatchCompactOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree) {
    CompactOptionsEventHandler *entry;
    MenuWidget *actor;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_compactOptionsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_compactOptionsEventHandlers;
        index = 0;
        do {
            if (g_compactOptionsEventKinds[index][0] == eventKind) {
                actor = menuActor;
                actor_kind = actor->resource;
                table_kind = g_compactOptionsActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(menuActor, eventKind, eventDataOne, eventDataTwo, eventDataThree);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

/**
 * Tears down the tabbed options screen.
 * @behavior Frees the screen state, activates the controller state, clears the pointer and releases the cinema sequence context.
 * @return always zero.
 */
s32 Frontend_DestroyTabOptionsPage(void) {
    Cache_FreeMemory(g_optionsShortcutScreen);
    Tsmos_ActivateControllerState();
    g_optionsShortcutScreen = 0;
    Cinema_ReleaseSequenceContext();
    return 0;
}

/**
 * Slides the tabbed options screen back into view.
 * @behavior Deactivates the controller state, restarts the menu image transition, marks the screen shown with its timer at -1, shows both windows and releases the cinema sequence context.
 */
static inline void Frontend_ReopenTabOptionsShortcut(void) {
    Tsmos_DeactivateControllerState();
    Frontend_StartMenuImageTransition(g_optionsShortcutScreen);
    g_optionsShortcutScreen->shown = 1;
    g_optionsShortcutScreen->timer = -1;
    Widget_SetWidgetFlag08(g_optionsShortcutScreen->window, 1);
    Widget_SetWidgetFlag08(g_optionsShortcutScreen->second_window, 1);
    Cinema_ReleaseSequenceContext();
}

/**
 * Moves on to another stage of the current cup from the options screen.
 * @behavior Deactivates the controller state and starts a random unplayed cup stage. On success it restarts the menu image transition. When no stage is left it sets message mode 5, next mode 4 and a timer of 20.
 */
static inline void Frontend_RetryTabOptionsShortcut(void) {
    Tsmos_DeactivateControllerState();
    if (ScenarioSetup_StartRandomCupStage() == 0) {
        g_optionsShortcutScreen->messageMode = 5;
        g_optionsShortcutScreen->messageNextMode = 4;
        g_optionsShortcutScreen->timer = 20;
    } else {
        Frontend_StartMenuImageTransition(g_optionsShortcutScreen);
        g_optionsShortcutScreen->shown = 1;
        g_optionsShortcutScreen->timer = 0;
    }
}

/**
 * Carries out a confirmed button of the tabbed options screen.
 * @behavior Marks the event handled. By element id, numbered per version, it reopens the screen, starts another cup stage or reports menu choice 23, 13, 12 or 14. For any of these it then saves the settings from the page.
 * @return always zero.
 */
s32 Frontend_HandleTabOptionsShortcut(void) {
    s32 handled;
    u32 message;
    MarkMenuEventHandled();
    handled = 1;
    message = Menu_GetFocusedElementId() -
#if defined(VERSION_DE)
        883;
#elif defined(VERSION_EU_X)
        891;
#else
        887;
#endif
    switch (message) {
#if defined(VERSION_DE)
    case 0:
#else
    case 6:
#endif
        Frontend_ReopenTabOptionsShortcut();
        break;
#if defined(VERSION_DE)
    case 3:
#else
    case 9:
#endif
        Random_SetMenuChoiceResult(23);
        break;
#if defined(VERSION_DE)
    case 1:
#else
    case 7:
#endif
        Frontend_RetryTabOptionsShortcut();
        break;
#if defined(VERSION_DE)
    case 6:
#else
    case 0:
#endif
        Random_SetMenuChoiceResult(13);
        break;
#if defined(VERSION_DE)
    case 7:
#else
    case 5:
#endif
        Random_SetMenuChoiceResult(12);
        break;
#if defined(VERSION_DE)
    case 2:
#else
    case 8:
#endif
        Random_SetMenuChoiceResult(14);
        break;
    default:
        handled = 0;
        break;
    }
    if (handled == 1) {
        Menu_CommitTabOptionsPage();
    }
    return 0;
}

/**
 * Swallows an event on the tabbed options screen.
 * @behavior Marks the menu event handled and does nothing else.
 * @return always zero.
 */
s32 Frontend_ConsumeTabOptionsEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Routes a tabbed options event to the handler registered for it.
 * @behavior Walks the handler table and calls the first row whose event kind matches and whose widget kind is the widget's resource id or the 30000 wildcard.
 * @param menuActor widget the event targets.
 * @param eventKind event identifier to match.
 * @param eventDataOne first event argument, passed through.
 * @param eventDataTwo second event argument, passed through.
 * @param eventDataThree third event argument, passed through.
 * @return the handler's result, or zero when no row matches.
 */
s32 Frontend_DispatchTabOptionsEvent(void *menuActor, s32 eventKind, s32 eventDataOne, s32 eventDataTwo, s32 eventDataThree) {
    TabOptionsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    struct MenuWidget *actor;

    if (g_tabOptionsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_tabOptionsEventHandlers;
        index = 0;
        do {
            if (g_tabOptionsEventKinds[index][0] == eventKind) {
                actor = menuActor;
                actor_kind = actor->resource;
                table_kind = g_tabOptionsActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(menuActor, eventKind, eventDataOne, eventDataTwo, eventDataThree);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#if defined(VERSION_DE)
unsigned int k_FrontendHandletaboptionsshortcutEncodedWords[2] = {
    0x00424034, 0x0042405C,
};
#endif

/* unit MENU_CREATELOCALIZEDSETTINGSPAGE.CPP */
#if defined(VERSION_EU_X)
/* Per-language label pointer tables, indexed by the settings language byte (0x581). */

/**
 * Builds the eu-x options page with all labels in the selected language.
 * @behavior Allocates the page state, creates the blood, two player screen layout and resolution lists showing the current settings, the gamma slider, buttons, caption and title, and sets the exit destination to -1.
 * @param node root widget used to find the caption item.
 * @return always zero.
 * @note The high resolution and letterbox entries are offered only when memory size is not 4 MiB.
 */
s32 Menu_CreateLocalizedSettingsPage(void *node) {
    Shared_Game *settings;
    void *firstList;
    void *secondList;
    void *thirdList;
    void *title;
    void *slider;
    g_optionsPage = Cache_AllocateMemory(40);
    g_optionsPage->menu = SmpFade_CreateFadeWidget(79, 80);
    SmpButton_WrapButtonWidget(82);
    SmpButton_WrapButtonWidget(85);
    firstList = SmpButton_CreateListWidget(83, 84);
    settings = &g_gameSettings;
    g_optionsPage->bloodModeList = firstList;
    SmpButton_AppendListText(firstList, g_optionsOffLabels[settings->language]);
    SmpButton_AppendListText(g_optionsPage->bloodModeList, g_optionsRedLabels[settings->language]);
    SmpButton_AppendListText(g_optionsPage->bloodModeList, g_optionsGreenLabels[settings->language]);
    SmpButton_SelectListEntry(g_optionsPage->bloodModeList, settings->bloodMode);
    secondList = SmpButton_CreateListWidget(86, 87);
    g_optionsPage->twoPlayerScreenList = secondList;
    SmpButton_AppendListText(secondList, g_optionsHorizontalLabels[settings->language]);
    SmpButton_AppendListText(g_optionsPage->twoPlayerScreenList, g_optionsVerticalLabels[settings->language]);
    SmpButton_SelectListEntry(g_optionsPage->twoPlayerScreenList, settings->twoPlayerScreenPreference);
    thirdList = SmpButton_CreateListWidget(88, 89);
    g_optionsPage->resolutionList = thirdList;
    SmpButton_AppendListText(thirdList, g_optionsResolutionLoRezChoiceLabels[settings->language]);
    if (Defs_GetMemorySize() != 0x400000) {
        SmpButton_AppendListText(g_optionsPage->resolutionList, g_optionsResolutionHiRezChoiceLabels[settings->language]);
        SmpButton_AppendListText(g_optionsPage->resolutionList, g_optionsResolutionLetterboxChoiceLabels[settings->language]);
    }
    SmpButton_SelectListEntry(g_optionsPage->resolutionList, settings->resolution);
    slider = SmpSlider_CreateSliderWidget(90, 91, 128);
    g_optionsPage->gammaSlider = (struct Scroll *)slider;
    SmpSlider_SetSliderItem((struct Scroll *)slider, settings->lightingGamma);
    SmpButton_WrapButtonWidget(93);
    Node_FindWidgetByResourceId(node, 94)->text = g_optionsLocalizedShortcutText[settings->language];
    SmpButton_WrapButtonWidget(92);
    title = SmpFlicker_CreateFlickerWidget(81, 110);
    g_optionsPage->state = 3;
    g_optionsPage->title = title;
    g_optionsPage->value = -1;
    return 0;
}
#endif
#if defined(VERSION_EU)
#endif

/* unit MENU_DRAWCLIPPEDWIDGETSIBLINGS.CPP */
#if defined(VERSION_EU_X)
/**
 * Tears down the eu-x options page and applies the chosen language.
 * @behavior Frees the page state, clears the pointer and reloads the strings of the current language when the archive has languages.
 * @return always zero.
 */
int Menu_DestroyEuxOptionsAndReloadLanguage(void) {
    Cache_FreeMemory(g_optionsPage);
    g_optionsPage = 0;
    Node_LoadLanguageStringsIfAny(g_languageIndex);
    return 0;
}
#endif

/* unit GAME.CPP */
#if defined(VERSION_EU_X)
#include "Game/game.h"
/**
 * Steps the eu-x language setting back to the previous of its three languages.
 * @behavior Marks the event handled. On a press state of 1 it decrements the language with wrap from 0 to 2, updates the caption and plays sound 3713.
 * @param window widget tree holding the caption item.
 * @param b unused.
 * @param c unused.
 * @param press press state. Only 1 acts.
 * @return always zero.
 */
s32 Frontend_SelectPreviousLanguage(void *window, s32 b, s32 c, s32 press) {
    MarkMenuEventHandled();
    if (press != 1) {
        return 0;
    }
    {
        Shared_Game *g = &g_gameSettings;
        if (g->language == 0) g->language = 2; else g->language--;
    }
    ((MenuWidget *)Node_FindWidgetByResourceId(window, 94))->text = g_optionsLocalizedShortcutText[g_languageIndex];
    SoundElement_PlayFlatSound(3713);
    return 0;
}
#endif

#if defined(VERSION_EU_X)
/**
 * Steps the eu-x language setting on to the next of its three languages.
 * @behavior Marks the event handled. On a press state of 1 it increments the language with wrap from 2 to 0, updates the caption and plays sound 3713.
 * @param window widget tree holding the caption item.
 * @param b unused.
 * @param c unused.
 * @param press press state. Only 1 acts.
 * @return always zero.
 */
s32 Frontend_SelectNextLanguage(void *window, s32 b, s32 c, s32 press) {
    MarkMenuEventHandled();
    if (press != 1) {
        return 0;
    }
    {
        Shared_Game *g = &g_gameSettings;
        if (g->language == 2) g->language = 0; else g->language++;
    }
    ((MenuWidget *)Node_FindWidgetByResourceId(window, 94))->text = g_optionsLocalizedShortcutText[g_languageIndex];
    SoundElement_PlayFlatSound(3713);
    return 0;
}
#endif
