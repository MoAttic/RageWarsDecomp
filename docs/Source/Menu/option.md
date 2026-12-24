<!-- cakeunbake:generated, do not edit by hand -->

[Prev](level.md) | [Up](../../Home.md) | [Next](optionscene.md)

# option

Source: `Source/Menu/option.c`

## Data

None.

## Functions

### Menu_UpdateUnlockedOptionLabel

```c
s32 Menu_UpdateUnlockedOptionLabel(struct MenuOptionLabel *label, s32 optionMask, s32 *enabledText, s32 *disabledText);
```

Refreshes the label of an option that has to be unlocked before it can be chosen.

Behavior:

- Sets row flag 0x01000000 if g_menuOptionAvailabilityFlags has a mask bit and clears it otherwise, then picks the text from the mask bits of g_gameSettings.flags.

Parameters:

- `label`: Row to refresh; MUST NOT be null.
- `optionMask`: Flag bits of the option.
- `enabledText`: Text shown when the option flag is on.
- `disabledText`: Text shown when the option flag is off.

Returns: 0.

### Menu_ToggleGameOptionBits

```c
s32 Menu_ToggleGameOptionBits(s32 entry, s32 optionMask);
```

Flips bits of the game option flags.

Behavior:

- XORs the mask into g_gameSettings.flags.

Parameters:

- `entry`: Not read.
- `optionMask`: Bits to flip.

Returns: 0.

### Menu_SetSelectedLevelLabel

```c
s32 Menu_SetSelectedLevelLabel(SelectedLevelLabelItem *label);
```

Sets a label to the name of the currently selected level.

Behavior:

- Stores in the label the name for g_encodedSelectedLevelIndex 0 to 10 (the levels, bosses and credits), and g_unlockedLevelResultLabel for any other value.

Parameters:

- `label`: Label to fill; MUST NOT be null.

Returns: 0.

### Menu_UpdateOptionToggleLabel

```c
s32 Menu_UpdateOptionToggleLabel(struct MenuBuildEntry *row);
```

Refreshes the text of a weapon toggle row from its setting.

Behavior:

- Sets row->table to the enabled or disabled text of g_gameSettings.menuToggles 0 to 6 for indices 2 to 8, or toggle 8 for index 9. Any other index is treated as 2.

Parameters:

- `row`: Entry whose index (2 to 9) names the toggle; MUST NOT be null.

Returns: 0.

---

## Related

- Uses: [rg](../../Include/Common/rg.md), [built_menu](../../Include/Menu/built_menu.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
