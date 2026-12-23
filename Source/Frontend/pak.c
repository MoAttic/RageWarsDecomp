#include "Common/pak_preview_selection.h"

/* unit PAK.CPP */
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
#include "Menu/menu_event_handlers.h"

/**
 * Picks the controller channel of a pak menu: the intro selected item in scan mode, otherwise the owner's controller port.
 * @param record pak menu record.
 * @return the channel number.
 */
static inline s32 Pak_GetMenuChannel(struct Shared_PakMenu *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->owner->controllerPort;
}

/**
 * Checks the pak status for the menu's channel and opens the menu dialog, or the fallback channel dialog when the check fails.
 * @param entry unused menu entry.
 * @param menu pak menu whose channel is checked.
 * @return always 1.
 * @behavior Opens the dialog for the controller pak of the menu's channel. A failed pak check opens the fallback channel dialog instead.
 */
s32 Pak_OpenPakChannel(s32 entry, Shared_PakMenu *menu) {
    s32 channel;

    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->owner->controllerPort;
    }
    if (Snapshot_CheckStatusPrompt(menu, channel, 1) != 0) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->dialogText, menu->player, menu->owner, 0);
        return 1;
    }
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, &g_pakChannelFallbackDialogText, menu->player, menu->owner, menu->dialogText);
    return 1;
}

/**
 * Marks the prompt accepted, checks the pak status for the menu's channel and opens the dialog in the player's camera message list, or in the shared list when there is no player.
 * @param menuContext unused menu context.
 * @param menu pak menu whose channel is checked.
 * @return always 1.
 * @behavior Accepts the prompt and opens the pak status dialog for the menu's channel, in the owning player's message list when there is one.
 */
s32 Pak_OpenPakStatusPrompt(void *menuContext, Shared_PakMenu *menu) {
    void *buffer;
    Player *player;
    s32 channel;
    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->owner->controllerPort;
    }
    g_pakMenuPromptAccepted = 1;
    if (Snapshot_CheckStatusPrompt(menu, channel, 1) != 0) {
        player = menu->player;
        if (player != NULL) {
            buffer = (char *)&((GameplayCamera *)player->camera)->messageList;
        } else {
            buffer = &g_matchEndingTeamWheelClose;
        }
        Menu_OpenDialog(buffer, menu->dialogText, menu->player, menu->owner, 0);
        return 1;
    }
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->dialogText, menu->player, menu->owner, 0);
    return 1;
}

/**
 * Cancels a pak action: in scan mode requests a recheck, otherwise reopens the action's dialog in the player's camera message list or the shared list.
 * @param entry unused menu entry.
 * @param action pak action record holding the player, controller and dialog list.
 * @return always 1.
 * @behavior Backs out of a pak action. A scan asks for a fresh check and any other action reopens its dialog.
 */
s32 Pak_CancelPakAction(s32 entry, PakCancelActionView *action) {
    void *dialogOwner;
    Player *actionOwner;
    g_pakPlayerMessagePending = 1;
    g_pakCancelStateWord = 0;
    if (g_pakUseScannedChannel != 0) {
        g_pakRecheckRequested = 1;
    } else {
        actionOwner = action->player;
        if (actionOwner != NULL) {
            dialogOwner = (char *)&((GameplayCamera *)actionOwner->camera)->messageList;
        } else {
            dialogOwner = &g_matchEndingTeamWheelClose;
        }
        Menu_OpenDialog(dialogOwner, (void *)action->dialogList, (void *)action->player, (void *)action->controller, 0);
    }
    return 1;
}

/**
 * Points a field's text at the primary status label when a profile load is active, otherwise at the secondary label.
 * @param field label field to update.
 * @return always zero.
 * @behavior Chooses the heading text for the dialog. A profile load shows the primary label and every other case shows the secondary one.
 */
s32 Pak_SelectPakLoadHeading(struct PakActionLabelView *field) {
    if (g_pakProfileLoadActive != 0) {
        field->text = g_pakStatusPrimaryLabel;
    } else {
        field->text = g_pakStatusSecondaryLabel;
    }
    return 0;
}

/**
 * Latches the prompt accepted flag once the pak on the menu's channel has changed and its status prompt succeeds.
 * @param record pak menu record.
 * @return the prompt accepted flag.
 * @behavior Accepts the prompt once the pak on the menu's channel has been swapped and its status check succeeds.
 */
s32 Pak_CheckPakActionChange(struct Shared_PakMenu *record) {
    if (g_frontendPakPromptAccepted == 0) {
        if (Pak_GetMenuChannel(record) != -1) {
            if (Control_PeekPakChange(Pak_GetMenuChannel(record)) != 0) {
                if (Snapshot_CheckStatusPrompt(record, Pak_GetMenuChannel(record), 0) != 0) {
                    g_frontendPakPromptAccepted = 1;
                }
            }
        }
    }
    return g_frontendPakPromptAccepted;
}

/**
 * Sets the resource load stage to 0 and clears the prompt accepted flag.
 * @behavior Picks the first pak operation stage and withdraws any prompt acceptance.
 */
