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

Refreshes an option row that depends on an unlock.

Behavior:

- Makes the row selectable only when the option is unlocked and shows the text that matches the current flag.

Parameters:

- `label`: row to refresh.
- `optionMask`: flag bit of the option.
- `enabledText`: text shown when the option is on.
- `disabledText`: text shown when the option is off.

Returns: zero.

### Menu_ToggleGameOptionBits

```c
s32 Menu_ToggleGameOptionBits(s32 entry, s32 optionMask);
```

Flips game option flag bits.

Behavior:

- Toggles each bit of the mask in the game flags.

Parameters:

- `entry`: menu entry, not used.
- `optionMask`: bits to flip.

Returns: zero.

### Menu_SetSelectedLevelLabel

```c
s32 Menu_SetSelectedLevelLabel(SelectedLevelLabelItem *label);
```

Shows the name of the selected level.

Behavior:

- Sets the label to the name of the level at the selected index, and to the unlocked level label for an unknown index.

Parameters:

- `label`: label to fill.

Returns: zero.

### Menu_UpdateOptionToggleLabel

```c
s32 Menu_UpdateOptionToggleLabel(struct MenuBuildEntry *row);
```

Refreshes the label of an option toggle row.

Behavior:

- Sets the row text to the enabled or disabled label of the toggle that the row id names.

Parameters:

- `row`: option row.

Returns: zero.

---

## Related

- Uses: [rg](../../Include/Common/rg.md), [built_menu](../../Include/Menu/built_menu.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
