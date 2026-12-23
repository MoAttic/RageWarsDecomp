<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_qualifies.md) | [Up](../../Home.md) | [Next](../Ai/cbarrel.md)

# results

Source: `Source/Achieve/results.c`

## Data

None.

## Functions

### Results_CurrentGame

```c
static inline Shared_Game *Results_CurrentGame(void);
```

Returns the shared game settings record.

Returns: Pointer to g_gameSettings.

### Achieve_CreateResultsScreen

```c
s32 Achieve_CreateResultsScreen(MenuWidget *menu);
```

Opens the level results screen: allocates the preview state, records the finished level, unlocks level end achievements and fills the level name and status lines.

Behavior:

- The results screen shows the finished level with its name, status lines and the achievements the level unlocked.

Parameters:

- `menu`: Menu widget that hosts the results screen.

Returns: Always 0.

### Achieve_UpdatePlayerPreviewStats

```c
void Achieve_UpdatePlayerPreviewStats(void);
```

Fills the selected player's preview portrait, name, rank, kills, score, accuracy, mode value and optional badge.

Behavior:

- The results preview shows the selected player's portrait, name, rank, kills, score, accuracy and mode value.

### Achieve_ConfigureResultModelPreview

```c
void Achieve_ConfigureResultModelPreview(void);
```

Shows the selected preview row's model by setting its image widget, scale, offset and rotation, and resets the row's fade.

Behavior:

- The preview shows the selected reward's model at a scale and camera offset that fit it, and its fade starts over.

### Achieve_AdvanceResultModelPreview

```c
void Achieve_AdvanceResultModelPreview(void);
```

Draws the selected row's model preview and steps its fade in, hold and fade out states, then moves the selection on.

Behavior:

- The selected reward model is drawn each frame, fading in, holding, fading out and then handing the preview to the next reward.

### Achieve_OpenResultsFrontend

```c
void Achieve_OpenResultsFrontend(void);
```

Initializes the frontend menus, deactivates the controller state and switches to screen 18.

Behavior:

- The results screen opens with the controller state off.

### Achieve_SelectPostResultScreen

```c
void Achieve_SelectPostResultScreen(void);
```

Clears the capture flags and switches to the screen that follows the results by mode and level.

Behavior:

- After the results the game goes to the screen that matches the game mode and whether a human won a late level.

### CPlayerPreview_ResetSelectionMessageState

```c
void CPlayerPreview_ResetSelectionMessageState(void);
```

Resets the selection message state of the results preview screen to -1, -1 and 0.

Behavior:

- The selection message of the results preview starts over.

### CPlayerPreview_CloseSelectionMessageScreen

```c
s32 CPlayerPreview_CloseSelectionMessageScreen(void);
```

Frees the results preview screen object and clears its pointer.

Behavior:

- The results preview is released and no longer available.

Returns: Always 0.

### Achieve_ResultScreenReturnZero

```c
s32 Achieve_ResultScreenReturnZero(void);
```

Event handler placeholder that ignores the event.

Behavior:

- The results screen ignores the event.

Returns: Always 0.

### Achieve_UpdateResultsScreen

```c
s32 Achieve_UpdateResultsScreen(void *window, void *callbackContext, s32 event);
```

Handles event 1 for the results preview: advances the preview, then runs the menu image transition and acts on the final choice.

Behavior:

- The results screen runs its preview and menu image each frame, and a finished transition sends the game on by the player's choice.

Parameters:

- `window`: Menu window the screen runs in.
- `callbackContext`: Callback context, unused.
- `event`: Event code, only event 1 is handled.

Returns: Always 0.

### Achieve_UpdateResultSelectionMessage

```c
s32 Achieve_UpdateResultSelectionMessage(void *window);
```

Runs the results selection message each frame, focusing the first control and handling the selection reply.

Behavior:

- The results screen focuses a choice once, depending on version and whether the human won, and then reacts to the reply.

Parameters:

- `window`: Menu window holding the result screen controls.

Returns: Always 0.

### Achieve_HandleResultsMenuChoice

```c
s32 Achieve_HandleResultsMenuChoice(void);
```

Handles a results menu choice by restarting the transition, going back or leaving by the focused element.

Behavior:

- Hiding restarts the transition, going back returns to the previous screen and leaving ends the results.

Returns: Always 0.

### Achieve_AcknowledgeResultsEvent

```c
s32 Achieve_AcknowledgeResultsEvent(void);
```

Marks the current menu event as handled.

Behavior:

- The menu event counts as handled and nothing else changes.

Returns: Always 0.

### Achieve_DispatchResultsActorEvent

```c
s32 Achieve_DispatchResultsActorEvent(ActorDefinitionHeader *actor, s32 event, s32 itemId, s32 value, s32 context);
```

Calls the handler whose event id and kind match the event, where kind 30000 matches any actor kind.

Behavior:

- An event reaches the first results handler whose event id and actor kind match, or whose kind is the wildcard.

Parameters:

- `actor`: Actor definition header whose character is the kind to match.
- `event`: Event id to look up.
- `itemId`: Item id passed to the handler.
- `value`: Value passed to the handler.
- `context`: Context passed to the handler.

Returns: The handler's result, or 0 when no row matches.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [achieve_advanceresultmodelpreview](../../Include/Achieve/achieve_advanceresultmodelpreview.md), [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md), [match_getresulttext](../../Include/Achieve/match_getresulttext.md), [level_goal](../../Include/Common/level_goal.md), [player_join_requests](../../Include/Common/player_join_requests.md), [stagepreset](../../Include/Common/stagepreset.md), [archivedata](../../Include/Frontend/archivedata.md), [results_setup_text](../../Include/Frontend/results_setup_text.md), [Include/Menu/menu](../../Include/Menu/menu.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [defs](../Engine/defs.md), [menuimage](../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
