<!-- cakeunbake:generated, do not edit by hand -->

[Prev](resident.md) | [Up](../../Home.md) | [Next](stats.md)

# results

Source: `Source/Frontend/results.c`

## Data

### struct GameOptions

```c
struct GameOptions
```

View of the option block whose byte 5 holds the screen mode.

Behavior:

- Readers use the mode to tell which kind of game is set up.

## Functions

### Results_AnimateResultsOptionsScreen

```c
s32 Results_AnimateResultsOptionsScreen(void *element, void *eventId, s32 delta);
```

Runs the results options screen once per frame: slides the side panels, acts on a pending menu choice reply and pulses the highlight.

Behavior:

- Consumes a ready menu choice reply first: a value other than -1 dims the item to alpha 90, marks the event handled and switches to that screen; -1 restores alpha 255 and reloads the completion flags. It then steps the screen state: slide in, flicker, idle, slide out, choice (state 8 sends result 11) or reload. The finished slide out switches to screen 3 in controller mode 4 and 7 otherwise. While idle it advances the clock and, with no reply, pulses the selected window alpha between 50 and 250.

Invariants:

- g_trialCatalogueScreen MUST be valid while this handler is installed.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `delta`: Ticks added to the highlight clock while the screen is idle.

Returns: Always zero.

### Results_RenderResultsOptionsPreview

```c
s32 Results_RenderResultsOptionsPreview(void *element, void *eventId, s32 event);
```

Draws the player model previews inside their frames and fades the preview banner away.

Behavior:

- Acts only on event 1 in states 3, 8 and 9. It turns the menu model fill off, resets its colour to opaque white and draws one preview, or two in controller mode 2, each scissored to its rectangle. Outside mode 2, unless screen 25 owns the dispatch, it requests track selection + 601 on the 20th frame, starts the banner fade six frames later and lowers banner and shadow alpha by 30 per frame until both are hidden.

Parameters:

- `element`: Unused menu element.
- `eventId`: Unused event identifier.
- `event`: Event code; only 1 (draw) acts.

Returns: Always zero.

### Results_LoadTrialCompletionFlags

```c
void Results_LoadTrialCompletionFlags(void);
```

Reloads the completed trial bits of the selected player for the current controller mode and redraws the catalogue.

Behavior:

- Clears the 36 owned and pending bits, copies into the owned bits the profile level flags of the selected player for controller mode 1, 2, 3 or 4, and refreshes the catalogue widgets. In any other mode no bits are loaded.

Invariants:

- g_trialCatalogueScreen MUST be valid and its player index set.

### Results_FindUnlockPath

```c
s32 Results_FindUnlockPath(u8 *remaining, s32 *path);
```

Original bug: Every return is 1, so the recursive result test always succeeds and the backtracking code that restores a node never runs.

Extends a chain of linked trials, depth first, with the remaining trial nodes.

Behavior:

- Appends to the path the first remaining node linked to the last node of the path, clears its remaining bit and recurses. The arrays are modified in place and no other state changes.

Parameters:

- `remaining`: Bit set of the 36 nodes not yet on the path; bits of appended nodes are cleared.
- `path`: Node indices ending with -1; it MUST hold at least one node and have room for 36 indices plus the terminator.

Returns: Always 1, even when no chain covers every remaining node.

### Results_SetTrialWeaponRow

```c
void Results_SetTrialWeaponRow(u32 row, s32 weaponId, s32 amount);
```

Pointer hazard: The window and its children MUST exist in the screen; the lookups are not checked for null.

Shows a weapon icon on one row of the weapon list.

Behavior:

- Finds the window of the row, hides its empty-row child and gives its icon child alpha 100 and the icon value of the weapon.

Parameters:

- `row`: Row index, 0 to 4; a larger value selects the first window of the first list.
- `weaponId`: Weapon whose icon is shown.
- `amount`: Zero selects the first list of row windows, nonzero the second list; the two player listing passes the player column here.

