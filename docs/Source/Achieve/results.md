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

Parameters:

- `menu`: Menu widget that hosts the results screen.

Returns: Always 0.

### Achieve_UpdatePlayerPreviewStats

```c
void Achieve_UpdatePlayerPreviewStats(void);
```

Fills the selected player's preview portrait, name, rank, kills, score, accuracy, mode value and optional badge.

### Achieve_ConfigureResultModelPreview

```c
void Achieve_ConfigureResultModelPreview(void);
```

Shows the selected preview row's model by setting its image widget, scale, offset and rotation, and resets the row's fade.

### Achieve_AdvanceResultModelPreview

```c
void Achieve_AdvanceResultModelPreview(void);
```

Draws the selected row's model preview and steps its fade in, hold and fade out states, then moves the selection on.

### Achieve_OpenResultsFrontend

```c
void Achieve_OpenResultsFrontend(void);
```

Initializes the frontend menus, deactivates the controller state and switches to screen 18.

### Achieve_SelectPostResultScreen

```c
void Achieve_SelectPostResultScreen(void);
```

Clears the capture flags and switches to the screen that follows the results by mode and level.

### CPlayerPreview_ResetSelectionMessageState

```c
void CPlayerPreview_ResetSelectionMessageState(void);
```

Resets the selection message state of the results preview screen to -1, -1 and 0.

### CPlayerPreview_CloseSelectionMessageScreen

```c
s32 CPlayerPreview_CloseSelectionMessageScreen(void);
```

Frees the results preview screen object and clears its pointer.

Returns: Always 0.

### Achieve_ResultScreenReturnZero

```c
s32 Achieve_ResultScreenReturnZero(void);
```

Event handler placeholder that ignores the event.

Returns: Always 0.

### Achieve_UpdateResultsScreen

```c
s32 Achieve_UpdateResultsScreen(void *window, void *callbackContext, s32 event);
```

Handles event 1 for the results preview: advances the preview, then runs the menu image transition and acts on the final choice.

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

Parameters:

- `window`: Menu window holding the result screen controls.

Returns: Always 0.

### Achieve_HandleResultsMenuChoice

```c
s32 Achieve_HandleResultsMenuChoice(void);
```

Handles a results menu choice by restarting the transition, going back or leaving by the focused element.

Returns: Always 0.

### Achieve_AcknowledgeResultsEvent

```c
s32 Achieve_AcknowledgeResultsEvent(void);
```

Marks the current menu event as handled.

Returns: Always 0.

### Achieve_DispatchResultsActorEvent

```c
s32 Achieve_DispatchResultsActorEvent(ActorDefinitionHeader *actor, s32 event, s32 itemId, s32 value, s32 context);
```

Calls the handler whose event id and kind match the event, where kind 30000 matches any actor kind.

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
