#include "Menu/player_initplayersettingsscreen.h"
#include "Frontend/options_list_declarations.h"
#include "Ui/smp_slider.h"
#include "Ui/ui_address_symbols.h"
#include "Menu/menu_advancefademeter.h"
#include "Scene/cache_allocateresourceat.h"
#include "Render/rangenode.h"
#include "Menu/Player/player_selectnextplayersettingsentry_symbols.h"
#include "Ui/XFiles/x_stdio.h"
#include "Common/player_join_requests.h"
#include "Menu/Player/player_selectnextalternateplayersettingsentry_symbols.h"
#include "Ai/player.h"
#include "types.h"
#include "Menu/scroll.h"
#include "Ui/Tsmos/Smp/smp_button.h"
#include "Smp/smp_slider.h"
#include "Engine/Audio/T2SoundElement.h"
#if ((defined(VERSION_EU) || defined(VERSION_EU_X)))
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE)
#define PLAYER_SETTINGS_ID(id) ((id) - 2)
#else
#define PLAYER_SETTINGS_ID(id) (id)
#endif

#define ST ((void **)g_playerSettingsScreen)
/**
 * Builds the player settings screen and loads player 0's settings into it.
 * @param root Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 100 bytes into g_playerSettingsScreen (not freed here), creates the fade, flicker, two plain
 * buttons, three list buttons and two 248 step sliders, sets the current player to 0 and the next screen to -1,
 * keeps the player number label widget, and calls Player_SelectPlayerSettingsEntry(0).
 */
s32 Player_InitPlayerSettingsScreen(s32 root) {
    g_playerSettingsScreen = (struct StateMenuSelectPlayerSettingsEntry *)Cache_AllocateMemory(100);
    ST[0] = SmpFade_CreateFadeWidget(PLAYER_SETTINGS_ID(91), PLAYER_SETTINGS_ID(92));
    SmpButton_WrapButtonWidget(PLAYER_SETTINGS_ID(94));
    g_playerSettingsScreen->a = SmpButton_CreateListWidget(PLAYER_SETTINGS_ID(100), PLAYER_SETTINGS_ID(101));
    SmpButton_AppendListText(g_playerSettingsScreen->a, g_matchOptionsCursorNormalLabel[0]);
    SmpButton_AppendListText(g_playerSettingsScreen->a, g_playerSettingsPrimaryListLabels[0]);
    g_playerSettingsScreen->b = SmpButton_CreateListWidget(PLAYER_SETTINGS_ID(97), PLAYER_SETTINGS_ID(99));
    SmpButton_AppendListText(g_playerSettingsScreen->b, g_toggleListClearLabel[0]);
    SmpButton_AppendListText(g_playerSettingsScreen->b, g_toggleListSetLabel[0]);
    g_playerSettingsScreen->c = SmpSlider_CreateSliderWidget(PLAYER_SETTINGS_ID(102), PLAYER_SETTINGS_ID(103), 248);
    g_playerSettingsScreen->d = SmpSlider_CreateSliderWidget(PLAYER_SETTINGS_ID(106), PLAYER_SETTINGS_ID(107), 248);
    g_playerSettingsScreen->e = SmpButton_CreateListWidget(PLAYER_SETTINGS_ID(104), PLAYER_SETTINGS_ID(105));
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_playerSettingsSecondaryListLabels[0]);
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_playerSettingsTapText[0]);
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_playerSettingsMixedText[0]);
    SmpButton_WrapButtonWidget(PLAYER_SETTINGS_ID(96));
    ST[1] = SmpFlicker_CreateFlickerWidget(PLAYER_SETTINGS_ID(93), 110);
    ((s32 *)g_playerSettingsScreen)[9] = 3;
    ((s32 *)g_playerSettingsScreen)[8] = -1;
    ST[11] = Node_FindWidgetByResourceId(root, PLAYER_SETTINGS_ID(95));
    ((s32 *)g_playerSettingsScreen)[10] = 0;
    Player_SelectPlayerSettingsEntry(0);
    return 0;
}
#undef ST
#undef PLAYER_SETTINGS_ID
#else
#if defined(VERSION_EU_X)
#define EU_ID(eu, eux) (eux)
#else
#define EU_ID(eu, eux) (eu)
#endif