### Results_GetWeaponIconValue

```c
int Results_GetWeaponIconValue(int id);
```

Maps a weapon id to its icon value.

Behavior:

- Searches the 8 entry main table, then the 4 entry bonus table and the 3 entry special table. No state changes.

Parameters:

- `id`: Weapon id to find.

Returns: The icon value of the first matching entry, or the first bonus entry when no table holds the id.

### CTrialCatalogue_ShowTrialOptionChildren

```c
void CTrialCatalogue_ShowTrialOptionChildren(void);
```

Puts the five weapon rows of the first list back into their empty look.

Behavior:

- Shows the empty-row child of each of the five row windows. Results_SetTrialWeaponRow hides that child again on the rows it fills. The second list of row windows is not touched.

Invariants:

- g_trialCatalogueScreen MUST be valid.

### CTrialCatalogue_CloseTrialOptionsScreen

```c
s32 CTrialCatalogue_CloseTrialOptionsScreen(void);
```

Pointer hazard: Handlers of this screen MUST NOT run afterwards: the screen pointer is null.

Tears the trial catalogue screen down.

Behavior:

- Frees the screen block, activates the controller state, clears g_trialCatalogueScreen and releases the cinema sequence context.

Returns: Always zero.

### CTrialCatalogue_HandleTrialOptionRelease

```c
s32 CTrialCatalogue_HandleTrialOptionRelease(void *first, void *second, u32 event, s32 value);
```

Moves the screen into its choice state when the confirm control reports its release value.

Behavior:

- For event kind 3 with value 0 it marks the event handled, sets screen state 8, dims the item to alpha 90 and plays sound 3708. Other events do nothing.

Parameters:

- `first`: Unused.
- `second`: Unused.
- `event`: Event word; its high 16 bits give the event kind.
- `value`: Event value; only 0 acts.

Returns: Always zero.

### CTrialCatalogue_SelectNeighborAbove

