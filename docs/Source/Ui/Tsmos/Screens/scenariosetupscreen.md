<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakinterfacescreen.md) | [Up](../../../../Home.md) | [Next](../Smp/linked.md)

# scenariosetupscreen

Source: `Include/Ui/Tsmos/Screens/scenariosetupscreen.h`, `Source/Ui/Tsmos/Screens/scenariosetupscreen.c`

## Data

### struct ArenaCatalogueEntry

```c
struct ArenaCatalogueEntry
```

One arena of the scenario setup catalogue.

Behavior:

- Names the widget of an arena entry so the setup screen can show, hide and select it.

### struct MenuTransitionSignal

```c
struct MenuTransitionSignal
```

Selection and trigger words of a menu transition event.

Behavior:

- Carries which entry was chosen and what triggered the change, so a screen transition handler can react.

## Functions

### previewModelImage

```c
static inline s32 previewModelImage(void);
```

Returns the image word of the cooperative talisman acquired item text, localized by language in the PAL builds.

Returns: The image word.

### resultsNumberFormat

```c
static inline const char *resultsNumberFormat(void);
```

Returns the format string for a result number.

Returns: The format string.

### resultsPercentFormat

```c
static inline const char *resultsPercentFormat(void);
```

Returns the format string for a result percentage.

Returns: The format string.

### resultsRankText

```c
static inline char *resultsRankText(s32 rank);
```

Returns the rank text of a result row.

Parameters:

- `rank`: Rank index.

Returns: The rank text, per language in the PAL builds.

### setupRes

```c
static inline s32 setupRes(s32 id);
```

Converts a US resource id of the setup screen to the id of the built version.

Behavior:

- Pure function.

Parameters:

- `id`: resource id in the US layout.

Returns: id + 4 on EU-X, otherwise id.

### ScenarioSetup_UpdateSetupTransition

```c
s32 ScenarioSetup_UpdateSetupTransition(void *root, s32 unusedEventId, s32 phaseStep);
```

Advances the setup screen's state machine by one update.

Behavior:

- First applies a ready sub screen reply: a screen number switches to it, -1 restores the widgets and fades the catalogue back in. Then by state: 1 slides the panels in, 4 waits for the title flicker, 9 fades the catalogue in, 3 (main) turns controller handling on once and pulses the selected item while no reply is pending, 5 and 2 slide the panels out and switch to screen 8, and 8 fades the catalogue out and posts screen 11 as the reply. State changes play sounds.

Parameters:

- `root`: root widget of the screen.
- `unusedEventId`: not read.
- `phaseStep`: ticks since the previous update, added to the pulse phase in state 3.

Returns: always 0.

### ScenarioSetup_UpdateSetupTransitionDe

```c
s32 ScenarioSetup_UpdateSetupTransitionDe(void *root, s32 eventKind, s32 delta);
```

Advances the German build's setup screen state machine by one update.

Behavior:

- First applies a ready sub screen reply: a screen number switches to it, -1 restores the widgets and fades the catalogue back in. Then by state: 1 slides the panels in, 4 waits for the title flicker, 9 fades the catalogue in, 3 (main) turns controller handling on once and pulses the selected item while no reply is pending, 5 and 2 slide the panels out and switch to screen 8, and 8 fades the catalogue out and posts screen 11 as the reply. State changes play sounds.

Parameters:

- `root`: root widget of the screen.
- `eventKind`: not read.
- `delta`: ticks since the previous update, added to the pulse phase in state 3.

Returns: always 0.

### map_category

```c
static inline int map_category(int mode);
```

Maps a screen catalogue category to its cup index.

Behavior:

- Pure function.

Parameters:

- `mode`: catalogue category 0 to 3.

Returns: 2, 3, 1 or 0 for categories 0 to 3; 0 for any other value.

### ScenarioSetup_SetCatalogueAlpha

```c
void ScenarioSetup_SetCatalogueAlpha(s32 alpha);
```

Sets the alpha of every catalogue entry widget of all four categories.

Behavior:

- For each entry, sets the alpha of its widget and of its second widget when it has one, and shows them from alpha 12 while hiding them below it.

Parameters:

- `alpha`: alpha 0 to 255.

### ScenarioSetup_RefreshSelectedArenaLabel

```c
void ScenarioSetup_RefreshSelectedArenaLabel(void);
```

Points the setup screen at the selected entry's widget and updates the arena name label.

Behavior:

- Stores the entry widget in item. Entry 0 shows the cup title, others the level name in upper case. Then releases the cinema sequence context. An unknown category does nothing.

### ScenarioSetup_StartSelectedScenario

```c
void ScenarioSetup_StartSelectedScenario(void);
```

Commits the selected entry as the next stage and posts screen 21 as the reply.

Behavior:

