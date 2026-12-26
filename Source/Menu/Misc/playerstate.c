#include "Ai/Nav/Patrol/patrol.h"
#include "Engine/events.h"
#include "Common/pakqueuestate.h"
#include "Menu/Misc/cmenuprofile_activatefirstconfirmingplayer.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Engine/defs.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Misc/Playerstate/cmenuprofile_adjustgamespeedfactor_symbols.h"
#include "Menu/Misc/Playerstate/cmenuprofile_formatprofilequantitylabel_symbols.h"
#include "Menu/player_settings_text.h"
#include "Menu/Misc/cmenuprofile_opentimedplayerdialog.h"
#include "Common/packed_callback_symbols.h"
#include "Menu/Pak/timer_cancelpendingoperation.h"
#include "Render/rangenode.h"
#include "Menu/teammenu.h"
#include "Ovlgame/scene_dispatchandrecyclequeuedtriggers.h"
#include "Control/control.h"
#include "Menu/menu_address_symbols.h"
#include "Menu/Misc/playerstate.h"
#include "Common/shared_gameslot.h"
#include "Ai/player.h"

/**
 * Resets the eight player slots' character and enables the slot of the first controller pressing A.
 * @behavior Sets the character byte of all eight player settings records to 0. Then checks controllers 0 to 3 in
 * order and, for the first with A newly pressed, sets that record's enabled byte to 1 and its slot number to the
 * controller index. Records that were already enabled are not cleared.
 */
void CMenuProfile_ActivateFirstConfirmingPlayer(void) {
    Shared_PlayerSettingsRecord *step;
    Shared_PlayerSettingsRecord *settings;
    s32 i;
    s32 active;
    i = 7;
    step = (Shared_PlayerSettingsRecord *)&g_gameSettings + 7;
    for (; i >= 0; i--) {
        ((Shared_Game *)step)->playerSettings[0].character = 0;
        step--;
    }
    i = 0;
    active = 1;
    settings = g_playerSettings;
    for (; i < 4; i++) {
        if (Control_IsAButtonPressed(&g_controllerProfiles[i]) != 0) {
            settings[i].enabled = active;
            settings[i].slot = i;
            break;
        }
    }
}

/**
 * Finds the first controller, in port order, with A newly pressed.
 * @param[out] out Receives the controller index 0 to 3, or -1 when none has it pressed. MUST NOT be null.
 * @return The matching controller profile, or null when none has A pressed.
 * @behavior Reads the four controller profiles and writes only *out.
 */
ControllerProfile *CMenuProfile_FindConfirmingController(s32 *out) {
    s32 i;
    ControllerProfile *s;
    i = 0;
    s = g_controllerProfiles;
    while (i < 4) {
        if (Control_IsAButtonPressed(s) != 0) {
            *out = i;
            return s;
        }
        i++;
        s++;
    }
    *out = -1;
    return 0;
}

/**
 * Counts connected controllers, giving 0 unless every one of them has its player slot enabled.
 * @return The number of connected controllers, or 0 as soon as a connected controller's settings record is not
 * enabled.
 * @behavior Reads the four controller profiles and the matching player settings records. Writes nothing.
 * @note The settings pointer advances one player record per controller, so the first record it shows is that player's.
 */
s32 CMenuProfile_CountReadyConnectedPlayers(void) {
    char *rosterRecord;
    s32 controllerIndex;
    s32 connectedCount;
    s32 controllerOffset;

    connectedCount = 0;
    controllerIndex = 0;
    rosterRecord = (char *)&g_gameSettings;
    controllerOffset = 0;
loop_1:
    if (*(s32 *) ((char *) g_controllerProfiles + controllerOffset) != 0) {
        connectedCount += 1;
        if (((Shared_Game *)rosterRecord)->playerSettings[0].enabled == 0) {
            return 0;
        }
    }
    rosterRecord += sizeof(Shared_PlayerSettingsRecord);
    controllerIndex += 1;
    controllerOffset += 548;
    if (controllerIndex >= 4) {
        return connectedCount;
    }
    goto loop_1;
}

/**
 * Restarts the round end delay timer.
 * @behavior Sets g_profileConfirmationElapsedTime to 0.
 */
void CMenuProfile_ResetRoundEndDelay(void) {
    g_profileConfirmationElapsedTime = 0;
}

/**
 * Accumulates frame time and ends the round once the delay reaches 120.
 * @return 1 when the delay has reached 120.0, otherwise 0.
 * @behavior Adds g_frameElapsedTime to g_profileConfirmationElapsedTime. At 120.0 it clears the match teams counter
 * and calls Playerai_EndRound, and it does so again on later calls until the timer is reset.
 */
