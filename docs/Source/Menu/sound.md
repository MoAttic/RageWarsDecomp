<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sessionoptions.md) | [Up](../../Home.md) | [Next](title.md)

# sound

Source: `Source/Menu/sound.c`

## Data

None.

## Functions

### Menu_CreateSoundOptionsScreen

```c
s32 Menu_CreateSoundOptionsScreen(void);
```

Pointer hazard: The allocation is not checked for failure.

Builds the sound options screen with its fade widget, two volume sliders, button and flicker widget.

Behavior:

- Allocates 28 bytes into g_soundOptionsScreen, creates the widgets (DE and EU-X ids), sets the music and effects sliders from g_gameSettings.volume, stores state 3 and sets the target screen to -1.

Returns: always 0.

### Menu_FreeSoundOptionsScreen

```c
s32 Menu_FreeSoundOptionsScreen(void);
```

Frees the sound options screen state.

Behavior:

- Frees g_soundOptionsScreen with Cache_FreeMemory and sets the pointer to null.

Returns: always 0.

### Menu_SoundOptionsReturnZero

```c
s32 Menu_SoundOptionsReturnZero(void);
```

Sound options event handler that does nothing.

Behavior:

- No side effects.

Returns: always 0.

### Menu_UpdateSoundOptionsScreen

```c
s32 Menu_UpdateSoundOptionsScreen(void);
```

Per frame update that applies the two volume sliders, or leaves the screen once its fade widget finishes.

Behavior:

- In fade phase 4 marks the event handled and switches to the stored target screen, or returns to the previous one when it is -1. Otherwise stores changed slider values in g_gameSettings.volume: a new effects volume plays sound 1120; a new music volume below 5 stops music, and 5 or more starts it if it is off.

Returns: always 0.

### Menu_ConfirmSoundOptionsScreen

```c
s32 Menu_ConfirmSoundOptionsScreen(void);
```

Leaves the sound options screen when its confirm button is selected.

Behavior:

- Marks the event handled. When the focused element is the confirm button (113 in DE, 119 in EU-X, 115 otherwise), sets the target screen to -1 and starts fade phase 2.

Returns: always 0.

### Menu_CancelSoundOptionsScreen

```c
s32 Menu_CancelSoundOptionsScreen(void);
```

Leaves the sound options screen on the cancel event.

Behavior:

- Marks the event handled, sets the target screen to -1 and starts fade phase 2. Slider changes already applied are kept.

Returns: always 0.

### Menu_DispatchSoundOptionsEvent

```c
s32 Menu_DispatchSoundOptionsEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context);
```

Routes a menu event to the first matching row of the sound options handler table.

Behavior:

- Scans rows until a null handler; a row matches when its event equals event and its kind equals the widget's resource id or the wildcard 30000. Side effects are those of the handler called.

Parameters:

- `eventTarget`: widget receiving the event; its resource id is matched against the row's kind.
- `event`: event id to match.
- `itemId`: passed to the handler.
- `value`: passed to the handler.
- `context`: passed to the handler.

Returns: the handler's result, or 0 when the table is empty or no row matches.

### Menu_CreateSoundSliders

```c
s32 Menu_CreateSoundSliders(void);
```

Pointer hazard: The allocation is not checked for failure.

Builds the sound slider popup with its two volume sliders and button.

Behavior:

- Allocates two slider pointers into g_soundOptionSliders, creates the music (index 0) and effects (index 1) sliders set from g_gameSettings.volume, and wraps the button widget. Widget ids differ by build.

Returns: always 0.

### Menu_FreeSoundSliders

```c
s32 Menu_FreeSoundSliders(void);
```

Frees the sound slider popup state.

Behavior:

- Frees g_soundOptionSliders with Cache_FreeMemory and sets the pointer to null.

Returns: always 0.

### Menu_SoundSliderReturnZero

```c
s32 Menu_SoundSliderReturnZero(void);
```

Sound slider popup event handler that does nothing.

Behavior:

- No side effects.

Returns: always 0.

### Menu_ApplySoundSliders

```c
int Menu_ApplySoundSliders(void);
```

Applies the two popup slider values to the volume settings.

Behavior:

- Stores changed values in g_gameSettings.volume. A new effects volume plays sound 1120. A new music volume below 5 stops music playback; 5 or more starts it (track 52) if it is not already on.

Returns: always 0.

### Menu_ConfirmSoundSliderPopup

```c
s32 Menu_ConfirmSoundSliderPopup(void);
```

Closes the sound slider popup when its button is selected.

Behavior:

- Marks the event handled. When the focused element is the button (463 in DE, 476 in EU-X, 467 otherwise), sets the menu choice result to -1 if Menu_GetPreviousScreenOwner(0) is 22, else 11, and returns to the previous screen.

Returns: always 0.

### Menu_CancelSoundSliderPopup

```c
s32 Menu_CancelSoundSliderPopup(void);
```

Closes the sound slider popup on the cancel event.

Behavior:

- Marks the event handled, sets the menu choice result to -1 if Menu_GetPreviousScreenOwner(0) is 22, else 11, and returns to the previous screen. Applied slider values are kept.

Returns: always 0.

### Menu_DispatchSoundSliderEvent

```c
s32 Menu_DispatchSoundSliderEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context);
```

Routes a menu event to the first matching row of the sound slider handler table.

Behavior:

- Scans rows until a null handler; a row matches when its event equals event and its kind equals the widget's resource id or the wildcard 30000. Side effects are those of the handler called.

Parameters:

- `eventTarget`: widget receiving the event; its resource id is matched against the row's kind.
- `event`: event id to match.
- `itemId`: passed to the handler.
- `value`: passed to the handler.
- `context`: passed to the handler.

Returns: the handler's result, or 0 when the table is empty or no row matches.

---

## Related

- Uses: [osviscale](../../Include/Common/osviscale.md), [player_join_requests](../../Include/Common/player_join_requests.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
