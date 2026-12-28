#include "Common/rg.h"
#include "Menu/Items/Option/option_symbols.h"
#include "Menu/Items/option.h"

/**
 * Keeps the invincibility row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param optionItem Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x1 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionInvincibilityEnabledText when bit 0x1 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionInvincibilityDisabledText.
 */
s32 Option_UpdateOptionInvincibilityItem(MenuBuildEntry *optionItem) {
    if (g_menuOptionAvailabilityFlags & 1) {
        optionItem->flags |= 0x01000000;
    } else {
        optionItem->flags &= 0xFEFFFFFF;
    }
    if (g_gameSettingsOptionFlags & 1) {
        optionItem->table = &g_menuOptionInvincibilityEnabledText;
    } else {
        optionItem->table = &g_menuOptionInvincibilityDisabledText;
    }
    return 0;
}

/**
 * Switches the infinite lives cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x2 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionInfiniteLives(void) {
    g_gameSettingsOptionFlags ^= 2;
    return 0;
}

#if !(defined(VERSION_US_REV1))
/**
 * Keeps the infinite lives row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x2 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionInfiniteLivesEnabledText when bit 0x2 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionInfiniteLivesDisabledText.
 */
s32 Option_UpdateOptionInfiniteLivesItem(MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 2) item->flags |= 0x01000000; else item->flags &= 0xFEFFFFFF;
    if (g_gameSettingsOptionFlags & 2) item->table = &g_menuOptionInfiniteLivesEnabledText; else item->table = &g_menuOptionInfiniteLivesDisabledText;
    return 0;
}
#endif

#if defined(VERSION_US_REV1)

/**
 * Keeps the infinite lives row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param optionItem Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x2 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionInfiniteLivesEnabledText when bit 0x2 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionInfiniteLivesDisabledText.
 * @note Built only for US rev 1, in place of Option_UpdateOptionInfiniteLivesItem, and does the same work.
 */
s32 Option_RefreshOptionInfiniteLivesItem(struct MenuBuildEntry *optionItem) {
    if (g_menuOptionAvailabilityFlags & 2) {
        optionItem->flags |= 0x01000000;
    } else {
        optionItem->flags &= 0xFEFFFFFF;
    }
    if (g_gameSettingsOptionFlags & 2) {
        optionItem->table = &g_menuOptionInfiniteLivesEnabledText;
    } else {
        optionItem->table = &g_menuOptionInfiniteLivesDisabledText;
    }
    return 0;
}
#endif

/**
 * Switches the all weapons cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x4 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionAllWeapons(void) {
    g_gameSettingsOptionFlags ^= 4;
    return 0;
}

/**
 * Keeps the all weapons row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x4 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionAllWeaponsEnabledText when bit 0x4 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionAllWeaponsDisabledText.
 */
s32 Option_UpdateOptionAllWeaponsItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x4) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x4) {
        item->resource = (s32)(g_menuOptionAllWeaponsEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionAllWeaponsDisabledText);
    }
    return 0;
}

/**
 * Switches the unlimited ammo cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x8 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionUnlimitedAmmo(void) {
    g_gameSettingsOptionFlags ^= 8;
    return 0;
}

/**
 * Keeps the unlimited ammo row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x8 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionUnlimitedAmmoEnabledText when bit 0x8 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionUnlimitedAmmoDisabledText.
 */
s32 Option_UpdateOptionUnlimitedAmmoItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x8) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x8) {
        item->resource = (s32)(g_menuOptionUnlimitedAmmoEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionUnlimitedAmmoDisabledText);
    }
    return 0;
}

/**
 * Switches the all special objects cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x10 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionAllSpecialObjects(void) {
    g_gameSettingsOptionFlags ^= 0x10;
    return 0;
}

/**
 * Keeps the all special objects row of the options menu in step with whether the option is available and whether it
 * is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x10 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionAllSpecialObjectsEnabledText when bit 0x10 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionAllSpecialObjectsDisabledText.
 */
s32 Option_UpdateOptionAllSpecialObjectsItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x10) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x10) {
        item->resource = (s32)(g_menuOptionAllSpecialObjectsEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionAllSpecialObjectsDisabledText);
    }
    return 0;
}

/**
 * Switches the big head mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x20 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionBigHeadMode(void) {
    g_gameSettingsOptionFlags ^= 0x20;
    return 0;
}

/**
 * Keeps the big head mode row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x20 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionBigHeadModeEnabledText when bit 0x20 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionBigHeadModeDisabledText.
 */
s32 Option_UpdateOptionBigHeadModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x20) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x20) {
        item->resource = (s32)(g_menuOptionBigHeadModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionBigHeadModeDisabledText);
    }
    return 0;
}

/**
 * Switches the tiny mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x40 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionTinyMode(void) {
    g_gameSettingsOptionFlags ^= 0x40;
    return 0;
}

/**
 * Keeps the tiny mode row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x40 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionTinyModeEnabledText when bit 0x40 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionTinyModeDisabledText.
 */
s32 Option_UpdateOptionTinyModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x40) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x40) {
        item->resource = (s32)(g_menuOptionTinyModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionTinyModeDisabledText);
    }
    return 0;
}

/**
 * Switches the stick mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x80 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionStickMode(void) {
    g_gameSettingsOptionFlags ^= 0x80;
    return 0;
}

/**
 * Keeps the stick mode row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x80 of g_menuOptionAvailabilityFlags is set and clears it otherwise;
 * without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionStickModeEnabledText when bit 0x80 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionStickModeDisabledText.
 */