#define ST ((void **)g_playerSettingsScreen)
/**
 * Builds the player settings screen with labels in the selected language and loads player 0's settings into it.
 * @param root Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 100 bytes into g_playerSettingsScreen (not freed here), creates the fade, flicker, two plain
 * buttons, three list buttons and two 248 step sliders, sets the current player to 0 and the next screen to -1,
 * keeps the player number label widget, and calls Player_SelectPlayerSettingsEntry(0).
 */
s32 Player_InitPlayerSettingsScreen(s32 root) {
    u8 *settings = (u8 *)&g_gameSettings;
    g_playerSettingsScreen = (struct StateMenuSelectPlayerSettingsEntry *)Cache_AllocateMemory(100);
    ST[0] = SmpFade_CreateFadeWidget(EU_ID(91, 95), EU_ID(92, 96));
    SmpButton_WrapButtonWidget(EU_ID(94, 98));
    g_playerSettingsScreen->a = SmpButton_CreateListWidget(EU_ID(100, 104), EU_ID(101, 105));
    SmpButton_AppendListText(g_playerSettingsScreen->a, g_matchOptionsCursorNormalLabelByLanguage[settings[1409]]);
    SmpButton_AppendListText(g_playerSettingsScreen->a, g_alternateSettingsModeLabels[settings[1409]]);
    g_playerSettingsScreen->b = SmpButton_CreateListWidget(EU_ID(97, 101), EU_ID(99, 102));
    SmpButton_AppendListText(g_playerSettingsScreen->b, g_optionsOffLabels[settings[1409]]);
    SmpButton_AppendListText(g_playerSettingsScreen->b, g_alternateSettingsControlLabels[settings[1409]]);
    g_playerSettingsScreen->c = SmpSlider_CreateSliderWidget(EU_ID(102, 106), EU_ID(103, 107), 248);
    g_playerSettingsScreen->d = SmpSlider_CreateSliderWidget(EU_ID(106, 110), EU_ID(107, 111), 248);
    g_playerSettingsScreen->e = SmpButton_CreateListWidget(EU_ID(104, 108), EU_ID(105, 109));
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_alternateSettingsHandLabels[settings[1409]]);
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_alternateSettingsFinalChoiceLabelsEu[settings[1409]]);
    SmpButton_AppendListText(g_playerSettingsScreen->e, g_alternateSettingsFinalChoiceLabelsEuX[settings[1409]]);
    SmpButton_WrapButtonWidget(EU_ID(96, 100));
    ST[1] = SmpFlicker_CreateFlickerWidget(EU_ID(93, 97), 110);
    ((s32 *)g_playerSettingsScreen)[9] = 3;
    ((s32 *)g_playerSettingsScreen)[8] = -1;
    ST[11] = Node_FindWidgetByResourceId(root, EU_ID(95, 99));
    ((s32 *)g_playerSettingsScreen)[10] = 0;
    Player_SelectPlayerSettingsEntry(0);
    return 0;
}
#undef ST
#undef EU_ID
#endif

/**
 * Loads one player's saved settings into the controls of the player settings screen.
 * @param entryIndex Player index 0 to 3; not checked.
 * @behavior Writes entryIndex to that player's slot field in g_gameSettings.playerSettings, then sets the three
 * list buttons and two sliders of g_playerSettingsScreen from the profile's saved values.
 */
void Player_SelectPlayerSettingsEntry(s32 entryIndex) {
    u8 *slot = &g_gameSettings.playerSettings[entryIndex].slot;

    *slot = entryIndex;
    SmpButton_SelectListEntry(g_playerSettingsScreen->a, g_profileSlotSettingsPrimaryListSelection[entryIndex * 400]);
    SmpButton_SelectListEntry(g_playerSettingsScreen->b, g_profileSlotSettingsSecondaryListSelection[entryIndex * 400]);
    SmpSlider_SetSliderItem(g_playerSettingsScreen->c, g_profileSlotSettingsPrimarySliderItem[entryIndex * 400]);
    SmpSlider_SetSliderItem(g_playerSettingsScreen->d, g_profileSlotSettingsSecondarySliderItem[entryIndex * 400]);
    SmpButton_SelectListEntry(g_playerSettingsScreen->e, g_profileSlotSettingsExtraListSelection[entryIndex * 400]);
}

