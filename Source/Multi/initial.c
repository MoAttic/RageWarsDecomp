#include "Menu/Misc/cmenuprofile_opentimedplayerdialog.h"
#include "Multi/multi_address_symbols.h"
#include "Multi/initial.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Common/packed_callback_symbols.h"
#include "Menu/player_settings_text.h"
#include "Common/pakqueuestate.h"
#include "Control/control.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/Audio/T2SoundElement.h"

struct ParamsPakAllocateMenu;
struct Dialog;

void Timer_ClearTimerFlag(void);

#include "Common/game_session.h"
#include "Multi/initial_layouts.h"

/**
 * Flips the multiplayer rule that belongs to a menu row.
 * @param optionValue Row record whose first word names the rule row.
 * @return Always 0.
 * @behavior Choosing a rule row switches its on or off rule byte in the game settings.
 */
s32 Initial_ToggleMenuRowOption(s32 *optionValue) {
    Shared_Game *base;

    switch (optionValue[0]) {
        case 2:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[5] ^= 1;
            break;
        case 3:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[6] ^= 1;
            break;
        case 4:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[7] ^= 1;
            break;
        case 5:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[8] ^= 1;
            break;
        case 6:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[9] ^= 1;
            break;
        case 7:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[10] ^= 1;
            break;
        case 8:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[11] ^= 1;
            break;
        case 9:
            base = &g_gameSettings;
            base->multiplayerRuleBytes[13] ^= 1;
            break;
    }
    return 0;
}

/**
 * Forwards menuOwner through and menuContext as the first parameter, adding the g_matchSetupMenuResource_Initial record.
 * @behavior The match setup menu opens.
 * @param owner Unused owner.
 * @param menuOwner Message list that owns the menu.
 * @param menuContext Menu to allocate.
 * @return Always 1.
 */
s32 Initial_OpenMatchSetupMenu(void *owner, void *menuOwner, void *menuContext) {
    Menu_AllocateMenu(menuContext, menuOwner, &g_matchSetupMenuResource);
    return 1;
}

/**
 * Enables the controller pak of the menu owner's port and probes it.
 * @param menu Pak menu whose owner names the port.
 * @behavior The pak of the owner's port is switched on and its status is read.
 */
void Initial_ProbeMenuControllerPak(struct Shared_PakMenu *menu)
{
    s32 kind = menu->owner->controllerPort;

    Control_EnableControllerPak(kind);
    Note_ProbeStatus(kind);
}

/**
 * Enables the Controller Pak of the dialog port.
 * @behavior MUST enable the pak of the port named by the menu input profile and MUST clear the pending pak message.
 * @param menu controller pak dialog menu; its input MUST NOT be null
 */
void Initial_EnableMenuControllerPak(void *menu) {
    ControllerPakDialogContext *item = menu;

    Control_EnableControllerPak(((struct PakMenuSlot *)item->menu.input)->controllerPort);
    g_pakPlayerMessagePending = 0;
}

struct List;

/**
 * Enables the pak and opens the pak enabled dialog for the player.
 * @behavior MUST enable the pak of the input port and MUST open the dialog for the menu player with that input.
 * @param owner unused
 * @param dialog menu holding the player index and input profile
 * @return Always 1.
 */
s32 Initial_OpenDialogWithControllerPak(void *owner, ControllerPakDialogContext *dialog) {
    Control_EnableControllerPak(((struct PakMenuSlot *)dialog->menu.input)->controllerPort);
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, &g_controllerPakEnabledDialogResource, dialog->menu.player, (s32) dialog->menu.input, 0);
    return 1;
}

/**
 * Clears the pak message timer flag and opens the pak ready dialog.
 * @param owner Menu owner, unused.
 * @param dialog Dialog context with the player and controller.
 * @return Always 1.
 * @behavior The pending pak message is cleared and the pak ready dialog opens for the player.
 */
s32 Initial_OpenDialogAfterTimerReset(void *owner, Arg1Struct *dialog) {
    Timer_ClearTimerFlag();
    Menu_OpenDialog(&g_matchEndingTeamWheelClose, &g_controllerPakReadyDialogResource, dialog->player, dialog->controller, 0);
    return 1;
}

/**
 * Clears the g_gameSession record and g_initialMatchStartPending, then re-registers the target through Control_DisableControllerPakDe.
 * @param owner Menu owner, not used.
 * @param dialog Menu whose input controller names the port to switch off.
 * @return Always 1.
 * @behavior The session is asked to change state, the pending match start is cleared and the pak of the dialog's port is switched off.
 */
