<!-- cakeunbake:generated, do not edit by hand -->

[Prev](note.md) | [Up](../../../Home.md) | [Next](prompt.md)

# profile

Source: `Source/Menu/Pak/profile.c`

## Data

None.

## Functions

### Pak_GetMenuChannel_profile

```c
static inline s32 Pak_GetMenuChannel_profile(struct Shared_PakMenu *record);
```

No docblock yet.

### Pak_FormatPreviewFourDigitValue

```c
s32 Pak_FormatPreviewFourDigitValue(LayeredText *field);
```

Writes a four digit preview value into a menu field.

Behavior:

- Formats the loaded profile rank score into the last four characters of the field text.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_UpdateProfileActionLabel

```c
s32 Pak_UpdateProfileActionLabel(struct PakActionLabelView *field);
```

Chooses the label of the profile action row.

Behavior:

- Shows the alternate label once a profile is loaded, the preview label while defaults show, and the normal label otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_OpenProfileActionPrompt

```c
int Pak_OpenProfileActionPrompt(int entry, PakActionPromptItemView *item);
```

Opens the prompt of the profile action row.

Behavior:

- Opens the profile action dialog when a profile is loaded and the row's own prompt otherwise.

Parameters:

- `entry`: menu entry, not used.
- `item`: row that holds the prompt position and label.

Returns: one.

### Pak_SelectPromptKindZero

```c
void Pak_SelectPromptKindZero(void);
```

Selects pak prompt kind 0.

Behavior:

- Makes kind 0 the active prompt kind.

### Pak_SelectPromptKindOne

```c
void Pak_SelectPromptKindOne(void);
```

Selects pak prompt kind 1.

Behavior:

- Makes kind 1 the active prompt kind.

### Pak_SelectPromptKindTwo

```c
void Pak_SelectPromptKindTwo(void);
```

Selects pak prompt kind 2.

Behavior:

- Makes kind 2 the active prompt kind.

### Pak_SelectPromptKindThree

```c
void Pak_SelectPromptKindThree(void);
```

Selects pak prompt kind 3.

Behavior:

- Makes kind 3 the active prompt kind.

### Pak_SelectPromptKindFour

```c
void Pak_SelectPromptKindFour(void);
```

Selects pak prompt kind 4.

Behavior:

- Makes kind 4 the active prompt kind.

### Pak_SelectPromptKindFive

```c
void Pak_SelectPromptKindFive(void);
```

Selects pak prompt kind 5.

Behavior:

- Makes kind 5 the active prompt kind.

### Pak_SelectPromptKindSix

```c
void Pak_SelectPromptKindSix(void);
```

Selects pak prompt kind 6.

Behavior:

- Makes kind 6 the active prompt kind.

### Pak_SelectPromptKindSeven

```c
void Pak_SelectPromptKindSeven(void);
```

Selects pak prompt kind 7.

Behavior:

- Makes kind 7 the active prompt kind.

### Pak_SelectPromptKindEight

```c
void Pak_SelectPromptKindEight(MenuBuildState *record);
```

Selects pak prompt kind 8.

Behavior:

- Makes kind 8 the active prompt kind, updates the flags of the eighth entry and clears the menu control flag.

Parameters:

- `record`: menu state whose eighth entry is updated.

### Pak_SelectProfilePrompt

```c
void Pak_SelectProfilePrompt(void);
```

Selects the profile prompt.

Behavior:

- Makes kind 9 the active prompt kind with no save pending.

### Pak_SelectProfilePromptWithSavePending

```c
void Pak_SelectProfilePromptWithSavePending(void);
```

Selects the profile prompt with a save pending.

Behavior:

- Makes kind 9 the active prompt kind and marks a profile save as pending.

### Pak_SelectPromptKindTen

```c
void Pak_SelectPromptKindTen(void);
```

Selects pak prompt kind 10.

Behavior:

- Makes kind 10 the active prompt kind.

### Pak_SelectPromptKindEleven

```c
void Pak_SelectPromptKindEleven(void);
```

Selects pak prompt kind 11.

Behavior:

- Makes kind 11 the active prompt kind.

### Pak_SelectPromptKindTwelve

```c
void Pak_SelectPromptKindTwelve(void);
```

Selects pak prompt kind 12.

Behavior:

- Makes kind 12 the active prompt kind.

### Pak_SelectPromptKindThirteen

```c
void Pak_SelectPromptKindThirteen(void);
```

Selects pak prompt kind 13.

Behavior:

- Makes kind 13 the active prompt kind.

### Pak_SelectPromptKindFourteen

```c
void Pak_SelectPromptKindFourteen(void);
```

