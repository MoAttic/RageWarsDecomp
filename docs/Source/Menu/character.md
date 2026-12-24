<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Frontend/Node/node_resource_and_collision_link_data.md) | [Up](../../Home.md) | [Next](character_unlocks.md)

# character

Source: `Source/Menu/character.c`

## Data

None.

## Functions

### CCharacterSelection_OpenCharacterSelectionScreen

```c
s32 CCharacterSelection_OpenCharacterSelectionScreen(s32 screen);
```

Builds the four-player character selection screen on US rev 1.

Behavior:

- Allocates 4952 bytes into g_characterSelectionMenu (not freed here), creates the slot overlay, resets the selected stage, initialises the four players and their preview models, moves the header and footer off screen for a 4 step slide in (phase 1), hides the prompt and pulse widgets, refreshes character locks, opens the panel of every player whose settings are active, deactivates controller handling and sets no result screen (-1).

Parameters:

- `screen`: Root widget of the screen; it MUST contain the selection widgets.

Returns: Always 0.

### Character_CreateSelectionMenuUs

```c
s32 Character_CreateSelectionMenuUs(void *screen);
```

Builds the four-player character selection screen on US.

Behavior:

- Allocates 4952 bytes into g_characterSelectionMenu (not freed here), creates the slot overlay, resets the selected stage, initialises the four players and their preview models, moves the header and footer off screen for a 4 step slide in (phase 1), hides the prompt and pulse widgets, refreshes character locks, opens the panel of every player whose settings are active, deactivates controller handling and sets no result screen (-1).

Parameters:

- `screen`: Root widget of the screen; it MUST contain the selection widgets.

Returns: Always 0.

### Character_CreateSelectionMenuEuropean

```c
s32 Character_CreateSelectionMenuEuropean(void *screen);
```

Builds the four-player character selection screen on EU.

Behavior:

- Allocates 4952 bytes into g_characterSelectionMenu (not freed here), creates the slot overlay, resets the selected stage, initialises the four players and their preview models, moves the header and footer off screen for a 4 step slide in (phase 1), hides the prompt and pulse widgets, refreshes character locks, opens the panel of every player whose settings are active, deactivates controller handling and sets no result screen (-1).

Parameters:

- `screen`: Root widget of the screen; it MUST contain the selection widgets.

Returns: Always 0.

### Character_CreateSelectionMenuEuropeanX

```c
s32 Character_CreateSelectionMenuEuropeanX(void *screen);
```

Builds the four-player character selection screen on EU-X.

Behavior:

- Allocates 4952 bytes into g_characterSelectionMenu (not freed here), creates the slot overlay, resets the selected stage, initialises the four players and their preview models, moves the header and footer off screen for a 4 step slide in (phase 1), hides the prompt and pulse widgets, refreshes character locks, opens the panel of every player whose settings are active, deactivates controller handling and sets no result screen (-1).

Parameters:

- `screen`: Root widget of the screen; it MUST contain the selection widgets.

Returns: Always 0.

### Character_CreateSelectionMenuGerman

```c
s32 Character_CreateSelectionMenuGerman(void *screen);
```

Builds the four-player character selection screen on DE.

Behavior:

- Allocates 4952 bytes into g_characterSelectionMenu (not freed here), creates the slot overlay, resets the selected stage, initialises the four players and their preview models, moves the header and footer off screen for a 4 step slide in (phase 1), hides the prompt and pulse widgets, refreshes character locks, opens the panel of every player whose settings are active, deactivates controller handling and sets no result screen (-1).

Parameters:

- `screen`: Root widget of the screen; it MUST contain the selection widgets.

Returns: Always 0.

### Character_UpdateCharacterPreview

```c
s32 Character_UpdateCharacterPreview(s32 unusedFirst,s32 unusedSecond,s32 elapsedTicks);
```

Per-frame state machine of the character selection screen: slide in and out, prompt effects, and cursor tracking with preview updates.

Behavior:

- Phase 1 slides header and footer in, 4 flickers the prompt, 6 fades in the pulse widget, 3 is interactive, 5 starts the slide out and 2 finishes it, marking the event handled and switching to result. In phase 3 activates controller handling, pulses each choosing player's highlight, and on cursor movement plays a sound, updates the kind (-1 when locked) and preview, resets costumes and moves the highlight.

Parameters:

- `unusedFirst`: Not used.
- `unusedSecond`: Not used.
- `elapsedTicks`: Ticks since the last call, added to the highlight pulse clock in phase 3.

Returns: Always 0.

Note: A cursor resting on the random slot (id 129, DE 127, EU-X 133) re-rolls the character on every call.
Note: On the random slot the costume cells are refreshed only when the cursor first arrives, so cell 0 stays highlighted while later re-rolls pick other costumes.

---

## Related

- Uses: [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
