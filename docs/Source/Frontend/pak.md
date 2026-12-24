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

Picks the controller channel a pak menu acts on.

Behavior:

- Returns g_introSelectedItem while g_pakUseScannedChannel is set, and otherwise the controller port of the menu's owner. Changes no state.

Parameters:

- `record`: pak menu record; its owner MUST be valid when no scanned channel is in use.

Returns: the controller channel.

### Pak_OpenPakChannel

```c
s32 Pak_OpenPakChannel(s32 entry, Shared_PakMenu *menu);
```

Checks the pak on the menu's channel and opens the dialog that follows from the result.

Behavior:

- Calls Snapshot_CheckStatusPrompt quietly. A nonzero result sets g_pakMenuPromptAccepted and opens the menu's dialog text; zero opens g_pakChannelFallbackDialogText with the dialog text as its extra argument. Both open in the shared message list.

Parameters:

- `entry`: unused.
- `menu`: pak menu; its owner MUST be valid when no scanned channel is in use.

Returns: always 1.

### Pak_OpenPakStatusPrompt

```c
s32 Pak_OpenPakStatusPrompt(void *menuContext, Shared_PakMenu *menu);
```

Accepts the pak prompt and opens the menu's dialog for the pak on its channel.

Behavior:

- Sets g_pakMenuPromptAccepted, then calls Snapshot_CheckStatusPrompt quietly. A nonzero result opens the dialog in the player's camera message list, or the shared list without a player; zero opens it in the shared list.

Parameters:

- `menuContext`: unused.
- `menu`: pak menu; its owner MUST be valid when no scanned channel is in use.

Returns: always 1.

### Pak_CancelPakAction

```c
s32 Pak_CancelPakAction(s32 entry, MenuBuildState *action);
```

Backs out of a pak action by requesting a new pak scan or reopening the action's dialog.

Behavior:

- Sets g_pakPlayerMessagePending and clears g_pakCancelStateWord. In scanned-channel mode it sets g_pakRecheckRequested; otherwise it opens the dialog in the action's extraArgument, in the player's camera message list or the shared list without a player.

Parameters:

- `entry`: unused.
- `action`: pak action record giving the player, input and dialog definition.

Returns: always 1.

### Pak_SelectPakLoadHeading

```c
s32 Pak_SelectPakLoadHeading(struct MenuBuildEntry *field);
```

Chooses the heading text of a pak dialog.

Behavior:

- Sets the field's text to g_pakStatusPrimaryLabel while g_pakProfileLoadActive is set, and to g_pakStatusSecondaryLabel otherwise.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Pak_CheckPakActionChange

```c
s32 Pak_CheckPakActionChange(struct Shared_PakMenu *record);
```

Watches the menu's controller channel for a pak change and latches when the new pak raises a status problem.

Behavior:

- While g_frontendPakPromptAccepted is clear and the channel is not -1, a pak change runs Snapshot_CheckStatusPrompt with prompts allowed, which may open a dialog. A nonzero result sets g_frontendPakPromptAccepted.

Parameters:

- `record`: pak menu; its owner MUST be valid when no scanned channel is in use.

Returns: the g_frontendPakPromptAccepted flag.

### Pak_SelectPakOperationZero

```c
void Pak_SelectPakOperationZero(void);
```

Selects pak operation stage 0 and re-arms the pak change prompt.

Behavior:

- Writes 0 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.

### Pak_SelectPakOperationOne

```c
void Pak_SelectPakOperationOne(void);
```

Selects pak operation stage 1 and re-arms the pak change prompt.

Behavior:

- Writes 1 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.

### Pak_SelectPakOperationTwo

```c
void Pak_SelectPakOperationTwo(void);
```

Selects pak operation stage 2 and re-arms the pak change prompt.

Behavior:

- Writes 2 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.

### Pak_SelectPakOperationThree

```c
void Pak_SelectPakOperationThree(void);
```

Selects pak operation stage 3 and re-arms the pak change prompt.

Behavior:

- Writes 3 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.

### Pak_SelectPakOperationFour

```c
void Pak_SelectPakOperationFour(void);
```

Selects pak operation stage 4 and re-arms the pak change prompt.

Behavior:

- Writes 4 to g_frontendResourceLoadStage and clears g_frontendPakPromptAccepted.

### Pak_SelectPakOperationTextOne

```c
s32 Pak_SelectPakOperationTextOne(struct MenuBuildEntry *field);
```

Shows the first text line that describes the current pak operation stage.

Behavior:

- Sets the field's text to the first label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Frontend_SelectPakOperationTextTwo

```c
s32 Frontend_SelectPakOperationTextTwo(struct MenuBuildEntry *field);
```

Shows the second text line that describes the current pak operation stage.

Behavior:

- Sets the field's text to the second label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Frontend_SelectPakOperationTextThree

```c
s32 Frontend_SelectPakOperationTextThree(struct MenuBuildEntry *field);
```

Shows the third text line that describes the current pak operation stage.

Behavior:

- Sets the field's text to the third label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Frontend_SelectPakOperationTextFour

```c
s32 Frontend_SelectPakOperationTextFour(struct MenuBuildEntry *field);
```

Shows the fourth text line that describes the current pak operation stage.

Behavior:

- Sets the field's text to the fourth label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Frontend_SelectPakOperationTextFive

```c
s32 Frontend_SelectPakOperationTextFive(struct MenuBuildEntry *field);
```

Shows the fifth text line that describes the current pak operation stage.

Behavior:

- Sets the field's text to the fifth label of the g_pakOperationStateLabels row for g_frontendResourceLoadStage (0 to 4). Any other stage uses the stage 0 row.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

### Frontend_SelectPakConfirmationLabel

```c
s32 Frontend_SelectPakConfirmationLabel(struct MenuBuildEntry *field);
```

Chooses the action label that fits the current pak operation stage.

Behavior:

- Sets the field's text to g_pakConfirmationActiveLabel for stages 1 and 2 of g_frontendResourceLoadStage, and to g_pakConfirmationDefaultLabel for every other value.

Parameters:

- `field`: menu entry that receives the text.

Returns: always 0.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