- Hides the catalogue and setup widgets, stores cup index and arena as the selected stage, and clears the played stage bits. Entry 0 selects the cup, resets its stage count and draws a random first stage; any other entry clears the cup selection and stores the entry number as the stage count.

### cup_stages

```c
static inline s32 cup_stages(s32 cup);
```

Returns the number of catalogue entries of a cup, counting its cup entry.

Behavior:

- Pure function.

Parameters:

- `cup`: cup index 0 to 3.

Returns: 5, 7, 17 or 11 for cups 0 to 3; 0 for any other value.

### stage_arena

```c
static inline s32 stage_arena(s32 cup, s32 stage);
```

Looks up the arena value of one stage of a cup.

Behavior:

- Finds the cup's stage widget id among the 40 catalogue entries.

Parameters:

- `cup`: cup index 0 to 3.
- `stage`: entry number within the cup, with 0 treated as 1; MUST be below the cup's entry count.

Returns: the matching entry's arena value; 0 for an unknown cup or an id not in the catalogue.

### ScenarioSetup_StartRandomCupStage

```c
s32 ScenarioSetup_StartRandomCupStage(void);
```

Draws an unplayed stage of the selected cup and stores it as the next stage.

Behavior:

- Picks random stage numbers until one is unplayed, marks it, increments the cup's stage count and records the selected stage.

Returns: 1 when a stage was selected; 0 when the cup is complete or none is selected.

Note: After 15001 draws it gives up and uses the last number drawn, even if already played.

### ScenarioSetup_IsCupSelected

```c
s32 ScenarioSetup_IsCupSelected(void);
```

Tells whether a cup is being played.

Behavior:

- Reads g_scenarioCupProgress.

Returns: 1 when the cup index is not -1, otherwise 0.

### ScenarioSetup_IsCupComplete

```c
s32 ScenarioSetup_IsCupComplete(void);
```

Tells whether the selected cup has no stage left to play.

Behavior:

- Compares the stage count with the cup's entry count less one.

Returns: 1 when all stages were played or the cup index is negative, otherwise 0.

### ScenarioSetup_ReturnResultsGateTrue

```c
s32 ScenarioSetup_ReturnResultsGateTrue(void);
```

Constant gate read by the results screen.

Behavior:

- No side effects.

Returns: always 1.

### ScenarioSetup_SetCupCategory

```c
void ScenarioSetup_SetCupCategory(s32 value);
```

Stores the selected cup index.

Behavior:

- Writes g_scenarioCupProgress.index.

Parameters:

- `value`: cup index 0 to 3, or -1 for no cup.

### ScenarioSetup_SetCupStageCount

```c
void ScenarioSetup_SetCupStageCount(s32 value);
```

Stores the cup's stage count.

Behavior:

- Writes g_scenarioCupProgress.stages.

Parameters:

- `value`: stage count.

### ScenarioSetup_LoadSetupArenaLabel

```c
void ScenarioSetup_LoadSetupArenaLabel(void);
```

Updates the arena name label for the current selection.

Behavior:

- Entry 0 shows the cup title, others the level name in upper case; the text is stored in the setup screen and the label points at it.

### ScenarioSetup_HideSetupCatalogue

```c
void ScenarioSetup_HideSetupCatalogue(void);
```

Hides the whole arena catalogue.

Behavior:

- Hides every catalogue widget and sets their alpha to 0.

### ScenarioSetup_HideArenaCatalogueWidgets

```c
void ScenarioSetup_HideArenaCatalogueWidgets(void);
```

Hides the widgets of all 40 catalogue entries.

Behavior:

- Clears the visible flag of each entry's widget and of its second widget when it has one.

### ScenarioSetup_GetCategoryEntryCount

```c
int ScenarioSetup_GetCategoryEntryCount(int index);
```

Returns the number of entries of a cup's catalogue list, counting the cup entry.

Behavior:

- Pure function.

Parameters:

- `index`: cup index 0 to 3.

Returns: 5, 7, 17 or 11 for 0 to 3; 0 for any other value.

### ScenarioSetup_ResolveArenaFromSelection

```c
s32 ScenarioSetup_ResolveArenaFromSelection(s32 gameMode, s32 arenaSelection);
```

Looks up the arena value of a selected catalogue entry.

Behavior:

- Finds the entry's widget id among the 40 catalogue entries.

Parameters:

- `gameMode`: cup index 0 to 3.
- `arenaSelection`: entry number, with 0 (the cup entry) treated as 1.

Returns: the arena value; 0 for an unknown cup or an id not in the catalogue.

### ScenarioSetup_CategoryToList

```c
s32 ScenarioSetup_CategoryToList(s32 category);
```

Maps a screen catalogue category to its cup index.

Behavior:

- Pure function.

Parameters:

