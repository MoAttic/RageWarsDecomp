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

Builds the sound options screen.

Behavior:

- Allocates the screen state and creates the fade and volume slider widgets set to the saved levels.

Returns: zero.

### Menu_FreeSoundOptionsScreen

```c
s32 Menu_FreeSoundOptionsScreen(void);
```

Frees the sound options screen.

Behavior:

- Releases the screen state so no state remains.

Returns: zero.

### Menu_SoundOptionsReturnZero

```c
s32 Menu_SoundOptionsReturnZero(void);
```

Placeholder sound options hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Menu_UpdateSoundOptionsScreen

```c
s32 Menu_UpdateSoundOptionsScreen(void);
```

Updates the sound options screen each frame.

Behavior:

- Runs the transition, stores the slider levels in the game options and switches to the chosen next screen when the fade ends.

Returns: zero.

### Menu_ConfirmSoundOptionsScreen

```c
s32 Menu_ConfirmSoundOptionsScreen(void);
```

Handles the confirm button of the sound options screen.

Behavior:

- Marks the event handled and starts the fade out when the confirm row is focused.

Returns: zero.

---

## Related

- Uses: [osviscale](../../Include/Common/osviscale.md), [player_join_requests](../../Include/Common/player_join_requests.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
