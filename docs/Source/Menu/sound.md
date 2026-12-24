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

---

## Related

- Uses: [osviscale](../../Include/Common/osviscale.md), [player_join_requests](../../Include/Common/player_join_requests.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
