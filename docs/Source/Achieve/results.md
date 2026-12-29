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

Opens the level results screen.

Behavior:

- MUST allocate the preview state, start the background transition, record the finished level and grant its unlocks. MUST fill the level name, mode heading and status lines. Changes profile records and widget states.

Parameters:

- `menu`: menu widget that hosts the screen; MUST outlive it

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

Restarts the results preview selection.

Behavior:

- MUST set the model of the first two preview rows to -1 and the selected row to 0 in the open preview state, which MUST be allocated.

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

Runs one event of the results preview and menu image.

Behavior:

- MUST act only on event 1. While the image is in transition it MUST draw and advance it, and once complete it MUST leave by the stored choice. MAY reload the level or switch screens.

Parameters:

- `window`: menu window of the screen
- `callbackContext`: unused
- `event`: event code; only 1 is handled

Returns: Always 0.

### Achieve_UpdateResultSelectionMessage

```c
s32 Achieve_UpdateResultSelectionMessage(void *window);
```

Runs the results selection message each frame.

Behavior:

- MUST focus a control once, choosing by build and by whether the human won. On a reply it MUST switch screen for a chosen target and otherwise re-enable the item. Does nothing while a message stage is pending.

Parameters:

- `window`: menu window holding the result controls

Returns: Always 0.

### Achieve_HandleResultsMenuChoice

```c
s32 Achieve_HandleResultsMenuChoice(void);
```

Handles the focused results menu choice.

Behavior:

- MUST ignore the choice while the image is in transition. Hide MUST restart the transition, back MUST return to the previous screen and leave MUST end the results. MUST mark the event handled.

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

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [achieve_advanceresultmodelpreview](../../Include/Achieve/achieve_advanceresultmodelpreview.md), [match_getresulttext](../../Include/Achieve/match_getresulttext.md), [characterselectionroot](../../Include/Common/characterselectionroot.md), [level_goal](../../Include/Common/level_goal.md), [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [stagepreset](../../Include/Common/stagepreset.md), [weapon_unlock_presets](../../Include/Common/weapon_unlock_presets.md), [archivedata](../../Include/Frontend/archivedata.md), [results_setup_text](../../Include/Frontend/results_setup_text.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [player_inventory](../../Include/Weapons/player_inventory.md), [types](../../Include/types.md), [menuimage](../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
