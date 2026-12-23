<!-- cakeunbake:generated, do not edit by hand -->

[Prev](nodepair.md) | [Up](../../Home.md) | [Next](pakprofile.md)

# pak

Source: `Source/Frontend/pak.c`

## Data

None.

## Functions

### Pak_GetMenuChannel

```c
static inline s32 Pak_GetMenuChannel(struct Shared_PakMenu *record);
```

Picks the controller channel of a pak menu: the intro selected item in scan mode, otherwise the owner's controller port.

Parameters:

- `record`: pak menu record.

Returns: the channel number.

### Pak_OpenPakChannel

```c
s32 Pak_OpenPakChannel(s32 entry, Shared_PakMenu *menu);
```

Checks the pak status for the menu's channel and opens the menu dialog, or the fallback channel dialog when the check fails.

Behavior:

- Opens the dialog for the controller pak of the menu's channel. A failed pak check opens the fallback channel dialog instead.

Parameters:

- `entry`: unused menu entry.
- `menu`: pak menu whose channel is checked.

Returns: always 1.

### Pak_OpenPakStatusPrompt

```c
s32 Pak_OpenPakStatusPrompt(void *menuContext, Shared_PakMenu *menu);
```

Marks the prompt accepted, checks the pak status for the menu's channel and opens the dialog in the player's camera message list, or in the shared list when there is no player.

Behavior:

- Accepts the prompt and opens the pak status dialog for the menu's channel, in the owning player's message list when there is one.

Parameters:

- `menuContext`: unused menu context.
- `menu`: pak menu whose channel is checked.

Returns: always 1.

### Pak_CancelPakAction

```c
s32 Pak_CancelPakAction(s32 entry, PakCancelActionView *action);
```

Cancels a pak action: in scan mode requests a recheck, otherwise reopens the action's dialog in the player's camera message list or the shared list.

Behavior:

- Backs out of a pak action. A scan asks for a fresh check and any other action reopens its dialog.

Parameters:

- `entry`: unused menu entry.
- `action`: pak action record holding the player, controller and dialog list.

Returns: always 1.

### Pak_SelectPakLoadHeading

```c
s32 Pak_SelectPakLoadHeading(struct PakActionLabelView *field);
```

Points a field's text at the primary status label when a profile load is active, otherwise at the secondary label.

Behavior:

- Chooses the heading text for the dialog. A profile load shows the primary label and every other case shows the secondary one.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Pak_CheckPakActionChange

```c
s32 Pak_CheckPakActionChange(struct Shared_PakMenu *record);
```

Latches the prompt accepted flag once the pak on the menu's channel has changed and its status prompt succeeds.

Behavior:

- Accepts the prompt once the pak on the menu's channel has been swapped and its status check succeeds.

Parameters:

- `record`: pak menu record.

Returns: the prompt accepted flag.

### Pak_SelectPakOperationZero

```c
void Pak_SelectPakOperationZero(void);
```

Sets the resource load stage to 0 and clears the prompt accepted flag.

Behavior:

- Picks the first pak operation stage and withdraws any prompt acceptance.

### Pak_SelectPakOperationOne

```c
void Pak_SelectPakOperationOne(void);
```

Sets the resource load stage to 1 and clears the prompt accepted flag.

Behavior:

- Picks the second pak operation stage and withdraws any prompt acceptance.

### Pak_SelectPakOperationTwo

```c
void Pak_SelectPakOperationTwo(void);
```

Sets the resource load stage to 2 and clears the prompt accepted flag.

Behavior:

- Picks the third pak operation stage and withdraws any prompt acceptance.

### Pak_SelectPakOperationThree

```c
void Pak_SelectPakOperationThree(void);
```

Sets the resource load stage to 3 and clears the prompt accepted flag.

Behavior:

- Picks the fourth pak operation stage and withdraws any prompt acceptance.

### Pak_SelectPakOperationFour

```c
void Pak_SelectPakOperationFour(void);
```

Sets the resource load stage to 4 and clears the prompt accepted flag.

Behavior:

- Picks the fifth pak operation stage and withdraws any prompt acceptance.

### Pak_SelectPakOperationTextOne

```c
s32 Pak_SelectPakOperationTextOne(struct PakActionLabelView *field);
```

Points a field's text at the first operation label for the current load stage, using stage 0 for any other stage.

Behavior:

- Shows the first line of the text that describes the current pak operation stage.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Frontend_SelectPakOperationTextTwo

```c
s32 Frontend_SelectPakOperationTextTwo(struct PakActionLabelView *field);
```

Points a field's text at the second operation label for the current load stage, using stage 0 for any other stage.

Behavior:

- Shows the second line of the text that describes the current pak operation stage.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Frontend_SelectPakOperationTextThree

```c
s32 Frontend_SelectPakOperationTextThree(struct PakActionLabelView *field);
```

Points a field's text at the third operation label for the current load stage, using stage 0 for any other stage.

Behavior:

- Shows the third line of the text that describes the current pak operation stage.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Frontend_SelectPakOperationTextFour

```c
s32 Frontend_SelectPakOperationTextFour(struct PakActionLabelView *field);
```

Points a field's text at the fourth operation label for the current load stage, using stage 0 for any other stage.

Behavior:

- Shows the fourth line of the text that describes the current pak operation stage.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Frontend_SelectPakOperationTextFive

```c
s32 Frontend_SelectPakOperationTextFive(struct PakActionLabelView *field);
```

Points a field's text at the fifth operation label for the current load stage, using stage 0 for any other stage.

Behavior:

- Shows the fifth line of the text that describes the current pak operation stage.

Parameters:

- `field`: label field to update.

Returns: always zero.

### Frontend_SelectPakConfirmationLabel

```c
s32 Frontend_SelectPakConfirmationLabel(struct PakActionLabelView *field);
```

Points a field's text at the active confirmation label for stages 1 and 2 and at the default label otherwise.

Behavior:

- Shows the confirmation label that fits the pak operation stage. Stages without a confirmation show the default label.

Parameters:

- `field`: label field to update.

Returns: always zero.

---

## Related

- Uses: [pak_preview_selection](../../Include/Common/pak_preview_selection.md), [menu_event_handlers](../../Include/Menu/menu_event_handlers.md)
- Used By: none
- Related Blobs: none