/**
 * Saves the controls of the player settings screen for one player.
 * @param entryIndex Player index 0 to 3; not checked.
 * @behavior Copies the three list selections and two slider positions of g_playerSettingsScreen into the profile's
 * saved settings and into bytes 121, 122, 123, 125 and 130 of g_playerSettings[entryIndex].
 */
void Player_StorePlayerSettingsEntry(s32 entryIndex) {
    u8 *config;

    config = (u8 *)&g_playerSettings[entryIndex];
    g_profileSlotSettingsPrimaryListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_playerSettingsScreen->a);
    do {
        g_profileSlotSettingsSecondaryListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_playerSettingsScreen->b);
        g_profileSlotSettingsPrimarySliderItem[entryIndex * 400] = SmpSlider_GetSliderItem(g_playerSettingsScreen->c);
        g_profileSlotSettingsSecondarySliderItem[entryIndex * 400] = SmpSlider_GetSliderItem(g_playerSettingsScreen->d);
        g_profileSlotSettingsExtraListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_playerSettingsScreen->e);
    } while (0);
    config[123] = g_profileSlotSettingsPrimaryListSelection[entryIndex * 400];
    config[125] = g_profileSlotSettingsSecondaryListSelection[entryIndex * 400];
    config[121] = g_profileSlotSettingsPrimarySliderItem[entryIndex * 400];
    config[122] = g_profileSlotSettingsSecondarySliderItem[entryIndex * 400];
    config[130] = g_profileSlotSettingsExtraListSelection[entryIndex * 400];
}

void Player_SelectAlternatePlayerSettingsEntry(s32 entryIndex);
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
#define ID(id) ((id) + 4)
#else
#define ID(id) (id)
#endif

/**
 * Builds the alternate player settings screen on EU and EU-X and loads player 0's settings into it.
 * @param window Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 80 bytes into g_alternatePlayerSettingsScreen (not freed here), creates two plain buttons,
 * three list buttons and two 255 step sliders, keeps the player number label widget, sets the current player to 0
 * and calls Player_SelectAlternatePlayerSettingsEntry(0).
 */
s32 Player_OpenAlternatePlayerSettingsScreen(void *window) {
    u8 *settings;
    void *firstList;
    g_alternatePlayerSettingsScreen = Cache_AllocateMemory(80);
    SmpButton_WrapButtonWidget(ID(454));
    firstList = SmpButton_CreateListWidget(ID(457), ID(458));
    settings = (u8 *)&g_gameSettings;
    g_alternatePlayerSettingsScreen->listA = firstList;
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listA, g_matchOptionsCursorNormalLabelByLanguage[settings[1409]]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listA, g_alternateSettingsModeLabels[settings[1409]]);
    g_alternatePlayerSettingsScreen->listB = SmpButton_CreateListWidget(ID(465), ID(466));
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listB, g_optionsOffLabels[settings[1409]]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listB, g_alternateSettingsControlLabels[settings[1409]]);
    g_alternatePlayerSettingsScreen->panels[0] = SmpSlider_CreateSliderWidget(ID(463), ID(464), 0xFF);
    g_alternatePlayerSettingsScreen->panels[1] = SmpSlider_CreateSliderWidget(ID(461), ID(462), 0xFF);
    g_alternatePlayerSettingsScreen->listC = SmpButton_CreateListWidget(ID(459), ID(460));
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listC, g_alternateSettingsHandLabels[settings[1409]]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listC, g_alternateSettingsFinalChoiceLabelsEu[settings[1409]]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listC, g_alternateSettingsFinalChoiceLabelsEuX[settings[1409]]);
    SmpButton_WrapButtonWidget(ID(456));
    g_alternatePlayerSettingsScreen->window = Node_FindWidgetByResourceId(window, ID(455));
    g_alternatePlayerSettingsScreen->selection = 0;
    Player_SelectAlternatePlayerSettingsEntry(0);
    return 0;
}
#undef ID
#endif
#undef PLAYER_SETTINGS_ID
#undef ST
#undef EU_ID

