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

Maps a resource id of the scenario setup screen to the id used by the current version.

Parameters:

- `id`: resource id of the US layout.

Returns: the id, shifted by 4 on EU-X.

### ScenarioSetup_UpdateSetupTransition

```c
s32 ScenarioSetup_UpdateSetupTransition(void *root, s32 unusedEventId, s32 phaseStep);
```

Runs the scenario setup screen state machine each frame: handles the options dialog reply, slides the side panels, activates the controller and pulses the selected item.

Behavior:

- Drives the scenario setup screen each frame, sliding its panels and handling the options dialog reply.

Parameters:

- `root`: root widget of the screen.
- `unusedEventId`: unused event identifier.
- `phaseStep`: amount added to the pulse phase.

Returns: always zero.

### ScenarioSetup_UpdateSetupTransitionDe

```c
s32 ScenarioSetup_UpdateSetupTransitionDe(void *root, s32 eventKind, s32 delta);
```

Runs the German scenario setup screen state machine each frame: handles the options dialog reply, slides the side panels, activates the controller and pulses the selected item.

Behavior:

- Drives the German scenario setup screen each frame, sliding its panels and handling the options dialog reply.

Parameters:

- `root`: root widget of the screen.
- `eventKind`: unused event identifier.
- `delta`: amount added to the pulse phase.

Returns: always zero.

### map_category

```c
static inline int map_category(int mode);
```

Maps a game mode 0 to 3 to its catalogue category.

Parameters:

- `mode`: game mode.

Returns: the category, or 0 for an unknown mode.

### ScenarioSetup_SetCatalogueAlpha

```c
void ScenarioSetup_SetCatalogueAlpha(s32 alpha);
```

Shows or hides the catalogue widgets of every category and sets their alpha, showing them from alpha 12.

Behavior:

- Fades the arena catalogue in or out. Widgets stay hidden at low alpha and appear once it passes a small threshold.

Parameters:

- `alpha`: alpha applied to each catalogue widget.

### ScenarioSetup_RefreshSelectedArenaLabel

```c
void ScenarioSetup_RefreshSelectedArenaLabel(void);
```

Finds the selected arena's widget and sets the label to its level name in upper case, or the cup title for the first entry.

Behavior:

- Updates the arena name label to match the selected entry, or to the cup title for the cup entry.

### ScenarioSetup_StartSelectedScenario

```c
void ScenarioSetup_StartSelectedScenario(void);
```

Hides the catalogue widgets, stores the selected arena as the chosen stage and starts a random cup stage for the first entry or records the stage count.

Behavior:

- Commits the chosen arena as the stage to play. The cup entry begins a random cup stage instead.

### cup_stages

```c
static inline s32 cup_stages(s32 cup);
```

Gives the number of stages of a cup.

Parameters:

- `cup`: cup index 0 to 3.

Returns: the stage count, or 0 for an unknown cup.

### stage_arena

```c
static inline s32 stage_arena(s32 cup, s32 stage);
```

Finds the arena value of a stage of a cup in the catalogue widget pairs.

Parameters:

- `cup`: cup index 0 to 3.
- `stage`: stage index, with 0 treated as 1.

Returns: the arena value, or 0 when none matches.

### ScenarioSetup_StartRandomCupStage

```c
s32 ScenarioSetup_StartRandomCupStage(void);
```

Draws a random unplayed stage of the selected cup, marks it played, counts it and stores it as the selected stage.

Behavior:

- Picks a random stage of the selected cup that has not been played yet and selects it as the next stage.

Returns: 1 when a stage was started, or 0 when the cup is complete.

### ScenarioSetup_IsCupSelected

```c
s32 ScenarioSetup_IsCupSelected(void);
```

Tells whether a cup is selected.

Behavior:

- Answers whether the player picked a cup rather than a single arena.

Returns: nonzero when the cup index is not -1.

### ScenarioSetup_IsCupComplete

```c
s32 ScenarioSetup_IsCupComplete(void);
```

Tells whether the selected cup has run all its stages.

Behavior:

- Answers whether every stage of the selected cup has been played.

Returns: 1 when no cup is selected or all stages were played, otherwise 0.

### ScenarioSetup_ReturnResultsGateTrue

```c
s32 ScenarioSetup_ReturnResultsGateTrue(void);
```

Gate placeholder for the results screen.

Behavior:

- Always answers yes, so the results screen is never blocked by this gate.

Returns: always 1.

### ScenarioSetup_SetCupCategory

```c
void ScenarioSetup_SetCupCategory(s32 value);
```

Stores the selected cup index.

Behavior:

- Records which cup the player selected.

Parameters:

- `value`: cup index, or -1 for none.

### ScenarioSetup_SetCupStageCount

