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

Returns the controller channel that the pak menu currently operates on.

Behavior:

- Reads g_pakUseScannedChannel and g_introSelectedItem; changes nothing.

Parameters:

- `record`: Pak menu. When no scanned channel is in use, record and record->owner MUST be valid.

Returns: g_introSelectedItem when g_pakUseScannedChannel is nonzero, otherwise record->owner->controllerPort.

### Pak_FormatPreviewFourDigitValue

```c
s32 Pak_FormatPreviewFourDigitValue(LayeredText *field);
```

Pointer hazard: The line length is not checked. A line shorter than four characters makes the write start before the buffer.

Writes the rank score of the profile into the last four characters of the preview row text.

Behavior:

- EU and EU-X builds format g_pakProfileRankScore with g_pakProfileValueFormat; other builds format g_pakLoadedProfile.values[2] with g_pakProfileRankScoreFormat. The text buffer is modified in place.

Parameters:

- `field`: Layered text of the row. Its current line MUST hold at least four writable characters; the EU builds use the text of g_languageIndex.

Returns: Always 0.

### Pak_UpdateProfileActionLabel

```c
s32 Pak_UpdateProfileActionLabel(struct MenuBuildEntry *field);
```

Picks the label of the profile action row from the profile load state.

Behavior:

- Sets field->text to g_pakAlternateActionLabel when g_pakProfileLoaded is nonzero, else to g_pakDefaultPreviewActionLabel when g_pakUseDefaultPreviewLabels is nonzero, else to g_pakActionLabel.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_OpenProfileActionPrompt

```c
int Pak_OpenProfileActionPrompt(int entry, MenuBuildState *item);
```

Opens the confirmation dialog of the profile action row.

Behavior:

- Opens a dialog on g_matchEndingTeamWheelClose for item->player and item->input: g_pakProfileActionDialogResource when g_pakProfileLoaded is nonzero, otherwise the definition in item->extraArgument. The result of Menu_OpenDialog is ignored.

Parameters:

- `entry`: Menu entry that was activated; not used.
- `item`: Menu holding the player index, the input profile and, in extraArgument, the MenuBuildDefinition used while no profile is loaded. MUST be valid.

Returns: Always 1.

### Pak_SelectPromptKindZero

```c
void Pak_SelectPromptKindZero(void);
```

Configures the controller pak dialog to show the message of prompt kind 0.

Behavior:

- Stores 0 in g_controllerPakPromptKind; the label functions of this file then show the default prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindOne

```c
void Pak_SelectPromptKindOne(void);
```

Configures the controller pak dialog to show the message of prompt kind 1.

Behavior:

- Stores 1 in g_controllerPakPromptKind; the label functions of this file then show the kind 1 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindTwo

```c
void Pak_SelectPromptKindTwo(void);
```

Configures the controller pak dialog to show the message of prompt kind 2.

Behavior:

- Stores 2 in g_controllerPakPromptKind; the label functions of this file then show the kind 2 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindThree

```c
void Pak_SelectPromptKindThree(void);
```

Configures the controller pak dialog to show the message of prompt kind 3.

Behavior:

- Stores 3 in g_controllerPakPromptKind; the label functions of this file then show the kind 3 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindFour

```c
void Pak_SelectPromptKindFour(void);
```

Configures the controller pak dialog to show the message of prompt kind 4.

Behavior:

- Stores 4 in g_controllerPakPromptKind; the label functions of this file then show the kind 4 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindFive

```c
void Pak_SelectPromptKindFive(void);
```

Configures the controller pak dialog to show the message of prompt kind 5.

Behavior:

- Stores 5 in g_controllerPakPromptKind; the label functions of this file then show the kind 5 prompt lines under g_promptActionHeadingText.

### Pak_SelectPromptKindSix

```c
void Pak_SelectPromptKindSix(void);
```

Configures the controller pak dialog to show the message of prompt kind 6.

Behavior:

- Stores 6 in g_controllerPakPromptKind; the label functions of this file then show the kind 6 prompt lines under g_promptActionHeadingText.

### Pak_SelectPromptKindSeven

```c
void Pak_SelectPromptKindSeven(void);
```

Configures the controller pak dialog to show the message of prompt kind 7.

Behavior:

- Stores 7 in g_controllerPakPromptKind; the label functions of this file then show the kind 7 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindEight

```c
void Pak_SelectPromptKindEight(MenuBuildState *record);
```

Sets up the controller pak dialog for prompt kind 8, with its eighth row unable to take input.