Selects pak prompt kind 14.

Behavior:

- Makes kind 14 the active prompt kind.

### Pak_SelectPromptKindFifteen

```c
void Pak_SelectPromptKindFifteen(void);
```

Selects pak prompt kind 15.

Behavior:

- Makes kind 15 the active prompt kind.

### Pak_SelectPromptActionHeading

```c
s32 Pak_SelectPromptActionHeading(struct PakActionLabelView *field);
```

Chooses the action heading of the active pak prompt.

Behavior:

- Sets the field to the heading text of the current prompt kind, and to the default heading for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectPromptTextGroupOne

```c
s32 Pak_SelectPromptTextGroupOne(struct PakActionLabelView *field);
```

Chooses the first prompt text line of the active pak prompt.

Behavior:

- Sets the field to the first line of the current prompt kind, and to the default line for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectPromptTextGroupTwo

```c
s32 Pak_SelectPromptTextGroupTwo(struct PakActionLabelView *field);
```

Chooses the second prompt text line of the active pak prompt.

Behavior:

- Sets the field to the second line of the current prompt kind, and to the default line for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectPromptTextGroupThree

```c
s32 Pak_SelectPromptTextGroupThree(struct PakActionLabelView *field);
```

Chooses the third prompt text line of the active pak prompt.

Behavior:

- Sets the field to the third line of the current prompt kind, and to the default line for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectPromptTextGroupFour

```c
s32 Pak_SelectPromptTextGroupFour(struct PakActionLabelView *field);
```

Chooses the fourth prompt text line of the active pak prompt.

Behavior:

- Sets the field to the fourth line of the current prompt kind, and to the default line for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectPromptTextGroupFive

```c
s32 Pak_SelectPromptTextGroupFive(struct PakActionLabelView *field);
```

Chooses the fifth prompt text line of the active pak prompt.

Behavior:

- Sets the field to the fifth line of the current prompt kind, and to the default line for an unknown kind.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectModalPromptLabel

```c
s32 Pak_SelectModalPromptLabel(struct PakActionLabelView *field);
```

Chooses the label of the modal pak prompt.

Behavior:

- Sets the field to the label that matches the current prompt kind, and to a fallback label for kind 8.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_CheckOperationPakChange

```c
s32 Pak_CheckOperationPakChange(struct Shared_PakMenu *record);
```

Checks whether the pak changed while an operation prompt waits.

Behavior:

- Does nothing once the name prompt is accepted. Otherwise it checks the pak of the menu channel for a swap and raises the status prompt when one happened.

Parameters:

- `record`: pak menu.

Returns: zero.

### Pak_EnableOperationHeading

```c
void Pak_EnableOperationHeading(void);
```

Switches the operation prompt to its alternate heading.

Behavior:

- Clears the name prompt accepted flag and selects the alternate heading and description.

### Pak_DisableOperationHeading

```c
void Pak_DisableOperationHeading(void);
```

Switches the operation prompt back to its normal heading.

Behavior:

- Clears the name prompt accepted flag and selects the normal heading and description.

### Pak_SelectOperationHeading

```c
s32 Pak_SelectOperationHeading(struct PakActionLabelView *field);
```

Chooses the heading of the operation prompt.

Behavior:

- Shows the alternate heading when it is selected and the normal heading otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_SelectOperationDescription

```c
s32 Pak_SelectOperationDescription(struct PakActionLabelView *field);
```

Chooses the description of the operation prompt.

Behavior:

- Shows the alternate description when it is selected and the normal description otherwise.

Parameters:

- `field`: text field to fill.

Returns: zero.

### Pak_FormatOperationChannelLabel

```c
s32 Pak_FormatOperationChannelLabel(struct Field *field, Shared_PakMenu *pThis);
```

Writes the channel number of the operation into a label.

Behavior:

- Shows the scanned channel when a scan picked one and the menu's own port otherwise.

Parameters:

- `field`: text field to fill.
- `pThis`: pak menu.

Returns: zero.

### Pak_FormatOperationChannelLabel

```c
s32 Pak_FormatOperationChannelLabel(LayeredText *field, struct Shared_PakMenu *holder);
```

Writes the channel number of the operation into a label.

Behavior:

- Shows the scanned channel when a scan picked one and the menu's own port otherwise.

Parameters:

- `field`: text field to fill.
- `holder`: pak menu.

Returns: zero.

---

## Related

- Uses: [pak_preview_selection](../../../Include/Common/pak_preview_selection.md), [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../../Include/Menu/menu_event_handlers.md), [pak_load](../../../Include/Menu/pak_load.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