/**
 * Loads one player's saved settings into the controls of the alternate player settings screen.
 * @param entryIndex Player index 0 to 3; not checked.
 * @behavior Writes entryIndex to that player's slot field in g_gameSettings.playerSettings, then sets the three
 * list buttons and two sliders of g_alternatePlayerSettingsScreen from the profile's saved values.
 */
void Player_SelectAlternatePlayerSettingsEntry(s32 entryIndex) {
    u8 *slot = &g_gameSettings.playerSettings[entryIndex].slot;

    *slot = entryIndex;
    SmpButton_SelectListEntry(g_alternatePlayerSettingsScreen->listA, g_profileSlotSettingsPrimaryListSelection[entryIndex * 400]);
    SmpButton_SelectListEntry(g_alternatePlayerSettingsScreen->listB, g_profileSlotSettingsSecondaryListSelection[entryIndex * 400]);
    SmpSlider_SetSliderItem(g_alternatePlayerSettingsScreen->panels[0], g_profileSlotSettingsPrimarySliderItem[entryIndex * 400]);
    SmpSlider_SetSliderItem(g_alternatePlayerSettingsScreen->panels[1], g_profileSlotSettingsSecondarySliderItem[entryIndex * 400]);
    SmpButton_SelectListEntry(g_alternatePlayerSettingsScreen->listC, g_profileSlotSettingsExtraListSelection[entryIndex * 400]);
}

/**
 * Saves the controls of the alternate player settings screen for one player.
 * @param entryIndex Player index 0 to 3; not checked.
 * @behavior Copies the three list selections and two slider positions of g_alternatePlayerSettingsScreen into the
 * profile's saved settings and into bytes 121, 122, 123, 125 and 130 of g_playerSettings[entryIndex].
 */
void Player_StoreAlternatePlayerSettingsEntry(s32 entryIndex) {
    u8 *config;

    config = (u8 *)&g_playerSettings[entryIndex];
    g_profileSlotSettingsPrimaryListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_alternatePlayerSettingsScreen->listA);
    do {
        g_profileSlotSettingsSecondaryListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_alternatePlayerSettingsScreen->listB);
        g_profileSlotSettingsPrimarySliderItem[entryIndex * 400] = SmpSlider_GetSliderItem(g_alternatePlayerSettingsScreen->panels[0]);
        g_profileSlotSettingsSecondarySliderItem[entryIndex * 400] = SmpSlider_GetSliderItem(g_alternatePlayerSettingsScreen->panels[1]);
        g_profileSlotSettingsExtraListSelection[entryIndex * 400] = SmpButton_GetListSelection(g_alternatePlayerSettingsScreen->listC);
    } while (0);
    config[123] = g_profileSlotSettingsPrimaryListSelection[entryIndex * 400];
    config[125] = g_profileSlotSettingsSecondaryListSelection[entryIndex * 400];
    config[121] = g_profileSlotSettingsPrimarySliderItem[entryIndex * 400];
    config[122] = g_profileSlotSettingsSecondarySliderItem[entryIndex * 400];
    config[130] = g_profileSlotSettingsExtraListSelection[entryIndex * 400];
}

/**
 * Releases the player settings screen state.
 * @return Always 0.
 * @behavior Frees g_playerSettingsScreen and sets it to null.
 */
s32 Player_FreePlayerSettingsScreen(void) {
    Cache_FreeMemory(g_playerSettingsScreen);
    g_playerSettingsScreen = 0;
    return 0;
}

/**
 * Stub handler of the player settings screen that does nothing.
 * @return Always 0.
 * @behavior Has no side effects.
 */
s32 Player_EmptySettingsEntryHook(void) {
    return 0;
}

/**
 * Per-frame handler that leaves the player settings screen once its fade out ends.
 * @return Always 0.
 * @behavior In transition mode 4, marks the event handled and switches to the stored next screen, or returns to the
 * previous screen when it is -1. Other modes do nothing.
 */
