<!-- cakeunbake:generated, do not edit by hand -->

[Prev](language.md) | [Up](../../../Home.md) | [Next](player.md)

# option

Source: `Source/Menu/Items/option.c`

## Data

None.

## Functions

### Option_UpdateOptionInvincibilityItem

```c
s32 Option_UpdateOptionInvincibilityItem(TextBoundsText *optionItem);
```

Keeps the invincibility row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x1 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionInvincibilityEnabledText when bit 0x1 of g_gameSettingsOptionFlags is set, else at g_menuOptionInvincibilityDisabledText.

Parameters:

- `optionItem`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionInfiniteLives

```c
s32 Option_ToggleOptionInfiniteLives(void);
```

Switches the infinite lives cheat option between on and off.

Behavior:

- Inverts bit 0x2 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionInfiniteLivesItem

```c
s32 Option_UpdateOptionInfiniteLivesItem(TextBoundsText *item);
```

Keeps the infinite lives row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x2 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionInfiniteLivesEnabledText when bit 0x2 of g_gameSettingsOptionFlags is set, else at g_menuOptionInfiniteLivesDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_RefreshOptionInfiniteLivesItem

```c
s32 Option_RefreshOptionInfiniteLivesItem(struct MenuOptionLabel *optionItem);
```

Keeps the infinite lives row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x2 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionInfiniteLivesEnabledText when bit 0x2 of g_gameSettingsOptionFlags is set, else at g_menuOptionInfiniteLivesDisabledText.

Parameters:

- `optionItem`: Row to update. MUST be valid.

Returns: Always 0.

Note: Built only for US rev 1, in place of Option_UpdateOptionInfiniteLivesItem, and does the same work.

### Option_ToggleOptionAllWeapons

```c
s32 Option_ToggleOptionAllWeapons(void);
```

Switches the all weapons cheat option between on and off.

Behavior:

- Inverts bit 0x4 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionAllWeaponsItem

```c
s32 Option_UpdateOptionAllWeaponsItem(struct MenuBuildEntry *item);
```

Keeps the all weapons row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x4 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionAllWeaponsEnabledText when bit 0x4 of g_gameSettingsOptionFlags is set, else at g_menuOptionAllWeaponsDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionUnlimitedAmmo

```c
s32 Option_ToggleOptionUnlimitedAmmo(void);
```

Switches the unlimited ammo cheat option between on and off.

Behavior:

- Inverts bit 0x8 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionUnlimitedAmmoItem

```c
s32 Option_UpdateOptionUnlimitedAmmoItem(struct MenuBuildEntry *item);
```

Keeps the unlimited ammo row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x8 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionUnlimitedAmmoEnabledText when bit 0x8 of g_gameSettingsOptionFlags is set, else at g_menuOptionUnlimitedAmmoDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionAllSpecialObjects

```c
s32 Option_ToggleOptionAllSpecialObjects(void);
```

Switches the all special objects cheat option between on and off.

Behavior:

- Inverts bit 0x10 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionAllSpecialObjectsItem

```c
s32 Option_UpdateOptionAllSpecialObjectsItem(struct MenuBuildEntry *item);
```

Keeps the all special objects row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x10 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionAllSpecialObjectsEnabledText when bit 0x10 of g_gameSettingsOptionFlags is set, else at g_menuOptionAllSpecialObjectsDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionBigHeadMode

```c
s32 Option_ToggleOptionBigHeadMode(void);
```

Switches the big head mode cheat option between on and off.

Behavior:

- Inverts bit 0x20 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionBigHeadModeItem

```c
s32 Option_UpdateOptionBigHeadModeItem(struct MenuBuildEntry *item);
```

Keeps the big head mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x20 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionBigHeadModeEnabledText when bit 0x20 of g_gameSettingsOptionFlags is set, else at g_menuOptionBigHeadModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionTinyMode

```c
s32 Option_ToggleOptionTinyMode(void);
```

Switches the tiny mode cheat option between on and off.

Behavior:

- Inverts bit 0x40 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionTinyModeItem

```c
s32 Option_UpdateOptionTinyModeItem(struct MenuBuildEntry *item);
```

Keeps the tiny mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x40 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionTinyModeEnabledText when bit 0x40 of g_gameSettingsOptionFlags is set, else at g_menuOptionTinyModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionStickMode

```c
s32 Option_ToggleOptionStickMode(void);
```

Switches the stick mode cheat option between on and off.

Behavior:

- Inverts bit 0x80 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionStickModeItem

```c
s32 Option_UpdateOptionStickModeItem(struct MenuBuildEntry *item);
```

Keeps the stick mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x80 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionStickModeEnabledText when bit 0x80 of g_gameSettingsOptionFlags is set, else at g_menuOptionStickModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionBigHandsFeetMode

