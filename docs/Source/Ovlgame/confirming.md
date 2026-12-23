<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Multi/variable.md) | [Up](../../Home.md) | [Next](dynlight.md)

# confirming

Source: `Source/Ovlgame/confirming.c`

## Data

None.

## Functions

### Confirming_SelectToggleRowText

```c
s32 Confirming_SelectToggleRowText(ToggleRowTextView *row);
```

Selects a toggle row's enabled or disabled weapon text from the matching menu toggle.

Parameters:

- `row`: Toggle row view whose text pointer is set from its row index.

Returns: Always 0.

### Confirming_SelectConfirmingController

```c
void Confirming_SelectConfirmingController(struct MenuControllerSelectionView *menuOwner);
```

Clears the eight confirmed flags and records the first controller whose A button is pressed.

Parameters:

- `menuOwner`: Controller selection view that receives the selected controller profile.

### Confirming_SetMenuControllerPakEnabled

```c
void Confirming_SetMenuControllerPakEnabled(void *menuStorage, s32 enabled);
```

Enables or disables the controller pak of the menu widget's controller port.

Parameters:

- `menuStorage`: Profile menu context whose widget holds the controller port.
- `enabled`: Nonzero to enable the pak, zero to disable it.

### Confirming_InitMatchCounters

```c
void Confirming_InitMatchCounters(f32 duration, s32 mode, s32 option, s32 teams, s32 last);
```

Initializes the match counters from the match setup, with a default time limit when none is given.

Parameters:

- `duration`: Match length scaled into the time limit.
- `mode`: Match mode stored in the counters.
- `option`: Frag tag flag.
- `teams`: Team setting.
- `last`: Capture the flag flag.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [rg](../../Include/Common/rg.md), [player_settings_text](../../Include/Menu/player_settings_text.md)
- Used By: none
- Related Blobs: none