s32 Player_UpdatePlayerSettingsExit(void) {
    switch (SmpSlider_GetTransitionMode(((struct MenuStepState *)g_playerSettingsScreen)->menu)) {
    case 3:
        break;
    case 4:
        MarkMenuEventHandled();
        if (((struct MenuStepState *)g_playerSettingsScreen)->value != -1) {
            SmXlate_SwitchScreen(((struct MenuStepState *)g_playerSettingsScreen)->value);
        } else {
            Menu_ReturnToPreviousScreen();
        }
        break;
    }
    return 0;
}

/**
 * Stub handler of the player settings screen that does nothing.
 * @return Always 0.
 * @behavior Has no side effects.
 */
s32 Player_EmptySettingsConfirmHook(void) {
    return 0;
}

/**
 * Confirm-button handler of the player settings screen.
 * @return Always 0.
 * @behavior Marks the event handled. Only when element 96 (DE 94, EU-X 100) is focused, saves the current player's
 * settings, sets the next screen to -1 and starts the fade out (transition mode 2).
 */
s32 Player_ConfirmPlayerSettingsEntry(void) {
    struct MenuStepState *state;
    MarkMenuEventHandled();
#if defined(VERSION_DE)
    if (Menu_GetFocusedElementId() == 94) {
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    if (Menu_GetFocusedElementId() == 96) {
#elif defined(VERSION_EU_X)
    if (Menu_GetFocusedElementId() == 100) {
#endif
        Player_StorePlayerSettingsEntry(((struct MenuStepState *)g_playerSettingsScreen)->item);
        state = g_playerSettingsScreen;
        state->value = -1;
        SmpSlider_SetTransitionMode(state->menu, 2);
    }
    return 0;
}

/**
 * Back-button handler of the player settings screen.
 * @return Always 0.
 * @behavior Marks the event handled, sets the next screen to -1 and starts the fade out (transition mode 2).
 * @note The shown player's controls are not saved; players stepped away from earlier keep what was saved then.
 */
s32 Player_CancelPlayerSettingsEntry(void) {
    struct MenuStepState *state;

    MarkMenuEventHandled();
    state = g_playerSettingsScreen;
    state->value = -1;
    SmpSlider_SetTransitionMode(state->menu, 2);
    return 0;
}

/**
 * Saves the shown player's settings and switches the player settings screen to the next player.
 * @param element Not used.
 * @param eventId Not used.
 * @param eventPayload Not used.
 * @param buttonState The step happens only when this is 1.
 * @return Always 0.
 * @behavior Marks the event handled. On a press, calls Player_StorePlayerSettingsEntry for the current player,
 * moves the index by one with wrap-around over 0 to 3, calls Player_SelectPlayerSettingsEntry, and formats the
 * player number (index + 1) into the screen's text buffer shown by its label, then plays sound 3713.
 */
s32 Player_SelectNextPlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 buttonState) {
    s32 nextItem;

    MarkMenuEventHandled();
    if (buttonState == 1) {
        Player_StorePlayerSettingsEntry(((struct MenuStepState *)g_playerSettingsScreen)->item);
        nextItem = ((struct MenuStepState *)g_playerSettingsScreen)->item + 1;
        ((struct MenuStepState *)g_playerSettingsScreen)->item = nextItem;
        if (nextItem >= 4) {
            ((struct MenuStepState *)g_playerSettingsScreen)->item = 0;
        }
        Player_SelectPlayerSettingsEntry(((struct MenuStepState *)g_playerSettingsScreen)->item);
        XStdio_FormatBuffer(((struct MenuStepState *)g_playerSettingsScreen)->text, RW_LOCALIZED_TEXT(g_playerSettingsSlotNumberFormat, g_playerSettingsSlotNumberTranslations, g_playerSettingsSlotNumberTranslations, g_languageIndex), ((struct MenuStepState *)g_playerSettingsScreen)->item + 1);
        ((struct MenuStepState *)g_playerSettingsScreen)->label->text = (void *) (((struct MenuStepState *)g_playerSettingsScreen)->text);
        SoundElement_PlayFlatSound(3713);
        return 0;
    }
    return 0;
}

/**
 * Saves the shown player's settings and switches the player settings screen to the previous player.
 * @param element Not used.
 * @param eventId Not used.
 * @param eventPayload Not used.
 * @param buttonState The step happens only when this is 1.
 * @return Always 0.
 * @behavior Marks the event handled. On a press, calls Player_StorePlayerSettingsEntry for the current player,
 * moves the index by one with wrap-around over 0 to 3, calls Player_SelectPlayerSettingsEntry, and formats the
 * player number (index + 1) into the screen's text buffer shown by its label, then plays sound 3713.
 */
s32 Player_SelectPreviousPlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 buttonState) {
    s32 previousItem;

    MarkMenuEventHandled();
    if (buttonState == 1) {
        Player_StorePlayerSettingsEntry(((struct MenuStepState *)g_playerSettingsScreen)->item);
        previousItem = ((struct MenuStepState *)g_playerSettingsScreen)->item - 1;
        ((struct MenuStepState *)g_playerSettingsScreen)->item = previousItem;
        if (previousItem < 0) {
            ((struct MenuStepState *)g_playerSettingsScreen)->item = 3;
        }
        Player_SelectPlayerSettingsEntry(((struct MenuStepState *)g_playerSettingsScreen)->item);
        XStdio_FormatBuffer(((struct MenuStepState *)g_playerSettingsScreen)->text, RW_LOCALIZED_TEXT(g_playerSettingsSlotNumberFormat, g_playerSettingsSlotNumberTranslations, g_playerSettingsSlotNumberTranslations, g_languageIndex), ((struct MenuStepState *)g_playerSettingsScreen)->item + 1);
        ((struct MenuStepState *)g_playerSettingsScreen)->label->text = (void *) (((struct MenuStepState *)g_playerSettingsScreen)->text);
        SoundElement_PlayFlatSound(3713);
        return 0;
    }
    return 0;
}