s32 Initial_RequestTransitionWithPakDisabled(void *owner, MenuBuildState *dialog) {
    SetN64_SetTransitionTarget(&g_gameSession, 8);
    g_initialMatchStartPending = 0;
    Control_DisableControllerPak(dialog->input->port);
    return 1;
}

#if defined(VERSION_US)
/* The 120.0f Initial_ResetPlayerGameOverTimer stores into g_gameSettings.counters.m_GameOverTimer. */

/* 12 stale bytes between the timer and the item alpha scales: no instruction reads them. */

/* Alpha multipliers of Multi_DrawPlayerItemAvailability (ITEM.CPP) */


/* 4 stale bytes after the alpha scales, read by nothing. */

#endif

/* Starts a match from the menu: clears byte 0x1D and sets byte 0x1E of g_gameSettings, clears the active byte 0x78 of its eight 150-byte status records, then gives the menu at 0x20 the first of the four 0x224-byte controller profiles of g_controllerProfiles that Control_IsAButtonPressed_Character reports active, marking the settings g_playerPartnerNameFallback at 0x78 and recording its index in g_gameSettings.defaults.slot, before calling SoundElement_DisableMusicGainOverride, resetting g_gameSession through Match_StartMatchTransition_Initial and setting g_initialMatchStartPending. */


/* Sets the option bytes at 0x1D and 0x1E of g_gameSettings to 1 and 4, clears the first byte of each
   of the eight 150-byte player records at 0x148, then calls Menu_AllocateMenu with the third argument,
   the second and the resource g_localPlayerSetupMenuResource, and returns one. */


struct ParamsPakAllocateMenu;
struct Dialog;

/* Calls Menu_AllocateMenu with the third argument, the second argument and the resource g_initialDialogBottomRowResource,
   and returns one. */

/* Calls Menu_AllocateMenu with the third argument, the second argument and the resource g_initialDialogTopRowResource,
   and returns one. */

/* Calls Menu_AllocateMenu with the third argument, the second argument and the resource g_initialDialogMiddleRowResource,
   and returns one. */

/* Restarts sound: calls SoundElement_StopAudioExceptKey with -1, records what SoundElement_GetMusicPlaybackEnabled returns in g_menuSavedAudioSelection,
   passes g_menuMusicPreviewSelection to SoundElement_SetMusicPlaybackEnabled, calls SoundElement_SetVoiceMixValue with 1, clears g_musicPreviewMenuActive, calls
   Control_ClearMenuControlFlag and then Menu_AllocateMenu with the third argument, the second and g_musicPreviewMenuResource_PakOpenmusicpreviewmenu.
   Returns one. */

/* Calls Menu_AllocateMenu with the third argument, the second argument and the resource g_initialOpenDialogMenuResource,
   and returns one. */

/**
 * Starts a match with the first controller that presses A.
 * @behavior MUST set a non local game with all eight players disabled and MUST start the match transition. When a controller presses A it MUST record its slot and input and mark the fallback player record. Restores the music gain.
 * @param owner unused
 * @param menu menu that receives the chosen input profile
 */
void Initial_SelectInitialController(void *owner, struct MenuBuildState *menu) {
    Shared_Game *globals;
    struct Part *settings;
    struct ControllerProfile *profile;
    s32 i;

    globals = &g_gameSettings;
    globals->local = 0;
    globals->mode1E = 1;
    for (i = 7; i >= 0; i--) {
        globals->playerSettings[i].enabled = 0;
    }
    i = 0;
    settings = (struct Part *)&g_playerPartnerNameFallback;
    for (; i < 4; i++) {
        profile = &g_controllerProfiles[i];
        if (Control_IsAButtonPressed(profile) != 0) {
            settings->profile.loadFlagFirst = 1;
            g_gameSettings.defaults.slot = i;
            menu->input = profile;
            break;
        }
    }
    SoundElement_DisableMusicGainOverride();
    Match_StartMatchTransition(&g_gameSession, -1);
    g_initialMatchStartPending = 1;
}

/**
 * Offers or greys out multiplayer by the number of connected controllers.
 * @behavior With fewer than two controllers it MUST clear bit 24 of the third entry flags and MUST move a cursor on entry 2 to entry 1. Otherwise it MUST set the bit.
 * @param owner unused
 * @param item menu with at least three entries
 * @return Always 0.
 */
s32 Initial_UpdateMultiplayerAvailability(void *owner, MultiplayerAvailabilityItem *item) {
    if (Control_CountConnectedControllers() < 2) {
        item->menu.entries[2].flags &= 0xFEFFFFFF;
        if (item->menu.selected == 2) {
            item->menu.selected = 1;
        }
    } else {
        item->menu.entries[2].flags |= 0x01000000;
    }
    return 0;
}