s32 CMenuProfile_UpdateRoundEndDelay(void) {
    f32 time;
    CGameStatus *counters;

    time = g_profileConfirmationElapsedTime + g_frameElapsedTime;
    g_profileConfirmationElapsedTime = time;
    if ((120.0f) <= time) {
        counters = &g_gameSettings.counters;
        counters->teams = 0;
        Playerai_EndRound((char *)counters - offsetof(Shared_MenuData, game.counters));
        return 1;
    }
    return 0;
}

/**
 * Row callback that shows the blue blood score label.
 * @param labelItem Row to label.
 * @return Always 0.
 * @behavior Sets labelItem->resource to g_profileBlueBloodScoreLabel.
 */
s32 CMenuProfile_SetFirstResultLabel(MenuBuildEntry *labelItem) {
    labelItem->resource = (s32)(&g_profileBlueBloodScoreLabel);
    return 0;
}

/**
 * Row callback that shows the red blood score label.
 * @param labelItem Row to label.
 * @return Always 0.
 * @behavior Sets labelItem->resource to g_redBloodScoreText.
 */
s32 CMenuProfile_SetSecondResultLabel(MenuBuildEntry *labelItem) {
    labelItem->resource = (s32)(&g_redBloodScoreText);
    return 0;
}

/**
 * Constant-zero controller selection hook.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 CMenuProfile_ControllerSelectionReturnZero(void) {
    return 0;
}

/**
 * Tells whether the match counters show a round under way or finished.
 * @return 1 when the round, elapsed or state counter is nonzero, otherwise 0.
 * @behavior Reads g_gameSettings.counters only.
 */
s32 CMenuProfile_HasRoundProgress(void) {
    CGameStatus *base = &g_gameSettings.counters;
    s32 result;

    result = 0;
    if ((base->round != 0) || (base->elapsed != 0) || (base->state != 0)) {
        result = 1;
    }
    return result;
}

/**
 * Menu handler that resets the controller pak state of the menu's controller.
 * @param entry Not used.
 * @param menu Menu context whose owner and widget (controller profile) MUST be valid.
 * @return Always 1.
 * @behavior Clears m_FragTagMode, disables the pak on the controller's port, resets that controller's pak state,
 * sets its profile mode to 1 and clears the owner's playerStateDirty.
 */
s32 CMenuProfile_ResetPlayerControllerProfile(s32 entry, PlayerProfileMenuContext *menu) {
    ControllerProfile **slot;

    g_gameSettings.counters.m_FragTagMode = 0;
    slot = &menu->widget;
    Control_DisableControllerPak((*slot)->port);
    Control_ResetControllerPak(*slot);
    Control_SetProfileMode(*slot, 1);
    menu->owner->playerStateDirty = 0;
    return 1;
}

/**
 * Tells whether the match counters show round progress.
 * @return 1 when the round, elapsed or state counter is nonzero, otherwise 0.
 * @behavior Reads g_gameSettings.counters only.
 */
s32 CMenuProfile_HasSavedRoundProgress(void) {
    s32 hasProgress;
    CGameStatus *state;

    state = &g_gameSettings.counters;
    hasProgress = 0;
    if ((state->round != 0) || (state->elapsed != 0) || (state->state != 0)) {
        hasProgress = 1;
    }
    return hasProgress;
}

/**
 * Row callback that steps the menu selection stored in the player's profile from controller input.
 * @param menuItem Not used.
 * @param menuContext Menu (PlayerProfileMenuContext view) whose owner player and profile MUST be valid; also
 * supplies the controller.
 * @return Always 0.
 * @behavior Left lowers and right or A raises the profile's menuSelection byte by 1, clamped to 0 to 10, and stores
 * it back.
 */
s32 CMenuProfile_AdjustControllerSelection(void *menuItem, void *menuContext) {
    Player *p;
    u8 *bytep;
    s32 result;

    p = (void *)((PlayerProfileMenuContext *)menuContext)->owner;
    bytep = &p->profile->menuSelection;
    result = Menu_AdjustValue(menuContext, *bytep, 1, 0, 10, 0);
    *bytep = (u8)result;
    return 0;
}

const float g_CMenuProfile_AdjustGameSpeedFactorConstantWords[2] = {
    1.0f, 0.5f,
};

/**
 * Constant-zero game speed hook.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 CMenuProfile_GameSpeedReturnZero(void) {
    return 0;
}

/**
 * Tells whether the match counters show round progress, for the dialog rows.
 * @return 1 when the round, elapsed or state counter is nonzero, otherwise 0.
 * @behavior Reads g_gameSettings.counters only.
 */