void Pak_SelectPakOperationZero(void) {
    g_frontendResourceLoadStage = 0;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Sets the resource load stage to 1 and clears the prompt accepted flag.
 * @behavior Picks the second pak operation stage and withdraws any prompt acceptance.
 */
void Pak_SelectPakOperationOne(void) {
    g_frontendResourceLoadStage = 1;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Sets the resource load stage to 2 and clears the prompt accepted flag.
 * @behavior Picks the third pak operation stage and withdraws any prompt acceptance.
 */
void Pak_SelectPakOperationTwo(void) {
    g_frontendResourceLoadStage = 2;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Sets the resource load stage to 3 and clears the prompt accepted flag.
 * @behavior Picks the fourth pak operation stage and withdraws any prompt acceptance.
 */
void Pak_SelectPakOperationThree(void) {
    g_frontendResourceLoadStage = 3;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Sets the resource load stage to 4 and clears the prompt accepted flag.
 * @behavior Picks the fifth pak operation stage and withdraws any prompt acceptance.
 */
void Pak_SelectPakOperationFour(void) {
    g_frontendResourceLoadStage = 4;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Points a field's text at the first operation label for the current load stage, using stage 0 for any other stage.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the first line of the text that describes the current pak operation stage.
 */
s32 Pak_SelectPakOperationTextOne(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakOperationStateLabels[0][0][0];
            break;
        case 1:
            field->text = g_pakOperationStateLabels[1][0][0];
            break;
        case 2:
            field->text = g_pakOperationStateLabels[2][0][0];
            break;
        case 3:
            field->text = g_pakOperationStateLabels[3][0][0];
            break;
        case 4:
            field->text = g_pakOperationStateLabels[4][0][0];
            break;
    }
    return 0;
}

/* unit FRONTEND_SELECTPAKOPERATIONTEXTTWO.CPP */
/**
 * Points a field's text at the second operation label for the current load stage, using stage 0 for any other stage.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the second line of the text that describes the current pak operation stage.
 */
s32 Frontend_SelectPakOperationTextTwo(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakOperationStateLabels[0][1][0];
            break;
        case 1:
            field->text = g_pakOperationStateLabels[1][1][0];
            break;
        case 2:
            field->text = g_pakOperationStateLabels[2][1][0];
            break;
        case 3:
            field->text = g_pakOperationStateLabels[3][1][0];
            break;
        case 4:
            field->text = g_pakOperationStateLabels[4][1][0];
            break;
    }
    return 0;
}

/* unit FRONTEND_SELECTPAKOPERATIONTEXTTHREE.CPP */
/**
 * Points a field's text at the third operation label for the current load stage, using stage 0 for any other stage.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the third line of the text that describes the current pak operation stage.
 */
s32 Frontend_SelectPakOperationTextThree(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakOperationStateLabels[0][2][0];
            break;
        case 1:
            field->text = g_pakOperationStateLabels[1][2][0];
            break;
        case 2:
            field->text = g_pakOperationStateLabels[2][2][0];
            break;
        case 3:
            field->text = g_pakOperationStateLabels[3][2][0];
            break;
        case 4:
            field->text = g_pakOperationStateLabels[4][2][0];
            break;
    }
    return 0;
}

/* unit FRONTEND_SELECTPAKOPERATIONTEXTFOUR.CPP */
/**
 * Points a field's text at the fourth operation label for the current load stage, using stage 0 for any other stage.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the fourth line of the text that describes the current pak operation stage.
 */
s32 Frontend_SelectPakOperationTextFour(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakOperationStateLabels[0][3][0];
            break;
        case 1:
            field->text = g_pakOperationStateLabels[1][3][0];
            break;
        case 2:
            field->text = g_pakOperationStateLabels[2][3][0];
            break;
        case 3:
            field->text = g_pakOperationStateLabels[3][3][0];
            break;
        case 4:
            field->text = g_pakOperationStateLabels[4][3][0];
            break;
    }
    return 0;
}

/* unit FRONTEND_SELECTPAKOPERATIONTEXTFIVE.CPP */
/**
 * Points a field's text at the fifth operation label for the current load stage, using stage 0 for any other stage.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the fifth line of the text that describes the current pak operation stage.
 */
s32 Frontend_SelectPakOperationTextFive(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakOperationStateLabels[0][4][0];
            break;
        case 1:
            field->text = g_pakOperationStateLabels[1][4][0];
            break;
        case 2:
            field->text = g_pakOperationStateLabels[2][4][0];
            break;
        case 3:
            field->text = g_pakOperationStateLabels[3][4][0];
            break;
        case 4:
            field->text = g_pakOperationStateLabels[4][4][0];
            break;
    }
    return 0;
}

/* unit FRONTEND_SELECTPAKCONFIRMATIONLABEL.CPP */
/**
 * Points a field's text at the active confirmation label for stages 1 and 2 and at the default label otherwise.
 * @param field label field to update.
 * @return always zero.
 * @behavior Shows the confirmation label that fits the pak operation stage. Stages without a confirmation show the default label.
 */
s32 Frontend_SelectPakConfirmationLabel(struct PakActionLabelView *field) {
    u32 state = g_frontendResourceLoadStage;

    switch (state) {
        default:
        case 0:
            field->text = g_pakConfirmationDefaultLabel;
            break;
        case 3:
            field->text = g_pakConfirmationDefaultLabel;
            break;
        case 4:
            field->text = g_pakConfirmationDefaultLabel;
            break;
        case 1:
        case 2:
            field->text = g_pakConfirmationActiveLabel;
            break;
    }
    return 0;
}
