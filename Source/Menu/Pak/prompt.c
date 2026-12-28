#include "Common/gameplay_camera.h"
#include "Common/packed_callback_symbols.h"
#include "Common/pakqueuestate.h"
#include "Common/player_message_menu.h"
#include "Menu/pak_profile_prompt_views.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
#include "Menu/Pak/prompt.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Menu/pak_load.h"
#include "Ovlgame/scene_dispatchandrecyclequeuedtriggers.h"
#include "Menu/menu.h"
#include "Ovlgame/match.h"
#include "Common/pak_preview_selection.h"
#include "types.h"
#include "Menu/Pak/note.h"
#include "Menu/snapshot_savecontrollerrecord.h"
#include "Menu/Pak/profile.h"
#include "Menu/menu_address_symbols.h"
#include "Menu/Pak/prompt.h"
#include "Control/control.h"

/* Value of menu->extraArgument while the pak ready dialog is still awaiting its confirmation (a marker, not a text pointer). */
#define PAK_PROMPT_PENDING ((struct MenuBuildDefinition *)1)

struct GameSession;

/**
 * Confirm handler that either applies the loaded profile to the player or deletes the note picked for overwrite.
 * @param entry Menu entry; not used.
 * @param menu Prompt context; slot MUST be valid, and player and prompt are used when deleting.
 * @return Always 1.
 * @behavior Checks the pak first and stops with g_pakMenuPromptAccepted set on a problem. With g_pakProfileLoaded
 * set it finds the controller's player, stores it in menu->player, copies the profile globals into the player's
 * profile, starts the preview animation and opens the character preview menu. Otherwise it deletes
 * g_controllerPakOverwriteNoteIndex and opens the result dialog.
 * @hazard The player found for the controller is dereferenced without a null check.
 */
s32 Pak_ConfirmProfileOrDeleteNote(void *entry, MenuBuildState *menu) {

    s32 ch;
    Player *player;
    AiProfile *profile;
    s32 i;

    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->input->port;
    }
    if (Snapshot_CheckStatusPrompt(menu, ch, 0) != 0) {
        g_pakMenuPromptAccepted = 1;
        return 1;
    }
    if (g_pakProfileLoaded != 0) {
        player = Playerai_FindPlayerByController(&g_playerViewRenderContext, menu->input);
        menu->player = player;
        profile = player->profile5D8B;
        profile->character = g_controllerPakPreviewProfileFlags[0];
        profile->roundTotals[0] = g_pakControllerRecord.values[0];
        profile->roundTotals[1] = g_pakProfileSavedFirstWord[0];
        profile->roundTotals[2] = g_pakProfileSavedSecondWord[0];
        profile->roundTotals[3] = g_pakProfileSavedThirdWord[0];
        for (i = 0; i < 8; i++) {
            profile->name[i] = g_controllerPakPreviewProfileName[i];
        }
        Player_StartPlayerAnimation(player, g_pakPreviewNoteType);
        Menu_AllocateMenu(MESSAGE_LIST_OF(player->messages), menu, g_characterPreviewMenuRomResource);
        return 1;
    }
    if (Note_DeleteNote(ch, g_controllerPakOverwriteNoteIndex) == 0) {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteSucceededDialogResource, menu->player, menu->input, menu->extraArgument);
    } else {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->input, menu->extraArgument);
    }
    return 1;
}

/**
 * Dismisses the active pak prompt and continues whatever its kind (g_controllerPakPromptKind) was waiting on.
 * @param owner Menu entry; not used.
 * @param menu Prompt context; slot MUST be valid, and prompt is the follow-up dialog, null, or the value 1 meaning
 * pending.
 * @return 0 for kind 8, which stays open, otherwise 1.
 * @behavior Kinds 9 and 5 reset the pak and set profile mode 1; kind 9 then disables the pak and sets the scene
 * selection, or restarts the match. Kind 5 disables the pak and selects a scene, kind 6 in scan mode requests a
 * recheck. Kinds 4 (snapshot load) and 3 (alternate prompt enabled) re-probe and open a dialog; all others open the
 * follow-up dialog, if any.
 * @note Kind 3 opens nothing when its pak condition fails.
 */