s32 CMenuProfile_HasDialogRoundProgress(void) {
    CGameStatus *s = &g_gameSettings.counters;
    s32 result;

    result = 0;
    if ((s->round != 0) || (s->elapsed != 0) || (s->state != 0)) {
        result = 1;
    }
    return result;
}

/**
 * Menu handler that opens the player dialog in its primary form.
 * @param entry Not used.
 * @param menuContext Menu context whose selection player, character view and dialog parent MUST be valid.
 * @return Always 1.
 * @behavior Clears the player's alternate dialog flag, sets its character to 0 and opens g_playerMenuDialogTable on
 * the parent's message list.
 */
s32 CMenuProfile_OpenPrimaryPlayerDialog(void *entry, PlayerDialogMenuContext *menuContext) {
    Obj1C *selectionPlayer;

    selectionPlayer = menuContext->selectionPlayer;
    selectionPlayer->alternateDialogFlag = 0;
    selectionPlayer->player.profile->character = 0;
    Menu_OpenDialog((char *)&selectionPlayer->player.camera->messageList, g_playerMenuDialogTable, &selectionPlayer->player, selectionPlayer->player.controllerProfile, (void *)selectionPlayer->player.slot);
    return 1;
}

/**
 * Menu handler that opens the player dialog in its alternate form.
 * @param entry Not used.
 * @param menuContext Menu context whose selection player, character view and dialog parent MUST be valid.
 * @return Always 1.
 * @behavior Sets the player's alternate dialog flag, sets its character to 0 and opens g_playerMenuDialogTable on
 * the parent's message list.
 */
s32 CMenuProfile_OpenAlternatePlayerDialog(void *entry, PlayerDialogMenuContext *menuContext) {
    Obj1C *selectionPlayer;

    selectionPlayer = menuContext->selectionPlayer;
    selectionPlayer->alternateDialogFlag = 1;
    selectionPlayer->player.profile->character = 0;
    Menu_OpenDialog((char *)&selectionPlayer->player.camera->messageList, g_playerMenuDialogTable, &selectionPlayer->player, selectionPlayer->player.controllerProfile, (void *)selectionPlayer->player.slot);
    return 1;
}

/**
 * Row callback that steps the game speed selection and derives the match speed factor from it.
 * @param menuItem Not used.
 * @param obj Menu passed to Menu_AdjustValue; its word at 0x20 is the controller profile that is read.
 * @return Always 0.
 * @behavior Steps g_profileGameSpeedSelection within 0 to 15, then writes the table offset for it plus
 * g_profileGameSpeedPreview.scale into g_gameSettings.speedFactor, clamped to the range g_profileGameSpeedWrapLimit
 * to 2.0.
 * @bug When right or A is pressed a second Menu_AdjustValue call is made but its result is discarded, so the
 * selection still moves by only one step.
 */
s32 CMenuProfile_AdjustGameSpeedFactor(void *menuItem, struct GameSpeedMenuValue *obj)
{
    f32 scale;

    g_profileGameSpeedSelection = Menu_AdjustValue(obj, g_profileGameSpeedSelection, 1, 0, 15, 0);
    if (((s32 (*)(s32))Control_IsRightPressed)(obj->controllerIndex) != 0 || Control_IsAButtonPressed(obj->controllerIndex) != 0) {
        Menu_AdjustValue(obj, g_profileGameSpeedSelection, 1, 0, 15, 0);
    }
    scale = k_gameSpeedSelectionOffsets[g_profileGameSpeedSelection] + g_profileGameSpeedPreview.scale;
    if (!(scale < g_profileGameSpeedWrapLimit)) {
        if (!(scale > (2.0f))) {
            if (scale < g_profileGameSpeedWrapLimit) {
                scale = g_profileGameSpeedWrapLimit;
            }
        } else {
            scale = (2.0f);
        }
    } else {
        scale = g_profileGameSpeedWrapLimit;
    }
    g_gameSettings.speedFactor = scale;
    return 0;
}


/**
 * Row callback that shows the default speed label, or the scaled label with the current step number.
 * @param widget Label row whose text pointer is replaced.
 * @return Always 0.
 * @behavior When speedFactor equals g_profileGameSpeedDefault the default label is selected. Otherwise the scaled
 * label is selected and the selection minus 5 is formatted into the last three characters of its shared text (per
 * language on EU builds).
 */
