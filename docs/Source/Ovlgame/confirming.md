<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Multi/variable.md) | [Up](../../Home.md) | [Next](dynlight.md)

# confirming

Source: `Source/Ovlgame/confirming.c`

## Data

None.

## Functions

### Confirming_SelectToggleRowText

```c
s32 Confirming_SelectToggleRowText(struct MenuBuildEntry *row);
```

Selects a toggle row's enabled or disabled weapon text from the matching menu toggle.

Behavior:

- A weapon toggle row shows its enabled or disabled text by the setting of the menu toggle.

Parameters:

- `row`: Toggle row view whose text pointer is set from its row index.

Returns: Always 0.

### Confirming_SelectConfirmingController

```c
void Confirming_SelectConfirmingController(struct MenuBuildEntry *menuOwner);
```

Clears the eight confirmed flags and records the first controller whose A button is pressed.

Behavior:

- All players start unconfirmed and the first controller that presses A becomes the confirming one.

Parameters:

- `menuOwner`: Controller selection view that receives the selected controller profile.

### Confirming_SetMenuControllerPakEnabled

```c
void Confirming_SetMenuControllerPakEnabled(void *menuStorage, s32 enabled);
```

Enables or disables the controller pak of the menu widget's controller port.

Behavior:

- The pak of the widget's port is switched on or off.

Parameters:

- `menuStorage`: Profile menu context whose widget holds the controller port.
- `enabled`: Nonzero to enable the pak, zero to disable it.

### Confirming_InitMatchCounters

```c
void Confirming_InitMatchCounters(f32 duration, s32 mode, s32 option, s32 teams, s32 last);
```

Initializes the match counters from the match setup, with a default time limit when none is given.

Behavior:

- The match counters start for a new match with its mode, teams and flags, and a default time limit when none is given.

Parameters:

- `duration`: Match length scaled into the time limit.
- `mode`: Match mode stored in the counters.
- `option`: Frag tag flag.
- `teams`: Team setting.
- `last`: Capture the flag flag.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [rg](../../Include/Common/rg.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [built_menu](../../Include/Menu/built_menu.md), [player_settings_text](../../Include/Menu/player_settings_text.md)
- Used By: none
- Related Blobs: none
