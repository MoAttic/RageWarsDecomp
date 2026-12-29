#include "Common/pak_preview_selection.h"

/* unit PAK.CPP */
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
#include "Menu/menu_event_handlers.h"
#include "Frontend/pak.h"
#include "Menu/Pak/snapshot.h"

/**
 * Picks the controller channel a pak menu acts on.
 * @behavior Returns g_introSelectedItem while g_pakUseScannedChannel is set, and otherwise the controller port of the menu's owner. Changes no state.
 * @param record pak menu record; its owner MUST be valid when no scanned channel is in use.
 * @return the controller channel.
 */
static inline s32 Pak_GetMenuChannel(struct MenuBuildState *record) {
    if (g_pakUseScannedChannel != 0) {
        return g_introSelectedItem;
    }
    return record->input->port;
}

/**
 * Checks the pak on the menu's channel and opens the dialog that follows from the result.
 * @behavior Calls Snapshot_CheckStatusPrompt quietly. A nonzero result sets g_pakMenuPromptAccepted and opens the menu's dialog text; zero opens g_pakChannelFallbackDialogText with the dialog text as its extra argument. Both open in the shared message list.
 * @param entry unused.
 * @param menu pak menu; its owner MUST be valid when no scanned channel is in use.
 * @return always 1.
 */
s32 Pak_OpenPakChannel(s32 entry, MenuBuildState *menu) {
    s32 channel;

    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->input->port;
    }
    if (Snapshot_CheckStatusPrompt(menu, channel, 1) != 0) {
        g_pakMenuPromptAccepted = 1;
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
        return 1;
    }
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakChannelFallbackDialogText, menu->player, menu->input, menu->extraArgument);
    return 1;
}

/**
 * Accepts the pak prompt and opens the menu's dialog for the pak on its channel.
 * @behavior Sets g_pakMenuPromptAccepted, then calls Snapshot_CheckStatusPrompt quietly. A nonzero result opens the dialog in the player's camera message list, or the shared list without a player; zero opens it in the shared list.
 * @param menuContext unused.
 * @param menu pak menu; its owner MUST be valid when no scanned channel is in use.
 * @return always 1.
 */
s32 Pak_OpenPakStatusPrompt(void *menuContext, MenuBuildState *menu) {
    void *buffer;
    Player *player;
    s32 channel;
    if (g_pakUseScannedChannel != 0) {
        channel = g_introSelectedItem;
    } else {
        channel = menu->input->port;
    }
    g_pakMenuPromptAccepted = 1;
    if (Snapshot_CheckStatusPrompt(menu, channel, 1) != 0) {
        player = menu->player;
        if (player != NULL) {
            buffer = (char *)&((GameplayCamera *)player->camera)->messageList;
        } else {
            buffer = &g_matchEndingTeamWheelClose;
        }
        Menu_OpenDialog(buffer, menu->extraArgument, menu->player, menu->input, 0);
        return 1;
    }
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
    return 1;
}

/**
 * Backs out of a pak action by requesting a new pak scan or reopening the action's dialog.
 * @behavior Sets g_pakPlayerMessagePending and clears g_pakCancelStateWord. In scanned-channel mode it sets g_pakRecheckRequested; otherwise it opens the dialog in the action's extraArgument, in the player's camera message list or the shared list without a player.
 * @param entry unused.
 * @param action pak action record giving the player, input and dialog definition.
 * @return always 1.
 */
s32 Pak_CancelPakAction(s32 entry, MenuBuildState *action) {
    void *dialogOwner;
    Player *actionOwner;
    g_pakPlayerMessagePending = 1;
    g_pakCancelStateWord = 0;
    if (g_pakUseScannedChannel != 0) {
        g_pakRecheckRequested = 1;
    } else {
        actionOwner = (Player *)action->player;
        if (actionOwner != NULL) {
            dialogOwner = (char *)&((GameplayCamera *)actionOwner->camera)->messageList;
        } else {
            dialogOwner = &g_matchEndingTeamWheelClose;
        }
        Menu_OpenDialog(dialogOwner, action->extraArgument, action->player, action->input, 0);
    }
    return 1;
}

/**
 * Chooses the heading text of a pak dialog.
 * @behavior Sets the field's text to g_pakStatusPrimaryLabel while g_pakProfileLoadActive is set, and to g_pakStatusSecondaryLabel otherwise.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Pak_SelectPakLoadHeading(struct MenuBuildEntry *field) {
    if (g_pakProfileLoadActive != 0) {
        field->text = g_pakStatusPrimaryLabel;
    } else {
        field->text = g_pakStatusSecondaryLabel;
    }
    return 0;
}

/**
 * Watches the menu's controller channel for a pak change and latches when the new pak raises a status problem.
 * @behavior While g_frontendPakPromptAccepted is clear and the channel is not -1, a pak change runs Snapshot_CheckStatusPrompt with prompts allowed, which may open a dialog. A nonzero result sets g_frontendPakPromptAccepted.
 * @param record pak menu; its owner MUST be valid when no scanned channel is in use.
 * @return the g_frontendPakPromptAccepted flag.
 */
s32 Pak_CheckPakActionChange(struct MenuBuildState *record) {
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
 * Selects pak operation stage 0 and re-arms the pak change prompt.
 * @behavior Writes 0 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.
 */
void Pak_SelectPakOperationZero(void) {
    g_frontendResourceLoadStage = 0;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Selects pak operation stage 1 and re-arms the pak change prompt.
 * @behavior Writes 1 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.
 */
void Pak_SelectPakOperationOne(void) {
    g_frontendResourceLoadStage = 1;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Selects pak operation stage 2 and re-arms the pak change prompt.
 * @behavior Writes 2 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.
 */
void Pak_SelectPakOperationTwo(void) {
    g_frontendResourceLoadStage = 2;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Selects pak operation stage 3 and re-arms the pak change prompt.
 * @behavior Writes 3 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.
 */
void Pak_SelectPakOperationThree(void) {
    g_frontendResourceLoadStage = 3;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Selects pak operation stage 4 and re-arms the pak change prompt.
 * @behavior Writes 4 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.
 */
void Pak_SelectPakOperationFour(void) {
    g_frontendResourceLoadStage = 4;
    g_frontendPakPromptAccepted = 0;
}

/**
 * Shows the first text line that describes the current pak operation stage.
 * @behavior Sets the field's text to the first label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Pak_SelectPakOperationTextOne(struct MenuBuildEntry *field) {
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
 * Shows the second text line that describes the current pak operation stage.
 * @behavior Sets the field's text to the second label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Frontend_SelectPakOperationTextTwo(struct MenuBuildEntry *field) {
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
 * Shows the third text line that describes the current pak operation stage.
 * @behavior Sets the field's text to the third label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Frontend_SelectPakOperationTextThree(struct MenuBuildEntry *field) {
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
 * Shows the fourth text line that describes the current pak operation stage.
 * @behavior Sets the field's text to the fourth label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Frontend_SelectPakOperationTextFour(struct MenuBuildEntry *field) {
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
 * Shows the fifth text line that describes the current pak operation stage.
 * @behavior Sets the field's text to the fifth label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Frontend_SelectPakOperationTextFive(struct MenuBuildEntry *field) {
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
 * Chooses the action label that fits the current pak operation stage.
 * @behavior Sets the field's text to g_pakConfirmationActiveLabel for stages 1 and 2 of g_frontendResourceLoadStage, and to g_pakConfirmationDefaultLabel for every other value.
 * @param field menu entry that receives the text.
 * @return always 0.
 */
s32 Frontend_SelectPakConfirmationLabel(struct MenuBuildEntry *field) {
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