s32 CMenuProfile_UpdateGameSpeedLabel(Shared_DebugWidget *widget) {
    char *text;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Shared_Game *game = &g_gameSettings;
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    if (game->speedFactor == g_profileGameSpeedDefault) {
#else
    if (g_gameSettings.speedFactor == g_profileGameSpeedDefault) {
#endif
        widget->text = g_profileGameSpeedDefaultLabel;
    } else {
        widget->text = g_profileGameSpeedScaledLabel;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = widget->text[game->language];
#else
        text = *widget->text;
#endif
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(widget) - 3), g_profileGameSpeedFormat, g_profileGameSpeedSelection - 5);
    }
    return 0;
}

struct Field;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU_X)
#define PROFILE_QUANTITY_DEFAULT_LABELS_EU g_profileQuantityDefaultLabelsEuStorage
#else
#endif
#else
#endif

/**
 * Row callback that selects the label for a profile quantity and writes the number into it.
 * @param field Row whose text pointer is replaced.
 * @param holder Menu handle whose owner profile holds the quantity and whose selection index picks the label set.
 * @return Always 0.
 * @behavior Quantity 0 selects g_profileQuantityZeroLabels and 10 selects g_profileHandicapMaxLabels. Otherwise
 * selection index 1 to 3 picks a choice label and any other index the default, and the quantity is formatted into
 * the last two characters of that shared text.
 */
s32 CMenuProfile_FormatProfileQuantityLabel(struct Field *field, Shared_MenuHandle *holder) {
    s32 value = holder->owner->profile5D8->quantity;
    char *text;

    if (value == 0) {
        field->text = g_profileQuantityZeroLabels;
    } else if (value == 10) {
        field->text = g_profileHandicapMaxLabels;
    } else {
        switch (holder->selection->port) {
        case 0:
        default:
#if defined(VERSION_EU) || defined(VERSION_EU_X)
            field->text = PROFILE_QUANTITY_DEFAULT_LABELS_EU;
#else
            field->text = g_profileQuantityDefaultLabels;
#endif
            break;
        case 1:
            field->text = g_profileQuantityChoiceLabels[0];
            break;
        case 2:
            field->text = g_profileQuantityChoiceLabels[1];
            break;
        case 3:
            field->text = g_profileQuantityChoiceLabels[2];
            break;
        }
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = field->text[g_languageIndex];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_profileAlternateQuantityFormat, value);
#else
        text = *field->text;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2), g_profileQuantityFormat, value);
#endif
    }
    return 0;
}
#undef PROFILE_QUANTITY_DEFAULT_LABELS_EU


/**
 * Row callback that toggles the selecting player's profile mode between 0 and 1 from controller input.
 * @param menuItem Not used.
 * @param menuContext Menu whose selection player and profile options MUST be valid; also supplies the controller.
 * @return Always 0.
 * @behavior Steps controlMode with Menu_AdjustValue over 0 to 1 with wrapping and stores the result.
 */
s32 CMenuProfile_ToggleProfileMode(void *menuItem, ProfileModeMenuContext *menuContext) {
    AiProfile *profileOptions;

    profileOptions = menuContext->selectionPlayer->profile;
    profileOptions->controlMode = Menu_AdjustValue(menuContext, profileOptions->controlMode, 1, 0, 1, 1);
    return 0;
}

/**
 * Menu handler that opens the primary profile menu.
 * @param entry Not used.
 * @param menuOwner Creation parameters (struct ParamsPakAllocateMenu *) for the new menu.
 * @param menuContext Message list that will own the new menu.
 * @return Always 1, even when allocation fails.
 * @behavior Calls Menu_AllocateMenu with g_profilePrimaryMenuResource.
 */
s32 CMenuProfile_OpenPrimaryProfileMenu(void *entry, void *menuOwner, void *menuContext) {
    Menu_AllocateMenu(menuContext, menuOwner, &g_profilePrimaryMenuResource);
    return 1;
}

/**
 * Row callback that points a widget at the resource for the current selection.
 * @param widget Widget whose field is replaced.
 * @param handle Menu handle whose selection index MUST be within g_profileSelectionResources; it is not checked.
 * @return Always 0.
 * @behavior Sets widget->field from g_profileSelectionResources at that index.
 */
s32 CMenuProfile_BindSelectedDebugField(Shared_DebugWidget *widget, Shared_MenuHandle *handle) {
    widget->field = g_profileSelectionResources[handle->selection->port];
    return 0;
}

/**
 * Menu handler that opens the secondary profile menu.
 * @param entry Not used.
 * @param menuOwner Creation parameters (struct ParamsPakAllocateMenu *) for the new menu.
 * @param menuContext Message list that will own the new menu.
 * @return Always 1, even when allocation fails.
 * @behavior Calls Menu_AllocateMenu with g_profileSecondaryMenuResource.
 */