/**
 * Opens the local player setup menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The game becomes a local game with all players disabled, and the local player setup menu opens.
 */
s32 Initial_OpenLocalPlayerSetup(void *first, void *second, void *third) {
    Shared_Game *options = &g_gameSettings;
    s32 i;

    options->local = 1;
    options->mode1E = 4;
    for (i = 0; i < 8; i++) {
        options->playerSettings[i].enabled = 0;
    }
    Menu_AllocateMenu(third, second, g_localPlayerSetupMenuResource);
    return 1;
}

/**
 * Opens the bottom row dialog menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The bottom row dialog menu opens.
 */
s32 Initial_OpenDialogBottomRow(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogBottomRowResource);
    return 1;
}

/**
 * Opens the top row dialog menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The top row dialog menu opens.
 */
s32 Initial_OpenDialogTopRow(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogTopRowResource);
    return 1;
}

/**
 * Opens the middle row dialog menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The middle row dialog menu opens.
 */
s32 Initial_OpenDialogMiddleRow(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogMiddleRowResource);
    return 1;
}

/**
 * Opens the music preview menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The current audio stops, the music setting is saved and switched to the preview choice, and the preview menu opens.
 */
s32 Initial_OpenTrackPreviewMenu(void *first, void *second, void *third) {
    SoundElement_StopAudioExceptKey(-1);
    g_menuSavedAudioSelection = SoundElement_GetMusicPlaybackEnabled();
    SoundElement_SetMusicPlaybackEnabled(g_menuMusicPreviewSelection);
    SoundElement_SetVoiceMixValue(1);
    g_musicPreviewMenuActive = 0;
    Control_ClearMenuControlFlag();
    Menu_AllocateMenu(third, second, g_musicPreviewMenuResource);
    return 1;
}

/**
 * Placeholder that reports success by returning one.
 * @return Always 1.
 * @behavior The caller is told the step succeeded.
 */
s32 Initial_ReturnSuccess(void) {
    return 1;
}

/**
 * Asks the session to change state.
 * @return Always 1.
 * @behavior The session is asked to move to its transition target.
 */
s32 Initial_RequestSessionTransition(void) {
    SetN64_SetTransitionTarget(&g_gameSession, 8);
    return 1;
}

/**
 * Opens the first dialog menu.
 * @param first Unused menu argument.
 * @param second Menu owner passed to the menu.
 * @param third Menu context passed to the menu.
 * @return Always 1.
 * @behavior The first dialog menu opens.
 */
s32 Initial_OpenInitialDialog(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialOpenDialogMenuResource);
    return 1;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)



/**
 * Restarts the game over timer.
 * @behavior MUST set the game over timer to 120 and MUST clear bit 26 of the second entry flags.
 * @param holder game over menu with at least two entries
 */
void Initial_ResetPlayerGameOverTimer(HolderMultiResetPlayerGameOverTimer *holder) {
    g_gameSettings.counters.m_GameOverTimer = 120.0f;
    holder->menu.entries[1].flags &= 0xFBFFFFFF;
}
#endif

#if !(defined(VERSION_US))

#endif

/* Retained data for this translation unit. */
#if defined(VERSION_US)
const float k_InitialGameOverTimer = 120.0f;
#endif
#if defined(VERSION_US)
const unsigned int k_initialStaleWordsBefore[3] = {
    0x04000000, 0x16524158, 0x5F50555F,
};
#endif
#if defined(VERSION_US)
const float g_playerItemAlphaScale[2] = { 255.0f, 255.0f };
#endif
#if defined(VERSION_US)
const float g_playerItemDisabledAlphaScale = 255.0f;
#endif
#if defined(VERSION_US)
const unsigned int k_initialStaleTagAfter[1] = {
    0x65717552,
};
#endif
#if !(defined(VERSION_US))
const float k_ItemEncodedWords[3] = {
    255.0f, 255.0f, 255.0f,
};
#endif
#if defined(VERSION_DE)
unsigned int g_MultiEncodedWords[3] = {
    0x437F0000, 0x437F0000, 0x00000001,
};
#endif
#if defined(VERSION_EU_X)
unsigned int k_itemFragment[1] = {
    0x00007530,
};
#endif
#if defined(VERSION_EU)
unsigned int k_itemFragment[1] = {
    0xE9F71877,
};
#endif
#if defined(VERSION_DE)
unsigned int k_itemFragment[1] = {
    0x73000000,
};
#endif