/**
 * Routes a widget event to the player settings screen handler table.
 * @param eventTarget Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventCode First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param repeatCount Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Player_DispatchPlayerSettingsEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    PlayerSettingsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_playerSettingsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_playerSettingsEventHandlers;
        index = 0;
        do {
            if (g_playerSettingsEventIds[index].value == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_playerSettingsEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#if defined(VERSION_DE)
enum { k_altPlayerSettingsHeadButtonId = 450, k_altPlayerSettingsWindowWidgetId = 451, k_altPlayerSettingsTailButtonId = 452, k_altPlayerSettingsPrimaryListId = 453, k_altPlayerSettingsPrimaryListItemId = 454, k_altPlayerSettingsModeListId = 455, k_altPlayerSettingsModeListItemId = 456, k_altPlayerSettingsSliderBId = 457, k_altPlayerSettingsSliderBChildId = 458, k_altPlayerSettingsSliderAId = 459, k_altPlayerSettingsSliderAChildId = 460, k_altPlayerSettingsToggleListId = 461, k_altPlayerSettingsToggleListItemId = 462 };
#else
enum { k_altPlayerSettingsHeadButtonId = 454, k_altPlayerSettingsWindowWidgetId = 455, k_altPlayerSettingsTailButtonId = 456, k_altPlayerSettingsPrimaryListId = 457, k_altPlayerSettingsPrimaryListItemId = 458, k_altPlayerSettingsModeListId = 459, k_altPlayerSettingsModeListItemId = 460, k_altPlayerSettingsSliderBId = 461, k_altPlayerSettingsSliderBChildId = 462, k_altPlayerSettingsSliderAId = 463, k_altPlayerSettingsSliderAChildId = 464, k_altPlayerSettingsToggleListId = 465, k_altPlayerSettingsToggleListItemId = 466 };
#endif

/**
 * Builds the alternate player settings screen on US and DE and loads player 0's settings into it.
 * @param parent Root widget of the screen; it MUST contain the screen's widgets.
 * @return Always 0.
 * @behavior Allocates 80 bytes into g_alternatePlayerSettingsScreen (not freed here), creates two plain buttons,
 * three list buttons and two 255 step sliders, keeps the player number label widget, sets the current player to 0
 * and calls Player_SelectAlternatePlayerSettingsEntry(0).
 */