- `category`: catalogue category 0 to 3.

Returns: 2, 3, 1 or 0 for categories 0 to 3; 0 for any other value.

### ScenarioSetup_ReturnSetupEventZero

```c
s32 ScenarioSetup_ReturnSetupEventZero(void);
```

Event handler that does nothing.

Behavior:

- No side effects.

Returns: always 0.

### ScenarioSetup_ResetSelectionIndicators

```c
void ScenarioSetup_ResetSelectionIndicators(void);
```

Shows the two selection indicator widgets at full alpha.

Behavior:

- Sets both to alpha 255 and visible, and clears reservedWord3 of the setup screen.

### ScenarioSetup_ClearFlagBits

```c
void ScenarioSetup_ClearFlagBits(void);
```

Pointer hazard: The played array is 4 bytes, so bits 32 to 39 land one byte past it.

Forgets which cup stages were played.

Behavior:

- Writes 40 played bits as 0.

### ScenarioSetup_CloseSetupScreen

```c
s32 ScenarioSetup_CloseSetupScreen(void);
```

Releases the scenario setup screen.

Behavior:

- Frees the screen state, turns frontend controller handling on, releases the options scene and clears g_setupScreen.

Returns: always 0.

### ScenarioSetup_ReturnSetupEventZeroAlt

```c
s32 ScenarioSetup_ReturnSetupEventZeroAlt(void);
```

Screen ready handler that does nothing.

Behavior:

- No side effects.

Returns: always 0.

### ScenarioSetup_BeginSetupConfirmation

```c
s32 ScenarioSetup_BeginSetupConfirmation(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

Starts the fade out to screen 11 on a first press of C up.

Behavior:

- Acts only in state 3 with no reply pending, for a payload from controller source 3 and button 0. Consumes the event, enters state 8, sets the catalogue to alpha 65, hides the selection widgets, dims one widget and plays a sound.

Parameters:

- `element`: not read.
- `eventId`: not read.
- `eventPayload`: packed controller source (high 16 bits) and device.
- `eventValue`: button id of the press.

Returns: always 0.

### ScenarioSetup_SelectPreviousCatalogueItem

```c
s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event);
```

Moves the arena selection one entry back within the category.

Behavior:

- Always consumes the event. In category 0 entries 11 and above step upward, mirroring the second row. On a change plays a sound, resets the indicators and pulse, and updates the label; on reaching entry 0 also shows the cup marker and the category's preview model.

Parameters:

- `element`: not read.
- `eventId`: not read.
- `eventPayload`: not read.
- `event`: 1 on a new press of the direction; other values do not move.

Returns: always 0.

### ScenarioSetup_SelectNextSetupItem

```c
s32 ScenarioSetup_SelectNextSetupItem(void *element, void *eventId, void *eventPayload, s32 event);
```

Moves the arena selection one entry forward within the category.

Behavior:

- Always consumes the event. In category 0 entries 11 and above step downward to entry 11 at the lowest, and entry 10 does not advance. On a change plays a sound, resets the indicators and pulse, updates the label and switches which selection widgets are shown.

Parameters:

- `element`: not read.
- `eventId`: not read.
- `eventPayload`: not read.
- `event`: 1 on a new press of the direction; other values do not move.

Returns: always 0.

### ScenarioSetup_SelectPreviousCatalogueCategory

```c
s32 ScenarioSetup_SelectPreviousCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

Moves to the previous arena category.

Behavior:

- Always consumes the event. In category 0, entries 5 to 10 instead jump to entry 21 - selection when it exists. On a change plays a sound, resets the indicators and pulse, clamps the selection to the category, updates the label and, for entry 0, the preview model and cup marker.

Parameters:

- `element`: not read.
- `eventId`: not read.
- `eventPayload`: not read.
- `event`: 1 on a new press of the direction; other values do not move.

Returns: always 0.

### ScenarioSetup_SelectNextCatalogueCategory

```c
s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

Moves to the next arena category.

Behavior:

- Always consumes the event. Category 3 does not move; in category 0, entries 11 and above instead jump to entry 21 - selection. On a change plays a sound, resets the indicators and pulse, clamps the selection to the category, updates the label and, for entry 0, the preview model and cup marker.

Parameters:

- `element`: not read.
- `eventId`: not read.
- `eventPayload`: not read.
- `event`: 1 on a new press of the direction; other values do not move.

Returns: always 0.

### ScenarioSetup_EndSetupInput

```c
s32 ScenarioSetup_EndSetupInput(void);
```

Starts leaving the setup screen.

Behavior:

- Consumes the event. In state 3 enters state 5 with a countdown of 4.

Returns: always 0.

### ScenarioSetup_RefreshSetupScreen

```c
s32 ScenarioSetup_RefreshSetupScreen(void);
```

Confirms the selected scenario.

Behavior:

- In state 3 calls ScenarioSetup_StartSelectedScenario; the event is not marked handled.

Returns: always 0.

### ScenarioSetup_DispatchCatalogueEvent

```c
s32 ScenarioSetup_DispatchCatalogueEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Screen handler that runs the first table entry matching the event and widget id.

