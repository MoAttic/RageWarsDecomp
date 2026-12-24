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

/* Closes the current pak menu prompt by its kind g_controllerPakPromptKind: kind 8 is refused (returns 0); kinds
   9 and 5 release the slot's controller through Control_ResetControllerPakDe and Control_SetProfileModeDe; kind 9 then either
   hands the channel back through Control_DisableControllerPakDe and reopens the player's menu 0x5EC (load menu
   without a pending save) or returns to the main menu g_gameSession; kind 5 hands the channel back and
   reopens menu g_worldSelectionMenu; kind 6 in the pak manager sets g_pakRecheckRequested; kinds 4 and 3 recheck the pak
   and show g_controllerPakReadyDialogResource_PakClosepromptbykind or g_controllerPakNotReadyDialogResource, or g_pakAlternateReadyDialogResource, and any other kind shows the menu's pending prompt
   (clearing the placeholder 1) in the player's message box. Returns 1. */

/* Value of menu->prompt while the pak ready dialog is still awaiting its confirmation (a marker, not a text pointer). */
#define PAK_PROMPT_PENDING ((char *)1)

struct GameSession;

/**
 * Handles the confirm answer of the pak profile or note delete prompt.
 * @param entry menu entry, not used.
 * @param menu prompt context.
 * @return one when the prompt is handled.
 * @behavior Checks the pak status for the chosen channel and either accepts the prompt at once or goes on to load the profile or delete the note.
 */
s32 Pak_ConfirmProfileOrDeleteNote(void *entry, MenuPakConfirmProfileOrDeleteNote *menu) {

    s32 ch;
    Player *player;
    PakStatusProfile *profile;
    s32 i;

    if (g_pakUseScannedChannel != 0) {
        ch = g_introSelectedItem;
    } else {
        ch = menu->slot->controllerPort;
    }
    if (Snapshot_CheckStatusPrompt(menu, ch, 0) != 0) {
        g_pakMenuPromptAccepted = 1;
        return 1;
    }
    if (g_pakProfileLoaded != 0) {
        player = Playerai_FindPlayerByController(&g_playerViewRenderContext, menu->slot);
        menu->player = player;
        profile = player->profile5D8B;
        profile->flags = g_controllerPakPreviewProfileFlags[0];
        profile->words[0] = g_pakControllerRecord.values[0];
        profile->words[1] = g_pakProfileSavedFirstWord[0];
        profile->words[2] = g_pakProfileSavedSecondWord[0];
        profile->words[3] = g_pakProfileSavedThirdWord[0];
        for (i = 0; i < 8; i++) {
            profile->name[i] = g_controllerPakPreviewProfileName[i];
        }
        Player_StartPlayerAnimation(player, g_pakPreviewNoteType);
        Menu_AllocateMenu(MESSAGE_LIST_OF(player->messages), menu, g_characterPreviewMenuRomResource);
        return 1;
    }
    if (Note_DeleteNote(ch, g_controllerPakOverwriteNoteIndex) == 0) {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteSucceededDialogResource, menu->player, menu->slot, menu->prompt);
    } else {
        Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->slot, menu->prompt);
    }
    return 1;
}

/**
 * Closes the active pak prompt according to its kind.
 * @param owner prompt owner.
 * @param menu prompt context.
 * @return one when the prompt closes, zero when it stays open.
 * @behavior Leaves kind 8 open. For the other kinds it resets the pak and continues a pending profile load or save.
 */
s32 Pak_ClosePromptByKind(void *owner, PakPromptContext *menu) {

    s32 ch;
    s32 status;
    s32 connected;

    if (g_controllerPakPromptKind == 8) {
        return 0;
    }
    if (g_controllerPakPromptKind == 9 || g_controllerPakPromptKind == 5) {
        Control_ResetControllerPak(menu->slot);
        Control_SetProfileMode(menu->slot, 1);
    }
    if (g_controllerPakPromptKind == 9) {
        if (g_pakProfileLoadActive != 0 && g_pakProfileLoadMode_de == 0 && g_pakProfileSavePending == 0) {
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->slot->controllerPort;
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
        ch = menu->slot->controllerPort;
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
        if ((status == 0 || connected != 0) && status != -2 && menu->prompt == PAK_PROMPT_PENDING) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakReadyDialogResource, menu->player, menu->slot, 0);
        } else {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_controllerPakNotReadyDialogResource, menu->player, menu->slot, 0);
        }
    } else if (g_controllerPakPromptKind == 3 && g_pakAlternatePromptEnabled != 0) {
        Note_ProbeStatus(ch);
        status = Note_GetStatus(ch);
        connected = Control_TakePakChange(ch);
        if ((status == 0 || connected != 0) && status != -2 && menu->prompt == PAK_PROMPT_PENDING) {
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakAlternateReadyDialogResource, menu->player, menu->slot, 0);
        }
    } else {
        if (menu->prompt == PAK_PROMPT_PENDING) {
            menu->prompt = 0;
        }
        if (menu->prompt != 0) {
            Menu_OpenDialog(menu->prompt != g_playerMenuDialogRomResource && menu->player != 0 ?
                              MESSAGE_LIST_OF(menu->player->camera) :&g_matchEndingTeamWheelClose,
                          menu->prompt, menu->player, menu->slot, ch);
        }
    }
    return 1;
}

/**
 * Confirms the operation that waits behind a pak prompt.
 * @param owner prompt owner.
 * @param menu prompt context.
 * @param arg extra argument of the operation.
 * @return one when handled.
 * @behavior Acts on the current load stage. It checks the pak, opens the follow up dialog when the check passes and otherwise probes the pak status again.
 */
s32 Pak_ConfirmPendingOperation(void *owner, PakPromptContext *menu, void *arg) {

    s32 ch;

    switch (g_frontendResourceLoadStage) {
        case 4:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->slot->controllerPort;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->prompt, menu->player, menu->slot, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_DeleteNote(ch, g_controllerPakSelectedNoteIndex) == 0) {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteSucceededDialogResource, menu->player, menu->slot, menu->prompt);
            } else {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->slot, menu->prompt);
            }
            break;
        case 3:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->slot->controllerPort;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->prompt, menu->player, menu->slot, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_DeleteNote(ch, g_controllerPakOverwriteNoteIndex) == 0) {
                Snapshot_SaveSnapshotAndClose(owner, (struct Shared_PakMenu *)menu, arg);
                return 1;
            }
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteDeleteFailedDialogResource, menu->player, menu->slot, menu->prompt);
            break;
        case 0:
            if (g_pakUseScannedChannel != 0) {
                ch = g_introSelectedItem;
            } else {
                ch = menu->slot->controllerPort;
            }
            if (Snapshot_CheckStatusPrompt(menu, ch, 1) != 0) {
                g_pakMenuPromptAccepted = 1;
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->prompt, menu->player, menu->slot, 0);
                break;
            }
            Note_ProbeStatus(ch);
            if (Note_RepairIdIfNeeded(ch) == 0) {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteIdRepairSucceededDialogResource, menu->player, menu->slot, menu->prompt);
            } else {
                Menu_OpenDialog(&g_matchEndingTeamWheelClose, g_pakNoteIdRepairFailedDialogResource, menu->player, menu->slot, menu->prompt);
            }
            break;
        case 1:
        case 2:
            if (g_pakUseScannedChannel != 0) {
                g_pakProbeRequested = 1;
            }
            Menu_OpenDialog(&g_matchEndingTeamWheelClose, menu->prompt, menu->player, menu->slot, 0);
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