s32 Option_UpdateOptionStickModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x80) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x80) {
        item->resource = (s32)(g_menuOptionStickModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionStickModeDisabledText);
    }
    return 0;
}

/**
 * Switches the big hands and feet mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x100 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionBigHandsFeetMode(void) {
    g_gameSettingsOptionFlags ^= 0x100;
    return 0;
}

/**
 * Keeps the big hands and feet mode row of the options menu in step with whether the option is available and
 * whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x100 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionBigHandsFeetModeEnabledText when bit 0x100 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionBigHandsFeetModeDisabledText.
 */
s32 Option_UpdateOptionBigHandsFeetModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x100) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x100) {
        item->resource = (s32)(g_menuOptionBigHandsFeetModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionBigHandsFeetModeDisabledText);
    }
    return 0;
}

/**
 * Switches the pen and ink mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x200 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionPenAndInkMode(void) {
    g_gameSettingsOptionFlags ^= 0x200;
    return 0;
}

/**
 * Keeps the pen and ink mode row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x200 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionPenAndInkModeEnabledText when bit 0x200 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionPenAndInkModeDisabledText.
 */
s32 Option_UpdateOptionPenAndInkModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x200) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x200) {
        item->resource = (s32)(g_menuOptionPenAndInkModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionPenAndInkModeDisabledText);
    }
    return 0;
}

/**
 * Switches the Gouraud mode cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x400 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionGouraudMode(void) {
    g_gameSettingsOptionFlags ^= 0x400;
    return 0;
}

/**
 * Keeps the Gouraud mode row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x400 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionGouraudModeEnabledText when bit 0x400 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionGouraudModeDisabledText.
 */
s32 Option_UpdateOptionGouraudModeItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x400) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x400) {
        item->resource = (s32)(g_menuOptionGouraudModeEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionGouraudModeDisabledText);
    }
    return 0;
}

/**
 * Switches the Juan's cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x800 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionJuansCheat(void) {
    g_gameSettingsOptionFlags ^= 0x800;
    return 0;
}

/**
 * Keeps the Juan's cheat row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x800 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionJuansCheatEnabledText when bit 0x800 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionJuansCheatDisabledText.
 */
s32 Option_UpdateOptionJuansCheatItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x800) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x800) {
        item->resource = (s32)(g_menuOptionJuansCheatEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionJuansCheatDisabledText);
    }
    return 0;
}

/**
 * Switches the Zach attack cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x1000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionZachAttackCheat(void) {
    g_gameSettingsOptionFlags ^= 0x1000;
    return 0;
}

/**
 * Keeps the Zach attack cheat row of the options menu in step with whether the option is available and whether it
 * is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x1000 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionZachAttackCheatEnabledText when bit 0x1000 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionZachAttackCheatDisabledText.
 */
s32 Option_UpdateOptionZachAttackCheatItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x1000) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x1000) {
        item->resource = (s32)(g_menuOptionZachAttackCheatEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionZachAttackCheatDisabledText);
    }
    return 0;
}

/**
 * Switches the all map cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x2000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionAllMap(void) {
    g_gameSettingsOptionFlags ^= 0x2000;
    return 0;
}

/**
 * Keeps the all map row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x2000 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionAllMapEnabledText when bit 0x2000 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionAllMapDisabledText.
 */
s32 Option_UpdateOptionAllMapItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x2000) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x2000) {
        item->resource = (s32)(g_menuOptionAllMapEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionAllMapDisabledText);
    }
    return 0;
}

/**
 * Switches the blackout cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x4000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionBlackout(void) {
    g_gameSettingsOptionFlags ^= 0x4000;
    return 0;
}

/**
 * Keeps the blackout row of the options menu in step with whether the option is available and whether it is on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x4000 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionBlackoutEnabledText when bit 0x4000 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionBlackoutDisabledText.
 */
s32 Option_UpdateOptionBlackoutItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x4000) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x4000) {
        item->resource = (s32)(g_menuOptionBlackoutEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionBlackoutDisabledText);
    }
    return 0;
}

/**
 * Switches the frooty stripes cheat option between on and off.
 * @return Always 0.
 * @behavior Inverts bit 0x8000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings).
 * Availability is not checked here.
 */
s32 Option_ToggleOptionFrootyStripes(void) {
    g_gameSettingsOptionFlags ^= 0x8000;
    return 0;
}

/**
 * Keeps the frooty stripes row of the options menu in step with whether the option is available and whether it is
 * on.
 * @param item Row to update. MUST be valid.
 * @return Always 0.
 * @behavior Sets row flag 0x01000000 when bit 0x8000 of g_menuOptionAvailabilityFlags is set and clears it
 * otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at
 * g_menuOptionFrootyStripesEnabledText when bit 0x8000 of g_gameSettingsOptionFlags is set, else at
 * g_menuOptionFrootyStripesDisabledText.
 */
s32 Option_UpdateOptionFrootyStripesItem(struct MenuBuildEntry *item) {
    if (g_menuOptionAvailabilityFlags & 0x8000) {
        item->flags |= 0x1000000;
    } else {
        item->flags &= ~0x1000000;
    }
    if (g_gameSettingsOptionFlags & 0x8000) {
        item->resource = (s32)(g_menuOptionFrootyStripesEnabledText);
    } else {
        item->resource = (s32)(g_menuOptionFrootyStripesDisabledText);
    }
    return 0;
}
