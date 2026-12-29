#include "Menu/Option/menu_setselectedlevellabel_symbols.h"
#include "Common/rg.h"
#include "Menu/built_menu.h"
#include "types.h"
#include "Menu/option.h"

/**
 * Refreshes the label of an option that has to be unlocked before it can be chosen.
 * @param label Row to refresh; MUST NOT be null.
 * @param optionMask Flag bits of the option.
 * @param enabledText Text shown when the option flag is on.
 * @param disabledText Text shown when the option flag is off.
 * @return 0.
 * @behavior Sets row flag 0x01000000 if g_menuOptionAvailabilityFlags has a mask bit and clears it otherwise, then
 * picks the text from the mask bits of g_gameSettings.flags.
 */
s32 Menu_UpdateUnlockedOptionLabel(struct MenuBuildEntry *label, s32 optionMask, s32 *enabledText, s32 *disabledText) {
    if (g_menuOptionAvailabilityFlags & optionMask) label->flags |= 0x01000000;
    else label->flags &= 0xFEFFFFFF;
    if (g_gameSettings.flags & optionMask) label->table = enabledText;
    else label->table = disabledText;
    return 0;
}

/* Toggles the bits optionMask names in the settings flag word g_gameSettings and returns 0. */
/**
 * Flips bits of the game option flags.
 * @param entry Not read.
 * @param optionMask Bits to flip.
 * @return 0.
 * @behavior XORs the mask into g_gameSettings.flags.
 */
s32 Menu_ToggleGameOptionBits(s32 entry, s32 optionMask) {
    s32 *flags = (s32 *)&g_gameSettings.flags;

    *flags ^= optionMask;
    return 0;
}

/**
 * Sets a label to the name of the currently selected level.
 * @param label Label to fill; MUST NOT be null.
 * @return 0.
 * @behavior Stores in the label the name for g_encodedSelectedLevelIndex 0 to 10 (the levels, bosses and credits),
 * and g_unlockedLevelResultLabel for any other value.
 */
s32 Menu_SetSelectedLevelLabel(MenuBuildEntry *label) {
    switch (g_encodedSelectedLevelIndex) {
    default:
        label->strings = (u8 **)&g_unlockedLevelResultLabel;
        break;
    case 0:
        label->strings = &g_selectedLevelPortOfAdiaLabel;
        break;
    case 1:
        label->strings = &g_selectedLevelRiverOfSoulsLabel;
        break;
    case 2:
        label->strings = &g_selectedLevelDeathMarshesLabel;
        break;
    case 3:
        label->strings = &g_selectedLevelLairOfTheBlindOnesLabel;
        break;
    case 4:
        label->strings = &g_selectedLevelHiveOfTheMantidsLabel;
        break;
    case 5:
        label->strings = &g_selectedLevelPrimagensLightshipLabel;
        break;
    case 6:
        label->strings = &g_selectedLevelBlindBossLabel;
        break;
    case 7:
        label->strings = &g_selectedLevelQueenBossLabel;
        break;
    case 8:
        label->strings = &g_selectedLevelMotherBossLabel;
        break;
    case 9:
        label->strings = &g_selectedLevelPrimagenBossLabel;
        break;
    case 10:
        label->strings = &g_selectedLevelCreditsLabel;
        break;
    }
    return 0;
}

#if defined(VERSION_EU_X)
/**
 * Refreshes the text of a weapon toggle row from its setting.
 * @param row Entry whose index (2 to 9) names the toggle; MUST NOT be null.
 * @return 0.
 * @behavior Sets row->table to the enabled or disabled text of g_gameSettings.multiWeapon 1 to 7 for indices 2 to
 * 8, or toggle 8 for index 9. Any other index is treated as 2.
 */
s32 Menu_UpdateOptionToggleLabel(struct MenuBuildEntry *row) {
    switch (row->index) {
    case 2:
    default:
        if (g_gameSettings.multiWeapon[1] != 0) {
            row->table = &g_menuToggleChargeDartRifleEnabledText;
        } else {
            row->table = &g_menuToggleChargeDartRifleDisabledText;
        }
        break;
    case 3:
        if (g_gameSettings.multiWeapon[2] != 0) {
            row->table = &g_menuToggleFirestormEnabledText;
        } else {
            row->table = &g_menuToggleFirestormDisabledText;
        }
        break;
    case 4:
        if (g_gameSettings.multiWeapon[3] != 0) {
            row->table = &g_menuToggleAssaultRifleEnabledText;
        } else {
            row->table = &g_menuToggleAssaultRifleDisabledText;
        }
        break;
    case 5:
        if (g_gameSettings.multiWeapon[4] != 0) {
            row->table = &g_menuTogglePlasmaRifleEnabledText;
        } else {
            row->table = &g_menuTogglePlasmaRifleDisabledText;
        }
        break;
    case 6:
        if (g_gameSettings.multiWeapon[5] != 0) {
            row->table = &g_menuToggleCerebralBoreEnabledText;
        } else {
            row->table = &g_menuToggleCerebralBoreDisabledText;
        }
        break;
    case 7:
        if (g_gameSettings.multiWeapon[6] != 0) {
            row->table = &g_menuToggleGrenadeLauncherEnabledText;
        } else {
            row->table = &g_menuToggleGrenadeLauncherDisabledText;
        }
        break;
    case 8:
        if (g_gameSettings.multiWeapon[7] != 0) {
            row->table = &g_menuToggleScorpionLauncherEnabledText;
        } else {
            row->table = &g_menuToggleScorpionLauncherDisabledText;
        }
        break;
    case 9:
        if (g_gameSettings.multiWeapon[9] != 0) {
            row->table = &g_menuToggleTorpedoLauncherEnabledText;
        } else {
            row->table = &g_menuToggleTorpedoLauncherDisabledText;
        }
        break;
    }
    return 0;
}
#endif