Behavior:

- Clears flag 0x04000000 and sets flag 8 on entries[7] (flag 8 makes the menu ignore input on that entry), stores 8 in g_controllerPakPromptKind, and calls Control_ClearMenuControlFlag.

Parameters:

- `record`: Menu state of the dialog. MUST have at least eight entries.

### Pak_SelectProfilePrompt

```c
void Pak_SelectProfilePrompt(void);
```

Configures the pak dialog for the profile prompt (kind 9) without a pending save.

Behavior:

- Stores 9 in g_controllerPakPromptKind and 0 in g_pakProfileSavePending.

### Pak_SelectProfilePromptWithSavePending

```c
void Pak_SelectProfilePromptWithSavePending(void);
```

Configures the pak dialog for the profile prompt (kind 9) while a profile save is waiting.

Behavior:

- Stores 9 in g_controllerPakPromptKind and 1 in g_pakProfileSavePending.

### Pak_SelectPromptKindTen

```c
void Pak_SelectPromptKindTen(void);
```

Configures the controller pak dialog to show the message of prompt kind 10.

Behavior:

- Stores 10 in g_controllerPakPromptKind; the label functions of this file then show the kind 10 prompt lines under g_promptActionHeadingText.

### Pak_SelectPromptKindEleven

```c
void Pak_SelectPromptKindEleven(void);
```

Configures the controller pak dialog to show the message of prompt kind 11.

Behavior:

- Stores 11 in g_controllerPakPromptKind; the label functions of this file then show the kind 11 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindTwelve

```c
void Pak_SelectPromptKindTwelve(void);
```

Configures the controller pak dialog to show the message of prompt kind 12.

Behavior:

- Stores 12 in g_controllerPakPromptKind; the label functions of this file then show the kind 12 prompt lines under g_promptActionHeadingText.

### Pak_SelectPromptKindThirteen

```c
void Pak_SelectPromptKindThirteen(void);
```

Configures the controller pak dialog to show the message of prompt kind 13.

Behavior:

- Stores 13 in g_controllerPakPromptKind; the label functions of this file then show the kind 13 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindFourteen

```c
void Pak_SelectPromptKindFourteen(void);
```

Configures the controller pak dialog to show the message of prompt kind 14.

Behavior:

- Stores 14 in g_controllerPakPromptKind; the label functions of this file then show the kind 14 prompt lines under g_promptActionHeadingDefault.

### Pak_SelectPromptKindFifteen

```c
void Pak_SelectPromptKindFifteen(void);
```

Configures the controller pak dialog to show the message of prompt kind 15.

Behavior:

- Stores 15 in g_controllerPakPromptKind; the label functions of this file then show the kind 15 prompt lines under g_promptActionHeadingText.

### Pak_SelectPromptActionHeading

```c
s32 Pak_SelectPromptActionHeading(struct MenuBuildEntry *field);
```

Points the heading row of the pak dialog at the heading of the active prompt kind.

Behavior:

- Sets field->text to g_promptActionHeadingText when g_controllerPakPromptKind is 5, 6, 9, 10, 12 or 15, and to g_promptActionHeadingDefault for every other value.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectPromptTextGroupOne

```c
s32 Pak_SelectPromptTextGroupOne(struct MenuBuildEntry *field);
```

Points a dialog row at the first message line of the active pak prompt kind.

Behavior:

- Sets field->text to line 0 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to 15). Kind 0 and values above 15 use the default row.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectPromptTextGroupTwo

```c
s32 Pak_SelectPromptTextGroupTwo(struct MenuBuildEntry *field);
```

Points a dialog row at the second message line of the active pak prompt kind.

Behavior:

- Sets field->text to line 1 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to 15). Kind 0 and values above 15 use the default row.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectPromptTextGroupThree

```c
s32 Pak_SelectPromptTextGroupThree(struct MenuBuildEntry *field);
```

Points a dialog row at the third message line of the active pak prompt kind.

Behavior:

- Sets field->text to line 2 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to 15). Kind 0 and values above 15 use the default row.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectPromptTextGroupFour

```c
s32 Pak_SelectPromptTextGroupFour(struct MenuBuildEntry *field);
```

Points a dialog row at the fourth message line of the active pak prompt kind.

Behavior:

- Sets field->text to line 3 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to 15). Kind 0 and values above 15 use the default row.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectPromptTextGroupFive

```c
s32 Pak_SelectPromptTextGroupFive(struct MenuBuildEntry *field);
```

