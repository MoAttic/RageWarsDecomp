#include "Menu/Option/menu_setselectedlevellabel_symbols.h"
#include "Common/rg.h"
#include "Menu/built_menu.h"
#include "types.h"

/**
 * Refreshes an option row that depends on an unlock.
 * @param label row to refresh.
 * @param optionMask flag bit of the option.
 * @param enabledText text shown when the option is on.
 * @param disabledText text shown when the option is off.
 * @return zero.
 * @behavior Makes the row selectable only when the option is unlocked and shows the text that matches the current flag.
 */
s32 Menu_UpdateUnlockedOptionLabel(struct MenuOptionLabel *label, s32 optionMask, s32 *enabledText, s32 *disabledText) {
    if (g_menuOptionAvailabilityFlags & optionMask) label->flags |= 0x01000000;
    else label->flags &= 0xFEFFFFFF;
    if (g_gameSettings.flags & optionMask) label->text = enabledText;
    else label->text = disabledText;
    return 0;
}

/* Toggles the bits optionMask names in the settings flag word g_gameSettings and returns 0. */
/**
 * Flips game option flag bits.
 * @param entry menu entry, not used.
 * @param optionMask bits to flip.
 * @return zero.
 * @behavior Toggles each bit of the mask in the game flags.
 */
s32 Menu_ToggleGameOptionBits(s32 entry, s32 optionMask) {
    s32 *flags = (s32 *)&g_gameSettings.flags;

    *flags ^= optionMask;
    return 0;
}

/**
 * Shows the name of the selected level.
 * @param label label to fill.
 * @return zero.
 * @behavior Sets the label to the name of the level at the selected index, and to the unlocked level label for an unknown index.
 */
s32 Menu_SetSelectedLevelLabel(SelectedLevelLabelItem *label) {
    switch (g_encodedSelectedLevelIndex) {
    default:
        label->value = &g_unlockedLevelResultLabel;
        break;
    case 0:
        label->value = &g_selectedLevelPortOfAdiaLabel;
        break;
    case 1:
        label->value = &g_selectedLevelRiverOfSoulsLabel;
        break;
    case 2:
        label->value = &g_selectedLevelDeathMarshesLabel;
        break;
    case 3:
        label->value = &g_selectedLevelLairOfTheBlindOnesLabel;
        break;
    case 4:
        label->value = &g_selectedLevelHiveOfTheMantidsLabel;
        break;
    case 5:
        label->value = &g_selectedLevelPrimagensLightshipLabel;
        break;
    case 6:
        label->value = &g_selectedLevelBlindBossLabel;
        break;
    case 7:
        label->value = &g_selectedLevelQueenBossLabel;
        break;
    case 8:
        label->value = &g_selectedLevelMotherBossLabel;
        break;
    case 9:
        label->value = &g_selectedLevelPrimagenBossLabel;
        break;
    case 10:
        label->value = &g_selectedLevelCreditsLabel;
        break;
    }
    return 0;
}

#if defined(VERSION_EU_X)
/**
 * Picks the label of option row 2..9 from its on/off flag (the eu-x twin of Items_SelectOptionRowLabel, without the
 * language table).
 * @param row Option row whose id selects the toggle and that receives the label text.
 * @return Always 0.
 */
/**
 * Refreshes the label of an option toggle row.
 * @param row option row.
 * @return zero.
 * @behavior Sets the row text to the enabled or disabled label of the toggle that the row id names.
 */
s32 Menu_UpdateOptionToggleLabel(struct MenuBuildEntry *row) {
    switch (row->index) {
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