```c
s32 CTrialCatalogue_SelectNeighborAbove(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

Moves the trial cursor up.

Behavior:

- Marks the event handled. On value 1, when the upper neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.

Parameters:

- `parent`: Widget tree that holds the trial windows.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 moves the cursor.

Returns: Always zero.

### CTrialCatalogue_SelectNeighborBelow

```c
s32 CTrialCatalogue_SelectNeighborBelow(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

Moves the trial cursor down.

Behavior:

- Marks the event handled. On value 1, when the lower neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.

Parameters:

- `parent`: Widget tree that holds the trial windows.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 moves the cursor.

Returns: Always zero.

### CTrialCatalogue_SelectNeighborLeft

```c
s32 CTrialCatalogue_SelectNeighborLeft(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

Moves the trial cursor left.

Behavior:

- Marks the event handled. On value 1, when the left neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.

Parameters:

- `parent`: Widget tree that holds the trial windows.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 moves the cursor.

Returns: Always zero.

### CTrialCatalogue_SelectNeighborRight

```c
s32 CTrialCatalogue_SelectNeighborRight(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

Moves the trial cursor right.

Behavior:

- Marks the event handled. On value 1, when the right neighbor exists and its owned bit is set, plays sound 3709, restores the old window alpha (70 pending, 170 otherwise), selects the neighbor and refreshes the label. Outside controller mode 2 it also reshows the banner, restarts its timer and updates the heading; in mode 4 it reloads the character preview.

Parameters:

- `parent`: Widget tree that holds the trial windows.
- `eventId`: Unused event identifier.
- `eventPayload`: Unused event data.
- `event`: Event value; only 1 moves the cursor.

Returns: Always zero.

### CTrialCatalogue_ExitTrialCatalogue

```c
s32 CTrialCatalogue_ExitTrialCatalogue(void);
```

Leaves the trial catalogue without choosing a trial.

Behavior:

- Marks the event handled, hides the catalogue widgets and sends menu choice result 14.

Returns: Always zero.

### CTrialCatalogue_ConfirmTrialStage

```c
s32 CTrialCatalogue_ConfirmTrialStage(void);
```

Chooses the selected trial to play.

Behavior:

- Marks the event handled, hides the catalogue widgets, stores the stage pair of the selected trial as the selected stage and sends menu choice result 25.

Returns: Always zero.

### CTrialCatalogue_DispatchCatalogueEvent

```c
s32 CTrialCatalogue_DispatchCatalogueEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a trial catalogue event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `eventObject`: Widget the event targets; MUST be non null when a row has the event id.
- `eventId`: Event identifier to match.
- `eventPayload`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventExtra`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

### CTrialCatalogue_DispatchOptionsEvent

```c
s32 CTrialCatalogue_DispatchOptionsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a trial options event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `eventObject`: Widget the event targets; MUST be non null when a row has the event id.
- `eventId`: Event identifier to match.
- `eventPayload`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventExtra`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

### resultsRes

```c
static inline s32 resultsRes(s32 id);
```

Converts a US resource id of the results options screen to the id of the built version.

Behavior:

- Subtracts 2 on de, adds 4 on eu-x and keeps the id elsewhere. No state changes.

Parameters:

- `id`: Resource id in the US numbering.

Returns: The id in the numbering of this build.

### Results_CreateResultsOptionsScreen

```c
s32 Results_CreateResultsOptionsScreen(MenuWidget *rootWidget);
```

Pointer hazard: The allocation and the widget lookups are not checked for null.

Builds the results options screen with its side panels about to slide in.

Behavior:

- Allocates and publishes g_trialCatalogueScreen, creates the overlay node and flicker widget, moves both side panels off screen for a four frame slide and selects the first active player, or 0. It deactivates players marked for clearing, loads completion flags, picks the suggested trial, resets the menu choice reply to -1, sets up the preview banner, weapon rows and heading by controller mode, and plays sound 3704.

Parameters:

- `rootWidget`: Root widget of the screen; it MUST contain the panel, item and label resources looked up here.

Returns: Always zero.

### Results_ShowResultsPlayerModels

```c
s32 Results_ShowResultsPlayerModels(void);
```

Starts the character model previews of the first two active players.

Behavior:

- Sets the menu model flag, deactivates the controller state, clears the flag that records its reactivation and initialises one preview per active player, up to two, with the portrait scale, position, distance and light of that character.

Invariants:

- g_trialCatalogueScreen MUST be valid.

Returns: Always zero.

### Results_HideTrialCatalogueWidgets

```c
void Results_HideTrialCatalogueWidgets(void);
```

Hides the whole trial catalogue.

Behavior:

- Hides every widget named by the 64 entries of the arena compatibility table: the first two ids of each entry and the third unless it is -1.

Invariants:

- g_trialCatalogueScreen MUST be valid and its root widget tree MUST contain those ids.

### Results_FindTrialCatalogueStageIndex

```c
static inline s32 Results_FindTrialCatalogueStageIndex(s32 resourceKey);
```

Finds the catalogue index of a stage id.

Behavior:

- Searches the 36 catalogue stages. No state changes.

Parameters:

- `resourceKey`: Stage id to look for.

Returns: The stage index, or zero when none matches.

### Results_RefreshTrialCatalogueWidgets

```c
void Results_RefreshTrialCatalogueWidgets(void);
```

Pointer hazard: The preset lookup of controller mode 1 is not checked for null.

Redraws the trial catalogue so that only the trials open to the player show, each shaded by its progress.

Behavior:

- Hides everything, then treats every trial as available, except in controller mode 1 where only trial 0 and the trials some preset of the player character unlocks are. Available entries show at alpha 20. It marks trials unlocked by completed ones as pending, adds pending bits to the owned bits and sets completed entries to alpha 170 and pending ones to 70.

Note: After this call the owned bits mean selectable trials: completed ones plus pending ones.

### Results_RefreshTrialCharacterPreview

```c
void Results_RefreshTrialCharacterPreview(void);
```

Shows the weapons and character model of the selected trial.

Behavior:

- Only in controller mode 4: fills the weapon rows from the level data of the selected trial, stores the trial character in the selected player settings and starts a model preview of it in the first panel.

Invariants:

- g_trialCatalogueScreen MUST be valid with its selection and player set.

### Results_UpdateResultsHeading

```c
void Results_UpdateResultsHeading(void);
```

Pointer hazard: The heading and time buffers hold 50 bytes and the copies are not bounded.

Writes the heading of the trial catalogue for the current controller mode.

Behavior:

- Points the heading widget at the screen heading buffer. Mode 1 writes the character phrase with the character name. Mode 3 shows the time widget with the best time of the selected trial, or the preset time when none is saved, and writes the time trial heading. Mode 4 writes the frag fest heading. eu and eu-x pick strings by language.

### Results_MarkLinkedTrialsAvailable

```c
void Results_MarkLinkedTrialsAvailable(void *trialBits);
```

Pointer hazard: The preset lookup is not checked for null.

Flags the trials that completing one trial unlocks.

Behavior:

- Reads the preset of the trial for the controller mode and player character and sets the pending bit of each of its up to four follow-up trials whose owned bit is clear.

Parameters:

- `trialBits`: Trial index, passed in a pointer typed parameter; callers pass an integer.

### Results_SelectSuggestedTrial

```c
void Results_SelectSuggestedTrial(void);
```

Original bug: The range checks reject indices from 37 up although the catalogue has 36 trials, so index 36 is accepted.

Pointer hazard: The preset lookup is not checked for null.

Places the catalogue cursor on the trial that follows the last one played.

Behavior:

- Selects the last selected level. When its owned bit is set and the human won, moves to the first follow-up trial of its preset for the current mode, or to trial 0 when it names none. Only the screen selection changes.

### Results_RefreshTrialSelectionLabel

```c
void Results_RefreshTrialSelectionLabel(void);
```

Shows the level name of the selected trial in capitals.

Behavior:

- Copies up to 63 bytes of the level name, upper cases it into the screen text buffer and points the label widget at that buffer.

Invariants:

- g_trialCatalogueScreen MUST be valid with its label widget set.

### Results_FindTrialValueIndex

```c
s32 Results_FindTrialValueIndex(s32 id);
```

Finds the catalogue position of a stage id.

Behavior:

- Searches the 36 catalogue stages. No state changes.

Parameters:

- `id`: Stage id to look for.

Returns: The stage index, or zero when none matches.

Note: Zero is also the index of the first stage, so a miss cannot be told apart from it.

### Results_IsUnlockLinked

```c
s32 Results_IsUnlockLinked(s32 a, s32 b);
```

Tells whether one trial stage links to another.

Behavior:

- Compares the ids and searches the first two words of the 64 compatibility entries for the ordered pair. No state changes.

Parameters:

- `a`: Stage id the link starts from.
- `b`: Stage id the link leads to.

Returns: 1 when the ids are equal or the pair (a, b) is listed, otherwise 0; the reversed pair does not count.

### Results_ShowTrialPreviewBanner

```c
void Results_ShowTrialPreviewBanner(void);
```

Brings the preview banner back at full strength.

Behavior:

- Sets banner and shadow alpha to 255, shows both and clears the fading flag.

Invariants:

- The banner widgets MUST have been set up, which screen creation does only in controller modes 1, 3 and 4.

### Results_FillTwoPlayerWeaponRows

```c
void Results_FillTwoPlayerWeaponRows(void);
```

Lists the weapons of the first two enabled players side by side.

Behavior:

- For each of the first two enabled players of the four, shows every owned weapon from 1 to 21 on successive rows of that player list. Weapon 0 is left out.

Note: The row number is not capped: a sixth or later weapon is drawn on the first window of the first list.

### Results_FillProfileWeaponRows

```c
void Results_FillProfileWeaponRows(void);
```

Pointer hazard: The character definition lookup is not checked for null.

Lists the weapons of the selected character that the player profile has unlocked.

Behavior:

- Empties the rows, then walks the eight item slots of the character definition and adds a row for each weapon item, from id 1219 up, other than weapon 0 that the profile has unlocked.

### Results_FillSelectedPlayerWeaponRows

```c
void Results_FillSelectedPlayerWeaponRows(void);
```

Lists the weapons the selected player owns.

Behavior:

- Empties the rows, then adds a row for each owned weapon from 1 to 21 of the selected player settings. Weapon 0 is left out.

Note: The row number is not capped: a sixth or later weapon is drawn on the first window.
Note: Each flag is read through a settings pointer shifted by the player and weapon offset, so it sits at weapon 0 of the first record.

### Results_FillTrialPresetWeaponRows

```c
void Results_FillTrialPresetWeaponRows(s32 key);
```

Pointer hazard: The level data lookup is not checked for null.

Lists the weapons a trial provides.

Behavior:

- Empties the rows, then adds a row for each of the eight level data items from id 1219 up other than weapon 0. The profile is not consulted.

Parameters:

- `key`: Trial index used to find the level data.

### Frontend_ActivateResultsAction

```c
s32 Frontend_ActivateResultsAction(void);
```

Acts on the focused element of the results menu.

Behavior:

- Marks the event handled and does nothing more while the screen image is transitioning. Otherwise it clears the pause flag and acts on the focused element: replay starts the image transition in controller mode 0, else clears the replay and exit flags and switches to screen 15; the pak entry sets pak screen phase 5 and switches to screen 19; leave sends result 33 during a cup, else switches to screen 20 in mode 0 and 15 otherwise.

Returns: Always zero.

Note: The three element ids are 567, 568 and 572 on us, us-rev1 and eu, 4 lower on de and 5 higher on eu-x.

### Frontend_ConsumeResultsEvent

```c
s32 Frontend_ConsumeResultsEvent(void);
```

Swallows a results screen event.

Behavior:

- Marks the current menu event handled and does nothing else.

Returns: Always zero.

### Frontend_ScrollResultsBackward

```c
s32 Frontend_ScrollResultsBackward(void *first, void *second, void *third, s32 fourth);
```

Scrolls the result rows back by one.

Behavior:

- On value 1 marks the event handled and, unless the first row is already shown, moves the window up one row and refills the rows.

Parameters:

- `first`: Unused.
- `second`: Unused.
- `third`: Unused.
- `fourth`: Event value; only 1 acts.

Returns: Always zero.

### Frontend_ScrollResultsForward

```c
s32 Frontend_ScrollResultsForward(void *first, void *second, void *third, s32 fourth);
```

Scrolls the result rows forward by one.

Behavior:

- On value 1 marks the event handled and, while rows remain below the four shown, moves the window down one row and refills the rows.

Parameters:

- `first`: Unused.
- `second`: Unused.
- `third`: Unused.
- `fourth`: Event value; only 1 acts.

Returns: Always zero.

### Frontend_DispatchResultsEvent

```c
s32 Frontend_DispatchResultsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a results screen event to the first handler registered for it and this widget.

Behavior:

- Walks the handler table until a null handler. A row matches when its event id equals eventId and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.

Parameters:

- `eventObject`: Widget the event targets; MUST be non null when a row has the event id.
- `eventId`: Event identifier to match.
- `eventPayload`: First event argument, passed through.
- `eventValue`: Second event argument, passed through.
- `eventExtra`: Third event argument, passed through.

Returns: The result of the handler, or zero when no row matches.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [archivedata](../../Include/Frontend/archivedata.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [results_layouts](../../Include/Frontend/results_layouts.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
