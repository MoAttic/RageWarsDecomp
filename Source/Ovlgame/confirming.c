#include "Common/pakqueuestate.h"
#include "Menu/Misc/cmenuprofile_activatefirstconfirmingplayer.h"
#include "Common/rg.h"
#include "Menu/player_settings_text.h"
#include "Control/control.h"
#include "Menu/built_menu.h"
#include "Common/shared_gameslot.h"

#if defined(VERSION_EU)
unsigned int g_confirmationDialogCallbackAddressWordsEu[1] = {
    0x00000000,
};
#endif

#if defined(VERSION_US_REV1)
/* Selects a field's text according to its type and option byte. */


/**
 * Selects a toggle row's enabled or disabled weapon text from the matching menu toggle.
 * @param row Toggle row view whose text pointer is set from its row index.
 * @return Always 0.
 * @behavior A weapon toggle row shows its enabled or disabled text by the setting of the menu toggle.
 */
s32 Confirming_SelectToggleRowText(struct MenuBuildEntry *row) {
    s32 optionType;

    optionType = row->index;
    switch (optionType) {
    case 2:
    default:
        if (g_gameSettings.menuToggles[0] != 0) {
            row->table = &g_menuToggleChargeDartRifleEnabledText;
        } else {
            row->table = &g_menuToggleChargeDartRifleDisabledText;
        }
        break;
    case 3:
        if (g_gameSettings.menuToggles[1] != 0) {
            row->table = &g_menuToggleFirestormEnabledText;
        } else {
            row->table = &g_menuToggleFirestormDisabledText;
        }
        break;
    case 4:
        if (g_gameSettings.menuToggles[2] != 0) {
            row->table = &g_menuToggleAssaultRifleEnabledText;
        } else {
            row->table = &g_menuToggleAssaultRifleDisabledText;
        }
        break;
    case 5:
        if (g_gameSettings.menuToggles[3] != 0) {
            row->table = &g_menuTogglePlasmaRifleEnabledText;
        } else {
            row->table = &g_menuTogglePlasmaRifleDisabledText;
        }
        break;
    case 6:
        if (g_gameSettings.menuToggles[4] != 0) {
            row->table = &g_menuToggleCerebralBoreEnabledText;
        } else {
            row->table = &g_menuToggleCerebralBoreDisabledText;
        }
        break;
    case 7:
        if (g_gameSettings.menuToggles[5] != 0) {
            row->table = &g_menuToggleGrenadeLauncherEnabledText;
        } else {
            row->table = &g_menuToggleGrenadeLauncherDisabledText;
        }
        break;
    case 8:
        if (g_gameSettings.menuToggles[6] != 0) {
            row->table = &g_menuToggleScorpionLauncherEnabledText;
        } else {
            row->table = &g_menuToggleScorpionLauncherDisabledText;
        }
        break;
    case 9:
        if (g_gameSettings.menuToggles[8] != 0) {
            row->table = &g_menuToggleTorpedoLauncherEnabledText;
        } else {
            row->table = &g_menuToggleTorpedoLauncherDisabledText;
        }
        break;
    }
    return 0;
}
#endif

/* note: Clears eight status bytes and selects the first available profile. */
void SoundElement_DisableMusicGainOverride(void);
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile);

/**
 * Clears the eight confirmed flags and records the first controller whose A button is pressed.
 * @param menuOwner Controller selection view that receives the selected controller profile.
 * @behavior All players start unconfirmed and the first controller that presses A becomes the confirming one.
 */
void Confirming_SelectConfirmingController(struct MenuBuildEntry *menuOwner) {
    Shared_PlayerSettingsRecord *settings;
    Shared_PlayerSettingsRecord *step;
    struct ControllerProfile *profile;
    s32 i;

    i = 7;
    step = (Shared_PlayerSettingsRecord *)&g_gameSettings + 7;
    for (; i >= 0; i--) {
        ((Shared_Game *)step)->playerSettings[0].enabled = 0;
        step--;
    }
    i = 0;
    settings = (Shared_PlayerSettingsRecord *)&g_playerPartnerNameFallback;
    for (; i < 4; i++) {
        profile = &g_controllerProfiles[i];
        if (Control_IsAButtonPressed(profile) != 0) {
            settings->enabled = 1;
            settings->slot = i;
            menuOwner->extra = (u8 *)profile;
            break;
        }
    }
    SoundElement_DisableMusicGainOverride();
}

/**
 * Enables or disables the controller pak of the menu widget's controller port.
 * @param menuStorage Profile menu context whose widget holds the controller port.
 * @param enabled Nonzero to enable the pak, zero to disable it.
 * @behavior The pak of the widget's port is switched on or off.
 */
void Confirming_SetMenuControllerPakEnabled(void *menuStorage, s32 enabled) {
    s32 val;
    PlayerProfileMenuContext *menu = menuStorage;

    val = menu->widget->controllerPort;
    if (enabled != 0) {
        Control_EnableControllerPak(val);
    } else {
        Control_DisableControllerPak(val);
    }
}


/**
 * Initializes the match counters from the match setup, with a default time limit when none is given.
 * @param duration Match length scaled into the time limit.
 * @param mode Match mode stored in the counters.
 * @param option Frag tag flag.
 * @param teams Team setting.
 * @param last Capture the flag flag.
 * @behavior The match counters start for a new match with its mode, teams and flags, and a default time limit when none is given.
 */
void Confirming_InitMatchCounters(f32 duration, s32 mode, s32 option, s32 teams, s32 last) {
    s32 i;
    CGameStatus *state = &g_gameSettings.counters;
    CGameStatus *result;
    state->m_bFragTagOn = option;
    state->teams = teams;
    state->m_CTFPlayerWithFlag = 0;
    state->timeLimit = duration * g_confirmationDialogTimeScale;
    state->mask = 0xA00;
    state->mode = mode;
    state->elapsed = 0;
    state->m_bCTFOn = last;
    for (i = 0; i < 5; i++) {
        state->scores[i] = 0;
        state->counts[i] = 0;
    }
    result = &g_gameSettings.counters;
    result->round = 0;
    result->state = 0;
    if (result->timeLimit == 0.0f) {
        result->timeLimit = g_confirmationDialogDefaultTimeLimit;
    }
}
