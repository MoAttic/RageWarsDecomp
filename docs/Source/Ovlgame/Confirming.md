<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Variable) | [Up](Home) | [Next](ConfirmingController)

# Confirming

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

- Uses: [Pakqueuestate](Pakqueuestate), [PlayerSettingsText](PlayerSettingsText), [Rg](Rg)
- Used By: none
- Related Blobs: none