```c
s32 Option_ToggleOptionBigHandsFeetMode(void);
```

Switches the big hands and feet mode cheat option between on and off.

Behavior:

- Inverts bit 0x100 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionBigHandsFeetModeItem

```c
s32 Option_UpdateOptionBigHandsFeetModeItem(struct MenuBuildEntry *item);
```

Keeps the big hands and feet mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x100 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionBigHandsFeetModeEnabledText when bit 0x100 of g_gameSettingsOptionFlags is set, else at g_menuOptionBigHandsFeetModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionPenAndInkMode

```c
s32 Option_ToggleOptionPenAndInkMode(void);
```

Switches the pen and ink mode cheat option between on and off.

Behavior:

- Inverts bit 0x200 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionPenAndInkModeItem

```c
s32 Option_UpdateOptionPenAndInkModeItem(struct MenuBuildEntry *item);
```

Keeps the pen and ink mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x200 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionPenAndInkModeEnabledText when bit 0x200 of g_gameSettingsOptionFlags is set, else at g_menuOptionPenAndInkModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionGouraudMode

```c
s32 Option_ToggleOptionGouraudMode(void);
```

Switches the Gouraud mode cheat option between on and off.

Behavior:

- Inverts bit 0x400 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionGouraudModeItem

```c
s32 Option_UpdateOptionGouraudModeItem(struct MenuBuildEntry *item);
```

Keeps the Gouraud mode row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x400 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionGouraudModeEnabledText when bit 0x400 of g_gameSettingsOptionFlags is set, else at g_menuOptionGouraudModeDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionJuansCheat

```c
s32 Option_ToggleOptionJuansCheat(void);
```

Switches the Juan's cheat option between on and off.

Behavior:

- Inverts bit 0x800 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionJuansCheatItem

```c
s32 Option_UpdateOptionJuansCheatItem(struct MenuBuildEntry *item);
```

Keeps the Juan's cheat row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x800 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionJuansCheatEnabledText when bit 0x800 of g_gameSettingsOptionFlags is set, else at g_menuOptionJuansCheatDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionZachAttackCheat

```c
s32 Option_ToggleOptionZachAttackCheat(void);
```

Switches the Zach attack cheat option between on and off.

Behavior:

- Inverts bit 0x1000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionZachAttackCheatItem

```c
s32 Option_UpdateOptionZachAttackCheatItem(struct MenuBuildEntry *item);
```

Keeps the Zach attack cheat row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x1000 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionZachAttackCheatEnabledText when bit 0x1000 of g_gameSettingsOptionFlags is set, else at g_menuOptionZachAttackCheatDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionAllMap

```c
s32 Option_ToggleOptionAllMap(void);
```

Switches the all map cheat option between on and off.

Behavior:

- Inverts bit 0x2000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionAllMapItem

```c
s32 Option_UpdateOptionAllMapItem(struct MenuBuildEntry *item);
```

Keeps the all map row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x2000 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionAllMapEnabledText when bit 0x2000 of g_gameSettingsOptionFlags is set, else at g_menuOptionAllMapDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionBlackout

```c
s32 Option_ToggleOptionBlackout(void);
```

Switches the blackout cheat option between on and off.

Behavior:

- Inverts bit 0x4000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionBlackoutItem

```c
s32 Option_UpdateOptionBlackoutItem(struct MenuBuildEntry *item);
```

Keeps the blackout row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x4000 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionBlackoutEnabledText when bit 0x4000 of g_gameSettingsOptionFlags is set, else at g_menuOptionBlackoutDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

### Option_ToggleOptionFrootyStripes

```c
s32 Option_ToggleOptionFrootyStripes(void);
```

Switches the frooty stripes cheat option between on and off.

Behavior:

- Inverts bit 0x8000 of g_gameSettingsOptionFlags (the option word at the start of g_gameSettings). Availability is not checked here.

Returns: Always 0.

### Option_UpdateOptionFrootyStripesItem

```c
s32 Option_UpdateOptionFrootyStripesItem(struct MenuBuildEntry *item);
```

Keeps the frooty stripes row of the options menu in step with whether the option is available and whether it is on.

Behavior:

- Sets row flag 0x01000000 when bit 0x8000 of g_menuOptionAvailabilityFlags is set and clears it otherwise; without the flag the cursor skips the row and it is drawn dimmed. Points the row text at g_menuOptionFrootyStripesEnabledText when bit 0x8000 of g_gameSettingsOptionFlags is set, else at g_menuOptionFrootyStripesDisabledText.

Parameters:

- `item`: Row to update. MUST be valid.

Returns: Always 0.

---

## Related

- Uses: [rg](../../../Include/Common/rg.md)
- Used By: none
- Related Blobs: none
