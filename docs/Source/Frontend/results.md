<!-- cakeunbake:generated, do not edit by hand -->

[Prev](resident.md) | [Up](../../Home.md) | [Next](stats.md)

# results

Source: `Source/Frontend/results.c`

## Data

### struct GameOptions

```c
struct GameOptions
```

No docblock yet.

## Functions

### Results_AnimateResultsOptionsScreen

```c
s32 Results_AnimateResultsOptionsScreen(void *element, void *eventId, s32 delta);
```

Runs the results options screen state machine each frame: slides the side panels, handles the reply from the options dialog and pulses the highlight.

Behavior:

- Steps the results options screen once per frame. The side panels slide, the reply of the options dialog is handled and the highlight pulses.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `delta`: ticks added to the highlight clock.

Returns: always zero.

### Results_RenderResultsOptionsPreview

```c
s32 Results_RenderResultsOptionsPreview(void *element, void *eventId, s32 event);
```

On draw event 1 in the display states, draws the player model previews inside their scissor rectangles and fades out the preview banner.

Behavior:

- Draws the player model previews inside their frames on the draw event and fades the preview banner away.

Parameters:

- `element`: unused menu element.
- `eventId`: unused event identifier.
- `event`: draw event, only 1 acts.

Returns: always zero.

### Results_LoadTrialCompletionFlags

```c
void Results_LoadTrialCompletionFlags(void);
```

Clears the owned and pending trial bits, loads the owned bits from the profile for the current controller mode and refreshes the catalogue widgets.

Behavior:

- Loads which trials the current profile has finished and refreshes the catalogue to show them. No trial is pending afterwards.

### Results_FindUnlockPath

```c
s32 Results_FindUnlockPath(u8 *remaining, s32 *path);
```

Searches the 36 trial nodes by backtracking, extending a path with the first remaining node linked to its last node.

Behavior:

- Searches the trial graph for a chain that visits every remaining node, building the chain in the path array. It reports whether such a chain exists.

Parameters:

- `remaining`: bit set of nodes not yet on the path.
- `path`: node indices ending with -1, extended in place.

Returns: always 1.

### Results_SetTrialWeaponRow

```c
void Results_SetTrialWeaponRow(u32 row, s32 weaponId, s32 amount);
```

Shows one weapon row: finds the row's option window, hides its child and sets the weapon icon with alpha 100.

Behavior:

- Shows one weapon row of the trial screen with the icon of the given weapon and its amount.

Parameters:

- `row`: row index from 0 to 4.
- `weaponId`: weapon whose icon is shown.
- `amount`: zero selects the alternate window id for the row.

### Results_GetWeaponIconValue

```c
int Results_GetWeaponIconValue(int id);
```

Looks up the icon value for a weapon id in the main, bonus and special weapon tables.

Behavior:

- Returns the icon value that stands for a weapon id, searching the main, bonus and special weapon tables in turn.

Parameters:

- `id`: weapon id to find.

Returns: the icon value, or the first bonus entry when no table holds the id.

### CTrialCatalogue_ShowTrialOptionChildren

```c
void CTrialCatalogue_ShowTrialOptionChildren(void);
```

Shows the child item of each of the five option windows of the results screen.

Behavior:

- Makes the child item of each of the five option windows visible.

### CTrialCatalogue_CloseTrialOptionsScreen

```c
s32 CTrialCatalogue_CloseTrialOptionsScreen(void);
```

Frees the trial catalogue screen, reactivates the controller state, clears the pointer and releases the cinema sequence context.

Behavior:

- Closes the trial catalogue screen, releases its memory and the cinema sequence it held, and returns control to the menu.

Returns: always zero.

### CTrialCatalogue_HandleTrialOptionRelease

```c
s32 CTrialCatalogue_HandleTrialOptionRelease(void *first, void *second, u32 event, s32 value);
```

On event 3 with value 0, marks the event handled, sets the screen state to 8, dims the item and plays a sound.

Behavior:

- Moves the screen into its selection state when the confirm control is released. The item dims and a sound plays.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value, only 0 acts.

Returns: always zero.

### CTrialCatalogue_SelectNeighborAbove

