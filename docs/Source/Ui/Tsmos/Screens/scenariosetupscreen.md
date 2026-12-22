<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakinterfacescreen.md) | [Up](../../../../Home.md) | [Next](../Smp/linked.md)

# scenariosetupscreen

Source: `Include/Ui/Tsmos/Screens/scenariosetupscreen.h`, `Source/Ui/Tsmos/Screens/scenariosetupscreen.c`

## Data

### struct ArenaCatalogueEntry

```c
struct ArenaCatalogueEntry
```

No docblock yet.

### struct MenuTransitionSignal

```c
struct MenuTransitionSignal
```

No docblock yet.

### struct PreviewScreen

```c
struct PreviewScreen
```

No docblock yet.

## Functions

### previewModelImage

```c
static inline s32 previewModelImage(void);
```

No docblock yet.

### resultsNumberFormat

```c
static inline const char *resultsNumberFormat(void);
```

No docblock yet.

### resultsPercentFormat

```c
static inline const char *resultsPercentFormat(void);
```

No docblock yet.

### resultsRankText

```c
static inline char *resultsRankText(s32 rank);
```

No docblock yet.

### setupRes

```c
static inline s32 setupRes(s32 id);
```

No docblock yet.

### ScenarioSetup_UpdateSetupTransition

```c
s32 ScenarioSetup_UpdateSetupTransition(void *root, s32 unusedEventId, s32 phaseStep);
```

No docblock yet.

### ScenarioSetup_UpdateSetupTransitionDe

```c
s32 ScenarioSetup_UpdateSetupTransitionDe(void *root, s32 eventKind, s32 delta);
```

No docblock yet.

### map_category

```c
static inline int map_category(int mode);
```

No docblock yet.

### ScenarioSetup_SetCatalogueAlpha

```c
void ScenarioSetup_SetCatalogueAlpha(s32 alpha);
```

No docblock yet.

### ScenarioSetup_RefreshSelectedArenaLabel

```c
void ScenarioSetup_RefreshSelectedArenaLabel(void);
```

No docblock yet.

### ScenarioSetup_StartSelectedScenario

```c
void ScenarioSetup_StartSelectedScenario(void);
```

No docblock yet.

### cup_stages

```c
static inline s32 cup_stages(s32 cup);
```

No docblock yet.

### stage_arena

```c
static inline s32 stage_arena(s32 cup, s32 stage);
```

No docblock yet.

### ScenarioSetup_StartRandomCupStage

```c
s32 ScenarioSetup_StartRandomCupStage(void);
```

No docblock yet.

### ScenarioSetup_IsCupSelected

```c
s32 ScenarioSetup_IsCupSelected(void);
```

No docblock yet.

### ScenarioSetup_IsCupComplete

```c
s32 ScenarioSetup_IsCupComplete(void);
```

No docblock yet.

### ScenarioSetup_ReturnResultsGateTrue

```c
s32 ScenarioSetup_ReturnResultsGateTrue(void);
```

No docblock yet.

### ScenarioSetup_SetCupCategory

```c
void ScenarioSetup_SetCupCategory(s32 value);
```

No docblock yet.

### ScenarioSetup_SetCupStageCount

```c
void ScenarioSetup_SetCupStageCount(s32 value);
```

No docblock yet.

### ScenarioSetup_LoadSetupArenaLabel

```c
void ScenarioSetup_LoadSetupArenaLabel(void);
```

No docblock yet.

### ScenarioSetup_HideSetupCatalogue

```c
void ScenarioSetup_HideSetupCatalogue(void);
```

No docblock yet.

### ScenarioSetup_HideArenaCatalogueWidgets

```c
void ScenarioSetup_HideArenaCatalogueWidgets(void);
```

No docblock yet.

### ScenarioSetup_GetCategoryEntryCount

```c
int ScenarioSetup_GetCategoryEntryCount(int index);
```

No docblock yet.

### ScenarioSetup_ResolveArenaFromSelection

```c
s32 ScenarioSetup_ResolveArenaFromSelection(s32 gameMode, s32 arenaSelection);
```

No docblock yet.

### ScenarioSetup_CategoryToList

```c
s32 ScenarioSetup_CategoryToList(s32 category);
```

No docblock yet.

### ScenarioSetup_ReturnSetupEventZero