s32 CMenuProfile_OpenSecondaryProfileMenu(void *entry, void *menuOwner, void *menuContext) {
    Menu_AllocateMenu(menuContext, menuOwner, &g_profileSecondaryMenuResource);
    return 1;
}

/**
 * Row callback that labels a row from the owner's profile mode.
 * @param modeLabel Row to label.
 * @param menu Menu whose owner record holds the mode.
 * @return Always 0.
 * @behavior Sets modeLabel->resource to the mode zero label for mode 0 or g_profileMenuLabelWords for mode 1; other
 * modes leave it unchanged.
 */
s32 CMenuProfile_UpdateProfileModeLabel(MenuBuildEntry *modeLabel, MenuPlayerContext *menu) {
    switch (menu->modeOwner->record->mode) {
    case 0:
        modeLabel->resource = (s32)(&g_profileModeZeroLabel);
        break;
    case 1:
        modeLabel->resource = (s32)(&g_profileMenuLabelWords);
        break;
    }
    return 0;
}

/**
 * Enables the controller pak on the port of the menu's controller.
 * @param menuOwner Menu whose input controller MUST be valid.
 * @behavior Calls Control_EnableControllerPak with the controller's port.
 */
void CMenuProfile_EnableOwnerControllerPak(MenuBuildState *menuOwner) {
    Control_EnableControllerPak(menuOwner->input->port);
}

/**
 * Enables the controller pak of the pak menu's owner and drops any pending player message.
 * @param pakMenu Pak menu whose owner MUST be valid.
 * @behavior Enables the pak on the owner's controller port and clears g_pakPlayerMessagePending.
 */
void CMenuProfile_EnableControllerPakAndClearState(struct Shared_PakMenu *pakMenu) {
    Control_EnableControllerPak(pakMenu->owner->port);
    g_pakPlayerMessagePending = 0;
}

/**
 * Tells whether the match counters show round progress, for the profile rows.
 * @return 1 when the round, elapsed or state counter is nonzero, otherwise 0.
 * @behavior Reads g_gameSettings.counters only.
 */
s32 CMenuProfile_HasProfileRoundProgress(void) {
    CGameStatus *state = &g_gameSettings.counters;

    return state->round != 0 || state->elapsed != 0 || state->state != 0;
}

/**
 * Menu handler that silences audio and opens the profile action dialog for the row's player.
 * @param entry Not used.
 * @param menuContext Menu context giving the player and controller passed to the dialog.
 * @return Always 1.
 * @behavior Clears the pending player message flag, calls SoundElement_StopAudioExceptKey with key -1 and opens
 * g_pakProfileActionDialogResource on g_matchEndingTeamWheelClose.
 */
s32 CMenuProfile_OpenTimedPlayerDialog(void *entry, Arg1Struct *menuContext) {
    struct Player *player;

    player = menuContext->player;
    Timer_ClearTimerFlag();
    ((s32 (*)(s32))SoundElement_StopAudioExceptKey)(-1);
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakProfileActionDialogResource, player, menuContext->controller, 0);
    return 1;
}

/**
 * Constant-zero profile mode hook.
 * @return Always 0.
 * @behavior Returns 0. Reads and writes no state.
 */
s32 CMenuProfile_ProfileModeReturnZero(void) {
    return 0;
}

#if !(defined(VERSION_DE))
/**
 * Row callback that browses the player's character with a preview, and confirms it with A.
 * @param previewWidget Preview row that shows the model.
 * @param menu Menu giving the player and its controller.
 * @param menuContext Message list that will own the menu opened on confirm.
 * @return 1 when A was newly pressed, otherwise 0.
 * @behavior On A it starts the character's animation, plays the sound for the player's state and opens the
 * character preview menu. Otherwise it steps the player's character setting within 0 to 18 with wrapping, animates
 * the player and selects preview model kind 11.
 */
s32 CMenuProfile_UpdatePlayerAnimationChoice(void *previewWidget, MenuCMenuProfileUpdatePlayerAnimationChoice *menu, void *menuContext) {
    Player *player = menu->player;
    struct AiProfile *settings = player->profile;

    if (Control_IsAButtonPressed(menu->input) != 0) {
        Player_StartPlayerAnimation(player, settings->character);
        SoundElement_PlayFlatSound(g_profilePlayerAnimationChoices[player->state].mode);
        Menu_AllocateMenu(menuContext, menu, g_characterPreviewMenuRomResource);
        return 1;
    }
    settings->character = Menu_StepValue(menu, settings->character, 1, 0, 18, 1);
    Player_StartPlayerAnimation(player, settings->character);
    Menu_SelectPreviewModel(previewWidget, 11, settings->character);
    return 0;
}
#endif