Points a dialog row at the fifth message line of the active pak prompt kind.

Behavior:

- Sets field->text to line 4 of the g_pakPromptLineCells row that matches g_controllerPakPromptKind (0 to 15). Kind 0 and values above 15 use the default row.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectModalPromptLabel

```c
s32 Pak_SelectModalPromptLabel(struct MenuBuildEntry *field);
```

Points the modal prompt row at the label of the active pak prompt kind.

Behavior:

- Sets field->text to g_SelectModalPromptLabelEmptyText when g_controllerPakPromptKind is 8 and to g_SelectModalPromptLabelStateOtherText otherwise.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_CheckOperationPakChange

```c
s32 Pak_CheckOperationPakChange(struct Shared_PakMenu *record);
```

Watches for a controller pak change while an operation prompt is open and reports when the prompt was handled.

Behavior:

- While g_pakNamePromptAccepted is 0 and the menu channel is not -1, peeks the channel's pak change state. On a change it calls Snapshot_CheckStatusPrompt (not quiet, so it may open a status dialog) and latches g_pakNamePromptAccepted to 1 if that returns nonzero.

Parameters:

- `record`: Pak menu. record->owner MUST be valid when g_pakUseScannedChannel is zero.

Returns: g_pakNamePromptAccepted: 1 once a status check has reported a problem, otherwise 0.

### Pak_EnableOperationHeading

```c
void Pak_EnableOperationHeading(void);
```

Sets up the operation prompt to use its alternate heading and description.

Behavior:

- Clears g_pakNamePromptAccepted and sets g_pakAlternateNameSelected to 1.

### Pak_DisableOperationHeading

```c
void Pak_DisableOperationHeading(void);
```

Sets up the operation prompt to use its normal heading and description.

Behavior:

- Clears g_pakNamePromptAccepted and g_pakAlternateNameSelected.

### Pak_SelectOperationHeading

```c
s32 Pak_SelectOperationHeading(struct MenuBuildEntry *field);
```

Points the heading row of the operation prompt at the variant chosen when the prompt was set up.

Behavior:

- Sets field->text to g_pakAlternateOperationHeadingLabel when g_pakAlternateNameSelected is nonzero and to g_pakOperationHeadingLabel otherwise.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_SelectOperationDescription

```c
s32 Pak_SelectOperationDescription(struct MenuBuildEntry *field);
```

Points the description row of the operation prompt at the variant chosen when the prompt was set up.

Behavior:

- Sets field->text to g_pakAlternateOperationDescriptionLabel when g_pakAlternateNameSelected is nonzero and to g_pakOperationDescriptionLabel otherwise.

Parameters:

- `field`: Menu entry whose text pointer is set. MUST be valid.

Returns: Always 0.

### Pak_FormatOperationChannelLabel

```c
s32 Pak_FormatOperationChannelLabel(struct Field *field, Shared_PakMenu *pThis);
```

Writes the label that names the controller channel of a pak operation (EU builds).

Behavior:

- The channel is g_introSelectedItem if g_pakUseScannedChannel is set, else the owner's controllerPort. With g_pakAlternateNameSelected set, shows g_pakAlternateChannelLabelTexts; otherwise selects the channel label and writes channel + 1 over the last two characters of its line for g_gameSettings.language.

Parameters:

- `field`: Row whose text is set. MUST be valid.
- `pThis`: Pak menu. When g_pakUseScannedChannel is zero, it and its owner MUST be valid.

Returns: Always 0.

Note: The number is written into the shared label text in place.

### Pak_FormatOperationChannelLabel

```c
s32 Pak_FormatOperationChannelLabel(LayeredText *field, struct Shared_PakMenu *holder);
```

Writes the label that names the controller channel of a pak operation (non-EU builds).

Behavior:

- The channel is g_introSelectedItem if g_pakUseScannedChannel is set, else the owner's controllerPort. With g_pakAlternateNameSelected set, shows g_pakAlternateChannelLabelTexts; otherwise selects the channel label and writes channel + 1 over the last two characters of its line.

Parameters:

- `field`: Row whose text is set. MUST be valid.
- `holder`: Pak menu. When g_pakUseScannedChannel is zero, it and its owner MUST be valid.

Returns: Always 0.

Note: The number is written into the shared label text in place.

---

## Related

- Uses: [menu_createmenufromparameters](../../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../../Include/Menu/pak_load.md)
- Used By: none
- Related Blobs: none