```c
s32 CTrialCatalogue_SelectNeighborAbove(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

On event 1, moves the cursor to the upper neighbor of the current trial when it is owned, replays the highlight and refreshes the label, banner, heading and character preview.

Behavior:

- Moves the cursor to the trial above the current one when the player owns it. The highlight, label, banner, heading and character preview refresh.

Parameters:

- `parent`: widget tree holding the trial windows.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### CTrialCatalogue_SelectNeighborBelow

```c
s32 CTrialCatalogue_SelectNeighborBelow(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

On event 1, moves the cursor to the lower neighbor of the current trial when it is owned, replays the highlight and refreshes the label, banner, heading and character preview.

Behavior:

- Moves the cursor to the trial below the current one when the player owns it. The highlight, label, banner, heading and character preview refresh.

Parameters:

- `parent`: widget tree holding the trial windows.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### CTrialCatalogue_SelectNeighborLeft

```c
s32 CTrialCatalogue_SelectNeighborLeft(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

On event 1, moves the cursor to the left neighbor of the current trial when it is owned, replays the highlight and refreshes the label, banner, heading and character preview.

Behavior:

- Moves the cursor to the trial left of the current one when the player owns it. The highlight, label, banner, heading and character preview refresh.

Parameters:

- `parent`: widget tree holding the trial windows.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### CTrialCatalogue_SelectNeighborRight

```c
s32 CTrialCatalogue_SelectNeighborRight(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

On event 1, moves the cursor to the right neighbor of the current trial when it is owned, replays the highlight and refreshes the label, banner, heading and character preview.

Behavior:

- Moves the cursor to the trial right of the current one when the player owns it. The highlight, label, banner, heading and character preview refresh.

Parameters:

- `parent`: widget tree holding the trial windows.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `event`: event value, only 1 acts.

Returns: always zero.

### CTrialCatalogue_ExitTrialCatalogue

```c
s32 CTrialCatalogue_ExitTrialCatalogue(void);
```

Hides the catalogue widgets and sends menu choice result 14.

Behavior:

- Hides the catalogue and reports that the player left it.

Returns: always zero.

### CTrialCatalogue_ConfirmTrialStage

```c
s32 CTrialCatalogue_ConfirmTrialStage(void);
```

Hides the catalogue widgets, stores the selected trial's stage pair as the selected stage and sends menu choice result 25.

Behavior:

- Hides the catalogue, records the selected trial's stage as the stage to play and reports that a trial was chosen.

Returns: always zero.

### CTrialCatalogue_DispatchCatalogueEvent

```c
s32 CTrialCatalogue_DispatchCatalogueEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the trial catalogue handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a catalogue event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### CTrialCatalogue_DispatchOptionsEvent

```c
s32 CTrialCatalogue_DispatchOptionsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the trial options handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a trial options event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### resultsRes

```c
static inline s32 resultsRes(s32 id);
```

Maps a resource id of the results options screen to the id used by the current version.

Parameters:

- `id`: resource id of the US layout.

Returns: the id shifted for this version.

### Results_CreateResultsOptionsScreen

```c
s32 Results_CreateResultsOptionsScreen(MenuWidget *rootWidget);
```

Builds the results options screen: slides its two side panels in over four frames, finds the first active player, clears pending flags and runs the per-mode setup.

Behavior:

- Opens the results options screen with its side panels sliding in. The first active player is selected and the setup for the controller mode runs.

Parameters:

- `rootWidget`: root widget of the screen.

Returns: always zero.

### Results_ShowResultsPlayerModels

```c
s32 Results_ShowResultsPlayerModels(void);
```

Starts a model preview for each of the first two active players, using each character's portrait record.

Behavior:

- Starts a model preview for each of the first two active players, using that player's character portrait.

Returns: always zero.

### Results_HideTrialCatalogueWidgets

```c
void Results_HideTrialCatalogueWidgets(void);
```

Hides every widget named by the 64 entries of the arena compatibility table.

Behavior:

- Hides every widget of the trial catalogue.

### Results_FindTrialCatalogueStageIndex

```c
static inline s32 Results_FindTrialCatalogueStageIndex(s32 resourceKey);
```

Finds the catalogue stage whose id matches a resource key.

Parameters:

- `resourceKey`: id to look for.

Returns: the stage index, or zero when none matches.

### Results_RefreshTrialCatalogueWidgets

```c
void Results_RefreshTrialCatalogueWidgets(void);
```

Rebuilds the catalogue display: hides all entries, shows those available to the player and sets each one's alpha by whether it is owned or pending.

Behavior:

- Redraws the trial catalogue so only the trials open to the player show. Owned trials appear solid and pending ones appear dimmed.

### Results_RefreshTrialCharacterPreview

```c
void Results_RefreshTrialCharacterPreview(void);
```

In controller mode 4, fills the weapon rows for the selected trial and starts a model preview of its character.

Behavior:

- Shows the weapons and character model of the selected trial. It only acts in the controller mode that offers trials.

### Results_UpdateResultsHeading

```c
void Results_UpdateResultsHeading(void);
```

Sets the results heading text and, by controller mode, the character name or the best time of the selected trial.

Behavior:

- Sets the heading text of the results screen. It shows the character name or the best time of the selected trial, depending on the controller mode.

### Results_MarkLinkedTrialsAvailable

```c
void Results_MarkLinkedTrialsAvailable(void *trialBits);
```

Marks the trials a completed trial unlocks as pending when they are not yet owned, using the preset for the current mode.

Behavior:

- Flags the trials unlocked by a finished trial as pending. Trials the player already owns stay as they are.

Parameters:

- `trialBits`: trial whose unlocks are marked.

### Results_SelectSuggestedTrial

```c
void Results_SelectSuggestedTrial(void);
```

Selects the trial the last won trial suggests next, or the previously selected one when it was not won.

Behavior:

- Moves the cursor to the trial suggested by the last won trial. When the last trial was not won the earlier selection stays.

### Results_RefreshTrialSelectionLabel

```c
void Results_RefreshTrialSelectionLabel(void);
```

Copies the selected trial's level name, in upper case, into the selection label.

Behavior:

- Shows the name of the selected trial's level in capitals on the selection label.

### Results_FindTrialValueIndex

```c
s32 Results_FindTrialValueIndex(s32 id);
```

Finds the catalogue stage whose id matches.

Behavior:

- Returns the catalogue position of the stage with the given id.

Parameters:

- `id`: id to look for.

Returns: the stage index, or zero when none matches.

### Results_IsUnlockLinked

```c
s32 Results_IsUnlockLinked(s32 a, s32 b);
```

Tells whether two stage ids are the same or form a pair in the arena compatibility table.

Behavior:

- Returns nonzero when two stage ids are the same stage or a linked pair.

Parameters:

- `a`: first stage id.
- `b`: second stage id.

Returns: 1 when they are linked, otherwise 0.

### Results_ShowTrialPreviewBanner

```c
void Results_ShowTrialPreviewBanner(void);
```

Makes the preview banner and its shadow fully opaque, shows both and clears the blinking flag.

Behavior:

- Shows the preview banner and its shadow at full opacity without blinking.

### Results_FillTwoPlayerWeaponRows

```c
void Results_FillTwoPlayerWeaponRows(void);
```

Lists the weapons owned by the first two enabled players as weapon rows, skipping weapon 0.

Behavior:

- Lists the weapons owned by the first two enabled players as weapon rows. The empty first weapon is left out.

### Results_FillProfileWeaponRows

```c
void Results_FillProfileWeaponRows(void);
```

Rebuilds the weapon rows from the selected player's character model, listing the weapons the player's profile has unlocked.

Behavior:

- Lists the weapons of the selected player's character that the profile has unlocked as weapon rows.

### Results_FillSelectedPlayerWeaponRows

```c
void Results_FillSelectedPlayerWeaponRows(void);
```

Rebuilds the weapon rows from the weapons the selected player owns, skipping weapon 0.

Behavior:

- Lists the weapons the selected player owns as weapon rows. The empty first weapon is left out.

### Results_FillTrialPresetWeaponRows

```c
void Results_FillTrialPresetWeaponRows(s32 key);
```

Rebuilds the weapon rows from the eight item ids of the level data for a trial, skipping weapon 0.

Behavior:

- Lists the weapons that the level data preset gives for a trial as weapon rows. The empty first weapon is left out.

Parameters:

- `key`: trial key used to find the level data.

### Frontend_ActivateResultsAction

```c
s32 Frontend_ActivateResultsAction(void);
```

Handles the focused results element unless the screen image is busy: restarts the match, opens the pak screen or leaves the results, by controller mode.

Behavior:

- Acts on the focused results element. Depending on the controller mode it restarts the match, opens the pak screen or leaves the results. The call is ignored while the screen image is busy.

Returns: always zero.

### Frontend_ConsumeResultsEvent

```c
s32 Frontend_ConsumeResultsEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Frontend_ScrollResultsBackward

```c
s32 Frontend_ScrollResultsBackward(void *first, void *second, void *third, s32 fourth);
```

When the fourth argument is 1, scrolls the result rows back one step if not at the start.

Behavior:

- Scrolls the result rows back by one step when the control is pressed. Nothing happens at the first row.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value, only 1 acts.

Returns: always zero.

### Frontend_ScrollResultsForward

```c
s32 Frontend_ScrollResultsForward(void *first, void *second, void *third, s32 fourth);
```

When the fourth argument is 1, scrolls the result rows forward one step while more than four rows remain below.

Behavior:

- Scrolls the result rows forward by one step when the control is pressed. Nothing happens once the last four rows are in view.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: event value, only 1 acts.

Returns: always zero.

### Frontend_DispatchResultsEvent

```c
s32 Frontend_DispatchResultsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the results handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a results screen event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [archivedata](../../Include/Frontend/archivedata.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [results_layouts](../../Include/Frontend/results_layouts.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