s32 Player_BuildItemLabelList(void *parent) {
    void *list;

    g_alternatePlayerSettingsScreen = Cache_AllocateMemory(80);
    SmpButton_WrapButtonWidget(k_altPlayerSettingsHeadButtonId);
    list = SmpButton_CreateListWidget(k_altPlayerSettingsPrimaryListId, k_altPlayerSettingsPrimaryListItemId);
    g_alternatePlayerSettingsScreen->listA = list;
    SmpButton_AppendListText(list, g_matchOptionsCursorNormalLabel[0]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listA, g_playerSettingsPrimaryListLabels[0]);
    list = SmpButton_CreateListWidget(k_altPlayerSettingsToggleListId, k_altPlayerSettingsToggleListItemId);
    g_alternatePlayerSettingsScreen->listB = list;
    SmpButton_AppendListText(list, g_toggleListClearLabel[0]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listB, g_toggleListSetLabel[0]);
    g_alternatePlayerSettingsScreen->panels[0] = SmpSlider_CreateSliderWidget(k_altPlayerSettingsSliderAId, k_altPlayerSettingsSliderAChildId, 0xFF);
    g_alternatePlayerSettingsScreen->panels[1] = SmpSlider_CreateSliderWidget(k_altPlayerSettingsSliderBId, k_altPlayerSettingsSliderBChildId, 0xFF);
    list = SmpButton_CreateListWidget(k_altPlayerSettingsModeListId, k_altPlayerSettingsModeListItemId);
    g_alternatePlayerSettingsScreen->listC = list;
    SmpButton_AppendListText(list, g_playerSettingsSecondaryListLabels[0]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listC, g_playerSettingsTapText[0]);
    SmpButton_AppendListText(g_alternatePlayerSettingsScreen->listC, g_playerSettingsMixedText[0]);
    SmpButton_WrapButtonWidget(k_altPlayerSettingsTailButtonId);
    g_alternatePlayerSettingsScreen->window = Node_FindWidgetByResourceId(parent, k_altPlayerSettingsWindowWidgetId);
    g_alternatePlayerSettingsScreen->selection = 0;
    Player_SelectAlternatePlayerSettingsEntry(0);
    return 0;
}
#endif

/**
 * Releases the alternate player settings screen state.
 * @return Always 0.
 * @behavior Frees g_alternatePlayerSettingsScreen and sets it to null.
 */
s32 Player_FreeAlternatePlayerSettingsScreen(void) {
    Cache_FreeMemory(g_alternatePlayerSettingsScreen);
    g_alternatePlayerSettingsScreen = 0;
    return 0;
}

/**
 * Stub handler of the alternate settings screen that does nothing.
 * @return Always 0.
 * @behavior Has no side effects.
 */
s32 Player_EmptyAlternateSettingsEntryHook(void) {
    return 0;
}

/**
 * Stub handler of the alternate settings screen that does nothing.
 * @return Always 0.
 * @behavior Has no side effects.
 */
s32 Player_EmptyAlternateSettingsExitHook(void) {
    return 0;
}

/**
 * Confirm-button handler of the alternate player settings screen.
 * @return Always 0.
 * @behavior Marks the event handled. Only when element 456 (DE 452, EU-X 460) is focused, saves the current
 * player's settings, posts the menu reply -1 if the previous screen is 22 and 11 otherwise, and returns to that
 * screen.
 */
s32 Player_ConfirmAlternatePlayerSettingsEntry(void) {
    MarkMenuEventHandled();
#if defined(VERSION_DE)
    if (Menu_GetFocusedElementId() == 452) {
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
    if (Menu_GetFocusedElementId() == 456) {
#elif defined(VERSION_EU_X)
    if (Menu_GetFocusedElementId() == 460) {
#endif
        Player_StoreAlternatePlayerSettingsEntry(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item);
        Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 11);
        Menu_ReturnToPreviousScreen();
    }
    return 0;
}

/**
 * Back-button handler of the alternate player settings screen.
 * @return Always 0.
 * @behavior Marks the event handled, posts the menu reply -1 if the previous screen is 22 and 11 otherwise, and
 * returns to that screen.
 * @note The shown player's controls are not saved.
 */
s32 Player_CancelAlternatePlayerSettingsEntry(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 11);
    Menu_ReturnToPreviousScreen();
    return 0;
}

