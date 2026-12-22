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

No docblock yet.

### Confirming_SelectConfirmingController

```c
void Confirming_SelectConfirmingController(struct MenuControllerSelectionView *menuOwner);
```

No docblock yet.

### Confirming_SetMenuControllerPakEnabled

```c
void Confirming_SetMenuControllerPakEnabled(void *menuStorage, s32 enabled);
```

Dispatches to Control_EnableControllerPak_CmenuprofileOpentimedplayerdialog or Control_DisableControllerPakDe with a byte read from menuStorage->widget->controllerPort, chosen by enabled.

### Confirming_InitMatchCounters

```c
void Confirming_InitMatchCounters(f32 duration, s32 mode, s32 option, s32 teams, s32 last);
```

No docblock yet.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [rg](../../Include/Common/rg.md), [player_settings_text](../../Include/Menu/player_settings_text.md)
- Used By: none
- Related Blobs: none
