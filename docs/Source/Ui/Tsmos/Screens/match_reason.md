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

Starts the frontend and opens the match results screen.

Behavior:

- Initializes the frontend menus (the European variant on EU), turns frontend controller handling off and switches to screen 17.

### Frontend_ContinueCupOrOpenResults

```c
void Frontend_ContinueCupOrOpenResults(void);
```

Continues a running cup with its next stage, or opens the scenario setup screen.

Behavior:

- Clears the capture the flag and frag tag switches. When a cup is selected and a new stage can be drawn it starts the match; otherwise it switches to screen 20.

### Frontend_OpenControllerModeResults

```c
void Frontend_OpenControllerModeResults(void);
```

Clears the match mode switches and switches to screen 15.

Behavior:

- Clears the capture the flag and frag tag switches, then switches screens.

### Frontend_GetMatchEndReason

```c
s32 Frontend_GetMatchEndReason(void);
```

Original bug: The score limit is tested before the Frag Tag limit and always passes for Frag Tag, so the tag limit reason is never returned and results rank by frags instead of tags.

Determines why the finished match ended.

Behavior:

- Tests in order: time up (laps setting positive and the first rule's time limit at 0), score limit, then the point target for result mode kind 0 or the tag limit for kind 1.

Returns: MATCH_END_TIME_UP, MATCH_END_SCORE_LIMIT, MATCH_END_TAG_LIMIT or MATCH_END_POINT_TARGET; when none applies, 1 if the first rule's lastStanding is 1 and 0 otherwise.

### Frontend_AwardResultAchievements

```c
void Frontend_AwardResultAchievements(void);
```

Awards the match achievements to each listed human player.

Behavior:

- For each of the 8 result entries that names a player without the locked byte set, grants the newly earned achievements, records up to two in the screen's icons row and updates the player's unlock tiers.

### Frontend_AwardResultMilestones

```c
void Frontend_AwardResultMilestones(void);
```

Awards the stage milestone to each listed human player.

Behavior:

- For each listed player without the locked byte set, awards the milestone, stores the result in the screen's selection, awards the all milestones achievement into the player's icons row and updates the unlock tiers.

Note: Each player overwrites selection, so it holds the result of the last one processed, even when an earlier player earned the milestone.

### Frontend_DrawResultSelectionPreview

```c
void Frontend_DrawResultSelectionPreview(void);
```

Draws the awarded item's model preview over the results screen.

Behavior:

- Acts only when selection is not -1 and dirty is set. Draws the preview with model fill enabled at the badge alpha, then turns fill off and restores the default alpha.

### Frontend_ShowResultRankBadge

```c
void Frontend_ShowResultRankBadge(s32 player, s32 kind, unsigned short group);
```

Pointer hazard: The group and item lookups are not checked for null.

Shows a player's badge in one row of a badge group.

Behavior:

- Shows the row's item with alpha 150 and sets its frame from the player's byte at offset 0x92: 0 to 4 give frames 99, 98, 97, 95 and 96; any other value hides the item again.

Parameters:

- `player`: player index into g_playerSettings.
- `kind`: result row 0 to 3; other values use row 0.
- `group`: resource id of the group holding the four row items.

### Frontend_HideResultBadgeGroup

```c
void Frontend_HideResultBadgeGroup(s32 screenAddress);
```

Hides the four row badges of one badge group.

Behavior:

- Looks the group up in the results window and clears the visible flag of its four items.

Parameters:

- `screenAddress`: resource id of the group; only the low 16 bits are used.

### Frontend_DestroyMatchResults

```c
s32 Frontend_DestroyMatchResults(void);
```

Releases the results screen state.

Behavior:

- Frees g_matchResultBadgeScreen and clears the pointer.

Returns: always 0.

### Frontend_UpdateMatchResultsTransition

```c
s32 Frontend_UpdateMatchResultsTransition(void *window, void *eventKind, s32 event);
```

Runs the results screen's sliding image transition and acts when it completes.

Behavior:

- Acts only for event 1. While no transition is running it draws the award preview. Otherwise it draws and advances the image; on completion with active 1 (opening) it requests screen mode 0, shows the window, rebuilds the actor and player pools empty, loads level 0 and sets a frontend status word to 8. With active 0 (leaving) it hides the window, consumes the event, clears the replay and exit flags and then starts the next cup stage, or switches to screen 20, or to screen 15 when a controller mode is set.

Parameters:

- `window`: root widget of the results screen.
- `eventKind`: not read.
- `event`: draw pass value of the screen draw event; only 1, the pass after drawing, acts.

Returns: always 0.

### Frontend_HandleResultsConfirmation

```c
s32 Frontend_HandleResultsConfirmation(s32 context);
```

Focuses the results screen's default button once, then applies the reply of a sub screen opened from it.

Behavior:

- Does nothing while a video mode change is counting down. The first time, focuses the confirm element, or the fallback when the confirm element's list has flag 0x100, and turns controller handling on. When a reply is ready it is consumed: a screen number hides the stored widget, stops the preview and switches there; -1 shows both again.

Parameters:

- `context`: root widget of the results screen.

Returns: always 0.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [gameplay_settings](../../../../Include/Common/gameplay_settings.md), [level_goal](../../../../Include/Common/level_goal.md), [statepair](../../../../Include/Common/statepair.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [types](../../../../Include/types.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