```c
void ScenarioSetup_SetCupStageCount(s32 value);
```

Stores the number of stages played in the cup.

Behavior:

- Records how many stages of the cup have been played.

Parameters:

- `value`: stage count.

### ScenarioSetup_LoadSetupArenaLabel

```c
void ScenarioSetup_LoadSetupArenaLabel(void);
```

Sets the label to the cup title for the first entry, otherwise to the selected arena's level name in upper case.

Behavior:

- Shows the cup title or the selected arena's name in capitals in the setup screen label.

### ScenarioSetup_HideSetupCatalogue

```c
void ScenarioSetup_HideSetupCatalogue(void);
```

Hides the arena catalogue widgets and sets their alpha to zero.

Behavior:

- Makes the arena catalogue invisible.

### ScenarioSetup_HideArenaCatalogueWidgets

```c
void ScenarioSetup_HideArenaCatalogueWidgets(void);
```

Hides every widget named by the 40 entries of the arena catalogue.

Behavior:

- Hides every arena entry widget of the catalogue.

### ScenarioSetup_GetCategoryEntryCount

```c
int ScenarioSetup_GetCategoryEntryCount(int index);
```

Gives the number of entries of a catalogue list.

Behavior:

- Reports how many arenas a catalogue list offers.

Parameters:

- `index`: list index 0 to 3.

Returns: 5, 7, 17 or 11 for lists 0 to 3, otherwise 0.

### ScenarioSetup_ResolveArenaFromSelection

```c
s32 ScenarioSetup_ResolveArenaFromSelection(s32 gameMode, s32 arenaSelection);
```

Looks up the arena value of a selected entry of a game mode's control table.

Behavior:

- Turns the chosen catalogue entry into the arena value that the selected game mode plays on.

Parameters:

- `gameMode`: game mode 0 to 3.
- `arenaSelection`: entry index, with 0 treated as 1.

Returns: the arena value, or 0 when none matches.

### ScenarioSetup_CategoryToList

```c
s32 ScenarioSetup_CategoryToList(s32 category);
```

Maps a catalogue category to its list index.

Behavior:

- Converts a catalogue category into the index of the list that shows it.

Parameters:

- `category`: category 0 to 3.

Returns: the list index.

### ScenarioSetup_ReturnSetupEventZero