s32 Pak_ClosePromptByKind(void *owner, MenuBuildState *menu) {

    s32 ch;
    s32 status;
    s32 connected;

    if (g_controllerPakPromptKind == 8) {
        return 0;
    }
    if (g_controllerPakPromptKind == 9 || g_controllerPakPromptKind == 5) {
        Control_ResetControllerPak(menu->input);
        Control_SetProfileMode(menu->input, 1);
    }
    if (g_controllerPakPromptKind == 9) {
        if (g_pakProfileLoadActive != 0 && g_pakProfileLoadMode_de == 0 && g_pakProfileSavePending == 0) {
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->input->port;
            }
            Control_DisableControllerPak(ch);
            Scene_SetSelection(&g_world, menu->player->model, 2);
            return 1;
        }
        Match_ResetGameClockAndSelectSpawn(&g_gameSession);
        return 1;
    }
    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->input->port;
    }
    if (g_controllerPakPromptKind == 5) {
        Control_DisableControllerPak(ch);
        Scene_SetSelection(&g_world, g_world.selectionValues[3], 2);
    }
    if (g_pakUseScannedChannel != 0 && g_controllerPakPromptKind == 6) {
        g_pakRecheckRequested = 1;
    }
    if (g_controllerPakPromptKind == 4 && g_pakProfileLoadActive != 0 && g_pakProfileLoadMode_de == 0) {
        Note_ProbeStatus(ch);
        status = Note_GetStatus(ch);
        connected = Control_TakePakChange(ch);
        if ((status == 0 || connected != 0) && status != -2 && menu->extraArgument == PAK_PROMPT_PENDING) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakReadyDialogResource, menu->player, menu->input, 0);
        } else {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakNotReadyDialogResource, menu->player, menu->input, 0);
        }
    } else if (g_controllerPakPromptKind == 3 && g_pakAlternatePromptEnabled != 0) {
        Note_ProbeStatus(ch);
        status = Note_GetStatus(ch);
        connected = Control_TakePakChange(ch);
        if ((status == 0 || connected != 0) && status != -2 && menu->extraArgument == PAK_PROMPT_PENDING) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakAlternateReadyDialogResource, menu->player, menu->input, 0);
        }
    } else {
        if (menu->extraArgument == PAK_PROMPT_PENDING) {
            menu->extraArgument = 0;
        }
        if (menu->extraArgument != 0) {
            Menu_OpenDialog(menu->extraArgument != g_playerMenuDialogRomResource && menu->player != 0 ?
                              MESSAGE_LIST_OF(menu->player->camera) :&g_matchEndingTeamWheelClose,
                          menu->extraArgument, menu->player, menu->input, (void *)ch);
        }
    }
    return 1;
}

/**
 * Carries out the confirmed pak operation selected by g_frontendResourceLoadStage.
 * @param owner Menu entry, forwarded to the snapshot save.
 * @param menu Prompt context; slot, player and prompt MUST be valid.
 * @param arg Event value, forwarded to the snapshot save.
 * @return Always 1.
 * @behavior Stage 0 repairs the pak ID area, 4 deletes the selected note, 3 deletes the overwrite note and then
 * saves the snapshot, each after a quiet status check that reopens menu->extraArgument on failure; results open success or
 * failure dialogs. Stages 1 and 2 request a probe in scan mode and reopen menu->extraArgument. Other stages do nothing.
 */
s32 Pak_ConfirmPendingOperation(void *owner, MenuBuildState *menu, void *arg) {

    s32 ch;

    switch (g_frontendResourceLoadStage) {
        case 4:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->input->port;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_DeleteNote(ch, g_controllerPakSelectedNoteIndex) == 0) {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteSucceededDialogResource, menu->player, menu->input, menu->extraArgument);
            } else {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->input, menu->extraArgument);
            }
            break;
        case 3:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->input->port;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_DeleteNote(ch, g_controllerPakOverwriteNoteIndex) == 0) {
                Snapshot_SaveSnapshotAndClose(owner, menu, arg);
                return 1;
            }
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->input, menu->extraArgument);
            break;
        case 0:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->input->port;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_RepairIdIfNeeded(ch) == 0) {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteIdRepairSucceededDialogResource, menu->player, menu->input, menu->extraArgument);
            } else {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteIdRepairFailedDialogResource, menu->player, menu->input, menu->extraArgument);
            }
            break;
        case 1:
        case 2:
            if (g_pakUseScannedChannel != 0) {
                g_pakProbeRequested = 1;
            }
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->extraArgument, menu->player, menu->input, 0);
            break;
    }
    return 1;
}
#undef PAK_PROMPT_PENDING

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char s_fourDigitDecimalFormat[5] =
    "%04d";
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char g_pakDigitDotFormat[5] =
    "%1d.";
#endif

#if defined(VERSION_EU_X)
/* bytes live in the preceding array */
#endif

#if defined(VERSION_EU)
/* bytes live in the preceding array */
#endif