```c
s32 ScenarioSetup_ReturnSetupEventZero(void);
```

No docblock yet.

### ScenarioSetup_ResetSelectionIndicators

```c
void ScenarioSetup_ResetSelectionIndicators(void);
```

No docblock yet.

### ScenarioSetup_ClearFlagBits

```c
void ScenarioSetup_ClearFlagBits(void);
```

No docblock yet.

### ScenarioSetup_CloseSetupScreen

```c
s32 ScenarioSetup_CloseSetupScreen(void);
```

No docblock yet.

### ScenarioSetup_ReturnSetupEventZeroAlt

```c
s32 ScenarioSetup_ReturnSetupEventZeroAlt(void);
```

No docblock yet.

### ScenarioSetup_BeginSetupConfirmation

```c
s32 ScenarioSetup_BeginSetupConfirmation(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

Begin setup confirmation when the pending state and input event permit it.

### ScenarioSetup_SelectPreviousCatalogueItem

```c
s32 ScenarioSetup_SelectPreviousCatalogueItem(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### ScenarioSetup_SelectNextSetupItem

```c
s32 ScenarioSetup_SelectNextSetupItem(void *element, void *eventId, void *eventPayload, s32 event);
```

Select the next setup item, reversing the displayed order on the second page.

### ScenarioSetup_SelectPreviousCatalogueCategory

```c
s32 ScenarioSetup_SelectPreviousCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### ScenarioSetup_SelectNextCatalogueCategory

```c
s32 ScenarioSetup_SelectNextCatalogueCategory(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### ScenarioSetup_EndSetupInput

```c
s32 ScenarioSetup_EndSetupInput(void);
```

No docblock yet.

### ScenarioSetup_RefreshSetupScreen

```c
s32 ScenarioSetup_RefreshSetupScreen(void);
```

No docblock yet.

### ScenarioSetup_DispatchCatalogueEvent

```c
s32 ScenarioSetup_DispatchCatalogueEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### ScenarioSetup_OpenResultsScreen

```c
s32 ScenarioSetup_OpenResultsScreen(void *root);
```

Builds the results screen for a finished match: sorts the players, awards achievements and fills the result rows.

Parameters:

- `root`: Window the results widgets belong to.

Returns: Result of the final screen setup step.

Note: Retail bug: the wrong end reason from Frontend_GetMatchEndReason makes a won Frag Tag trial report failure and withholds its medal.

### ScenarioSetup_FillResultRows

```c
void ScenarioSetup_FillResultRows(void);
```

No docblock yet.

### resultsGame

```c
static inline Shared_Game *resultsGame(void);
```

No docblock yet.

### levelGoal

```c
static inline LevelGoal *levelGoal(void);
```

No docblock yet.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

No docblock yet.

### resultsTeamTotal

```c
static inline s32 resultsTeamTotal(s32 group);
```

No docblock yet.

### playerSettings

```c
static inline Shared_PlayerSettingsRecord *playerSettings(void);
```

No docblock yet.

### ScenarioSetup_SortResultsPlayers

```c
void ScenarioSetup_SortResultsPlayers(void);
```

No docblock yet.

### ScenarioSetup_HideResultCatalogueWidgets

```c
void ScenarioSetup_HideResultCatalogueWidgets(void);
```

Load four banks of ten resources, then activate the two resources used by the set.

### ScenarioSetup_InitResultModelPreview

```c
void ScenarioSetup_InitResultModelPreview(void);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../../../Include/Achieve/achieve.md), [match_getresulttext](../../../../Include/Achieve/match_getresulttext.md), [level_goal](../../../../Include/Common/level_goal.md), [menulistscreen](../../../../Include/Common/menulistscreen.md), [player_join_requests](../../../../Include/Common/player_join_requests.md), [runtime_declarations](../../../../Include/Common/runtime_declarations.md), [self](../../../../Include/Common/self.md), [archivedata](../../../../Include/Frontend/archivedata.md), [results_setup_text](../../../../Include/Frontend/results_setup_text.md), [player_slots](../../../../Include/Multi/player_slots.md), [rangenode](../../../../Include/Render/rangenode.md), [types](../../../../Include/types.md), [defs](../../../Engine/defs.md), [menuimage](../../../Frontend/menuimage.md)
- Used By: [screens](../screens.md), [Source/frontend](../../../frontend.md)
- Related Blobs: none