/**
 * Saves the shown player's settings and switches the alternate settings screen to the next player.
 * @param element Not used.
 * @param eventId Not used.
 * @param eventPayload Not used.
 * @param selectionPressed The step happens only when this is 1.
 * @return Always 0.
 * @behavior Marks the event handled. On a press, calls Player_StoreAlternatePlayerSettingsEntry for the current
 * player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectAlternatePlayerSettingsEntry, and
 * formats the player number (index + 1) into the screen's text buffer shown by its label.
 */
s32 Player_SelectNextAlternatePlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 selectionPressed) {
    s32 selectedEntry;

    MarkMenuEventHandled();
    if (selectionPressed == 1) {
        Player_StoreAlternatePlayerSettingsEntry(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item);
        selectedEntry = ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item + 1;
        ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item = selectedEntry;
        if (selectedEntry >= 4) {
            ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item = 0;
        }
        Player_SelectAlternatePlayerSettingsEntry(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item);
        XStdio_FormatBuffer(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->text, RW_LOCALIZED_TEXT(g_playerSettingsSlotNumberFormat, g_playerSettingsSlotNumberTranslations, g_playerSettingsSlotNumberTranslations, g_languageIndex), ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item + 1);
        ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->label->text = (void *) (((struct StyleNextState *)g_alternatePlayerSettingsScreen)->text);
        return 0;
    }
    return 0;
}

/**
 * Saves the shown player's settings and switches the alternate settings screen to the previous player.
 * @param element Not used.
 * @param eventId Not used.
 * @param eventPayload Not used.
 * @param selectionPressed The step happens only when this is 1.
 * @return Always 0.
 * @behavior Marks the event handled. On a press, calls Player_StoreAlternatePlayerSettingsEntry for the current
 * player, moves the index by one with wrap-around over 0 to 3, calls Player_SelectAlternatePlayerSettingsEntry, and
 * formats the player number (index + 1) into the screen's text buffer shown by its label.
 */
s32 Player_SelectPreviousAlternatePlayerSettingsEntry(s32 element, s32 eventId, s32 eventPayload, s32 selectionPressed) {
    s32 selectedEntry;

    MarkMenuEventHandled();
    if (selectionPressed == 1) {
        Player_StoreAlternatePlayerSettingsEntry(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item);
        selectedEntry = ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item - 1;
        ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item = selectedEntry;
        if (selectedEntry < 0) {
            ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item = 3;
        }
        Player_SelectAlternatePlayerSettingsEntry(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item);
        XStdio_FormatBuffer(((struct StyleNextState *)g_alternatePlayerSettingsScreen)->text, RW_LOCALIZED_TEXT(g_playerSettingsSlotNumberFormat, g_playerSettingsSlotNumberTranslations, g_playerSettingsSlotNumberTranslations, g_languageIndex), ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->item + 1);
        ((struct StyleNextState *)g_alternatePlayerSettingsScreen)->label->text = (void *) (((struct StyleNextState *)g_alternatePlayerSettingsScreen)->text);
        return 0;
    }
    return 0;
}

/**
 * Routes a widget event to the alternate settings screen handler table.
 * @param eventObject Widget that received the event; its resource id is the actor kind.
 * @param eventId Event code.
 * @param eventPayload First handler argument, passed through.
 * @param eventValue Second handler argument, passed through.
 * @param eventExtra Third handler argument, passed through.
 * @return The first matching handler's result, or 0 when none matches or the table is empty.
 * @behavior Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource
 * id or the wildcard 30000, passing all five arguments.
 */
s32 Player_DispatchAlternatePlayerSettingsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra) {
    AlternatePlayerSettingsEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_alternatePlayerSettingsEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_alternatePlayerSettingsEventHandlers;
        index = 0;
        do {
            if (g_alternatePlayerSettingsEventIds[index].value == eventId) {
                actor = eventObject;
                actor_kind = actor->resource;
                table_kind = g_alternatePlayerSettingsEventActorKinds[index].value;
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventObject, eventId, eventPayload, eventValue, eventExtra);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

