<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../tsmos_updatefrontend.md) | [Up](../../../../Home.md) | [Next](pakinterfacescreen.md)

# match_reason

Source: `Source/Ui/Tsmos/Screens/match_reason.c`

## Data

None.

## Functions

### Frontend_InitMatchResultsMenu

```c
void Frontend_InitMatchResultsMenu(void);
```

Initializes the frontend menus, deactivates the controller state and switches to screen 17.

Behavior:

- Opens the match results screen as the next frontend screen, with the controller state cleared.

### Frontend_ContinueCupOrOpenResults

```c
void Frontend_ContinueCupOrOpenResults(void);
```

Clears the capture the flag and frag tag switches, then starts the next cup stage when a cup is selected, otherwise switches to screen 20.

Behavior:

- Moves on after a match. A cup in progress starts its next stage and any other match opens the results screen.

### Frontend_OpenControllerModeResults

```c
void Frontend_OpenControllerModeResults(void);
```

Clears the capture the flag and frag tag switches and switches to screen 15.

Behavior:

- Opens the controller mode results screen after clearing the match mode switches.

### Frontend_GetMatchEndReason

```c
s32 Frontend_GetMatchEndReason(void);
```

Returns why the current match ended.

Behavior:

- Reports the cause that ended the last match, such as a score limit or a time limit, for the results screen to explain.

Returns: A MATCH_END_* reason, or the last standing flag when none applies.

Note: Retail bug: the score limit is tested before the Frag Tag tag limit and always passes for Frag Tag, so the tag limit reason is never reached and results rank by frags instead of tags.

### Frontend_AwardResultAchievements

```c
void Frontend_AwardResultAchievements(void);
```

Awards the match achievements and updates the unlock tiers of each player listed on the results screen.

Behavior:

- Grants the achievements earned in the match to the players on the results screen and refreshes their unlock tiers.

### Frontend_AwardResultMilestones

```c
void Frontend_AwardResultMilestones(void);
```

Awards the milestone completion of each listed player, stores the result as the selection and updates the unlock tiers.

Behavior:

- Records milestone completion for every listed player and makes that result the screen's selection.

### Frontend_DrawResultSelectionPreview

```c
void Frontend_DrawResultSelectionPreview(void);
```

When a selection exists and the preview is dirty, draws its model preview in fill mode at the badge alpha.

Behavior:

- Redraws the model preview of the selected result when it changed, and draws nothing without a selection.

### Frontend_ShowResultRankBadge

```c
void Frontend_ShowResultRankBadge(s32 player, s32 kind, unsigned short group);
```

Shows the badge item for a player's rank in a group, picking the item id by badge kind and the frame by rank.

Behavior:

- Reveals the badge that shows how a player ranked in a result group, using the frame that matches the rank.

Parameters:

- `player`: player index.
- `kind`: badge kind from 0 to 3.
- `group`: resource id of the group holding the badge items.

### Frontend_HideResultBadgeGroup

```c
void Frontend_HideResultBadgeGroup(s32 screenAddress);
```

Hides the four badge items of a result group.

Behavior:

- Hides all four rank badges of one result group.

Parameters:

- `screenAddress`: resource id of the group, in its low 16 bits.

### Frontend_DestroyMatchResults

```c
s32 Frontend_DestroyMatchResults(void);
```

Frees the match results screen and clears the pointer to it.

Behavior:

- Releases the match results screen so a later visit builds it fresh.

Returns: always zero.

### Frontend_UpdateMatchResultsTransition

```c
s32 Frontend_UpdateMatchResultsTransition(void *window, void *eventKind, s32 event);
```

On event 1, advances the results screen transition and, when it ends, either reloads the level resources for the next match or switches to screen 15 or 20.

Behavior:

- Runs the results screen exit transition each frame. When it ends the game reloads for the next match or returns to a results screen.

Parameters:

- `window`: root widget of the screen.
- `eventKind`: unused event identifier.
- `event`: event value, only 1 acts.

Returns: always zero.

### Frontend_HandleResultsConfirmation

```c
s32 Frontend_HandleResultsConfirmation(s32 context);
```

Opens the confirmation prompt once and then waits for its reply, either leaving through the chosen screen or showing the screen buttons again.

Behavior:

- Asks the player to confirm leaving the results and acts on the answer, either leaving or restoring the buttons.

Parameters:

- `context`: widget tree holding the confirmation message.

Returns: always zero.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [level_goal](../../../../Include/Common/level_goal.md), [statepair](../../../../Include/Common/statepair.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [types](../../../../Include/types.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