Behavior:

- Scans the catalogue handler table until a null handler. An entry matches when its event equals eventId and its id equals the widget's resource id or is 30000.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event code.
- `eventData0`: first payload word, passed on.
- `eventData1`: second payload word, passed on.
- `eventData2`: third payload word, passed on.

Returns: the matching handler's result; 0 when none matches.

### ScenarioSetup_OpenResultsScreen

```c
s32 ScenarioSetup_OpenResultsScreen(void *root);
```

Original bug: The wrong end reason from Frontend_GetMatchEndReason makes a won Frag Tag trial report failure and withholds its medal.

Pointer hazard: The allocation is neither checked nor cleared, and mode is only written for controller modes 0 and 2.

Builds the results screen of a finished match: ranks the players, grants awards and fills the rows.

Behavior:

- Allocates g_matchResultBadgeScreen (816 bytes), starts the opening image transition, accumulates player statistics and sorts the players. Controller mode 0 updates counters and achievements; mode 2 awards milestones when the humans won. Shows the rows, the failure text or the award preview, wraps the buttons, sets headings and level name, and turns controller handling off.

Parameters:

- `root`: root widget of the results screen.

Returns: always 0.

### ScenarioSetup_FillResultRows

```c
void ScenarioSetup_FillResultRows(void);
```

Fills the up to four visible player rows of the results screen, starting at the scroll position.

Behavior:

- Hides all rows, then per row shows portrait, name, rank title, two score columns, a team badge or hit percentage, a team badge or mode counter, and up to two achievement badges for human players. Computer players' names are upper cased in place in their settings record.

### resultsGame

```c
static inline Shared_Game *resultsGame(void);
```

Returns the game settings record.

Behavior:

- No side effects.

Returns: address of g_gameSettings.

### levelGoal

```c
static inline LevelGoal *levelGoal(void);
```

Returns the current result mode record.

Behavior:

- No side effects.

Returns: address of g_currentResultMode.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

Returns the match status counters.

Behavior:

- No side effects.

Returns: address of the counters block in g_gameSettings.

### resultsTeamTotal

```c
static inline s32 resultsTeamTotal(s32 group);
```

Returns a team's total for the current result mode.

Behavior:

- Reads the status counters.

Parameters:

- `group`: team index 0 to 4.

Returns: counts[group] in result mode kind 0, otherwise scores[group].

### playerSettings

```c
static inline Shared_PlayerSettingsRecord *playerSettings(void);
```

Returns the player settings array of the game settings.

Behavior:

- No side effects.

Returns: the first player settings record.

### ScenarioSetup_SortResultsPlayers

```c
void ScenarioSetup_SortResultsPlayers(void);
```

Lists the enabled players on the results screen in ranking order.

Behavior:

- Rebuilds players and count and resets the scroll position. Result mode kinds 0 and 3 order teams by total, then players by team total and, within a team, by the end reason's score. Other kinds order players by that score. Ties fall back to the score field.

### ScenarioSetup_HideResultCatalogueWidgets

```c
void ScenarioSetup_HideResultCatalogueWidgets(void);
```

Hides all player rows and badges of the results screen.

Behavior:

- Hides the ten widgets of each of the four rows and both badge groups.

### ScenarioSetup_InitResultModelPreview

```c
void ScenarioSetup_InitResultModelPreview(void);
```

Shows the awarded item's model preview on the results screen.

Behavior:

- Does nothing when selection is -1. Otherwise shows the preview item at alpha 175 with its caption text, sets the preview's scale, offset, rotation and spin speed and loads the model.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [match_getresulttext](../../../../Include/Achieve/match_getresulttext.md), [level_goal](../../../../Include/Common/level_goal.md), [menulistscreen](../../../../Include/Common/menulistscreen.md), [player_join_requests](../../../../Include/Common/player_join_requests.md), [runtime_declarations](../../../../Include/Common/runtime_declarations.md), [self](../../../../Include/Common/self.md), [archivedata](../../../../Include/Frontend/archivedata.md), [results_setup_text](../../../../Include/Frontend/results_setup_text.md), [player_slots](../../../../Include/Multi/player_slots.md), [rangenode](../../../../Include/Render/rangenode.md), [scenariosetupscreen_layouts](../../../../Include/Ui/Tsmos/Screens/scenariosetupscreen_layouts.md), [types](../../../../Include/types.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: [screens](../screens.md), [Source/frontend](../../../frontend.md)
- Related Blobs: none