```c
s32 ScenarioSetup_ReturnSetupEventZero(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Ignores the event and reports zero.

Returns: always zero.

### ScenarioSetup_ResetSelectionIndicators

```c
void ScenarioSetup_ResetSelectionIndicators(void);
```

Makes the two selection indicator widgets visible at full alpha and clears the pulse word.

Behavior:

- Shows both selection arrows fully opaque and stops their pulse.

### ScenarioSetup_ClearFlagBits

```c
void ScenarioSetup_ClearFlagBits(void);
```

Clears the 40 played bits of the cup progress.

Behavior:

- Forgets which cup stages were played, so a cup can start over.

### ScenarioSetup_CloseSetupScreen

```c
s32 ScenarioSetup_CloseSetupScreen(void);
```

Frees the setup screen, reactivates the controller state, releases the options scene and clears the pointer.

Behavior:

- Closes the scenario setup screen and hands control back to the controller state.

Returns: always zero.

### ScenarioSetup_ReturnSetupEventZeroAlt

```c
s32 ScenarioSetup_ReturnSetupEventZeroAlt(void);
```

Event handler placeholder that ignores the event.

Behavior:

- Ignores the event and reports zero.

Returns: always zero.

### ScenarioSetup_BeginSetupConfirmation

```c
s32 ScenarioSetup_BeginSetupConfirmation(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

When the screen is in state 3, no reply is pending and the event is a type 3 release, dims the catalogue, hides the buttons and moves to the confirmation state.

Behavior:

- Starts the confirmation step when the player releases the select control on the main setup state, hiding the catalogue and buttons.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: event data whose high 16 bits give the event kind.
- `eventValue`: event value, only 0 acts.

Returns: always zero.

### ScenarioSetup_SelectPreviousCatalogueItem

```c
s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event);
```

On event 1, moves the selection to the previous entry of the category, updating the label, indicators and preview.

Behavior:

- Moves the arena selection back one entry in its category and refreshes the label, arrows and preview.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### ScenarioSetup_SelectNextSetupItem

```c
s32 ScenarioSetup_SelectNextSetupItem(void *element, void *eventId, void *eventPayload, s32 event);
```

On event 1, moves the selection to the next entry of the category, reversing the order on the second page, and updates the label and indicators.

Behavior:

- Moves the arena selection forward one entry in its category and refreshes the label and arrows.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### ScenarioSetup_SelectPreviousCatalogueCategory

```c
s32 ScenarioSetup_SelectPreviousCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

On event 1, moves to the previous category, keeping the selection within its entries, and updates the label, indicators and preview.

Behavior:

- Switches to the previous arena category, keeping the selection inside its entries, and refreshes the label, arrows and preview.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### ScenarioSetup_SelectNextCatalogueCategory

```c
s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

On event 1, moves to the next category, keeping the selection within its entries, and updates the label, indicators and preview.

Behavior:

- Switches to the next arena category, keeping the selection inside its entries, and refreshes the label, arrows and preview.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### ScenarioSetup_EndSetupInput

```c
s32 ScenarioSetup_EndSetupInput(void);
```

Marks the event handled and, in state 3, starts the exit by moving to state 5 with a countdown of 4.

Behavior:

- Consumes the event and begins leaving the setup screen when it is in the main state.

Returns: always zero.

### ScenarioSetup_RefreshSetupScreen

```c
s32 ScenarioSetup_RefreshSetupScreen(void);
```

Starts the selected scenario while the setup screen is in state 3.

Behavior:

- Starts the selected scenario when the screen is in its main state.

Returns: always zero.

### ScenarioSetup_DispatchCatalogueEvent

```c
s32 ScenarioSetup_DispatchCatalogueEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the scenario catalogue handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Runs the catalogue handler that accepts the event for this widget and returns its result, or zero when none does.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### ScenarioSetup_OpenResultsScreen

```c
s32 ScenarioSetup_OpenResultsScreen(void *root);
```

Builds the results screen for a finished match: sorts the players, awards achievements and fills the result rows.

Behavior:

- Opens the results screen of a finished match, ranking the players and granting achievements before it shows.

Parameters:

- `root`: Window the results widgets belong to.

Returns: Result of the final screen setup step.

Note: Retail bug: the wrong end reason from Frontend_GetMatchEndReason makes a won Frag Tag trial report failure and withholds its medal.

### ScenarioSetup_FillResultRows

```c
void ScenarioSetup_FillResultRows(void);
```

Fills the four visible player rows of the match results screen with portrait, name, rank, kills, score and badges.

Behavior:

- Shows the four visible players of the results screen with their portrait, name, rank, kills, score and badges.

### resultsGame

```c
static inline Shared_Game *resultsGame(void);
```

Gives the game settings record.

Returns: the game settings.

### levelGoal

```c
static inline LevelGoal *levelGoal(void);
```

Gives the current result mode record.

Returns: the level goal.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

Gives the game status counters.

Returns: the counters block.

### resultsTeamTotal

```c
static inline s32 resultsTeamTotal(s32 group);
```

Gives a team's total for the current goal: its count in goal kind 0, otherwise its score.

Parameters:

- `group`: team index.

Returns: the team total.

### playerSettings

```c
static inline Shared_PlayerSettingsRecord *playerSettings(void);
```

Gives the player settings array of the game settings.

Returns: the first player settings record.

### ScenarioSetup_SortResultsPlayers

```c
void ScenarioSetup_SortResultsPlayers(void);
```

Orders the joined players for the results screen: in team games teams by total and players by their team, otherwise players by the mode's score, with ties falling back to kills.

Behavior:

- Ranks the players for the results screen by team total or score, breaking ties by kills.

### ScenarioSetup_HideResultCatalogueWidgets

```c
void ScenarioSetup_HideResultCatalogueWidgets(void);
```

Hides the ten widgets of each of the four result rows, then hides the two rank badge groups.

Behavior:

- Clears the results screen rows and badges so a fresh set of results can be shown.

### ScenarioSetup_InitResultModelPreview

```c
void ScenarioSetup_InitResultModelPreview(void);
```

Shows the result model item and sets up its model preview transform, rotation and speed when a model is selected.

Behavior:

- Shows the model preview for a selected result with its starting turn and spin speed.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [match_getresulttext](../../../../Include/Achieve/match_getresulttext.md), [level_goal](../../../../Include/Common/level_goal.md), [menulistscreen](../../../../Include/Common/menulistscreen.md), [player_join_requests](../../../../Include/Common/player_join_requests.md), [runtime_declarations](../../../../Include/Common/runtime_declarations.md), [self](../../../../Include/Common/self.md), [archivedata](../../../../Include/Frontend/archivedata.md), [results_setup_text](../../../../Include/Frontend/results_setup_text.md), [player_slots](../../../../Include/Multi/player_slots.md), [rangenode](../../../../Include/Render/rangenode.md), [scenariosetupscreen_layouts](../../../../Include/Ui/Tsmos/Screens/scenariosetupscreen_layouts.md), [types](../../../../Include/types.md), [defs](../../../Engine/defs.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: [screens](../screens.md), [Source/frontend](../../../frontend.md)
- Related Blobs: none
